#include "stdafx.h"
#include "CDelaunayToolRoundNose.h"
#include "CNCInterpolate.h"
#include "CGeoCircle.h"
#include "CCloud_Semicircle.h"

CDelaunayToolRoundNose::CDelaunayToolRoundNose() {}
CDelaunayToolRoundNose::~CDelaunayToolRoundNose() {}

void CDelaunayToolRoundNose::inputToolInfo(InfoTool& _toolSet, double _error)
{
	// step1: 赋值相关的参数
	tool_radius = _toolSet.tool_radius;
	tool_length = _toolSet.tool_length;
	tool_angle_radius = _toolSet.tool_nose_radius;
	m_error = _error;
	num_pts_in_xyPlane_semiCircle_quadrant14 = (INT)(PI / acos((tool_radius - m_error)/ tool_radius));
	num_pts_in_yzPlane_qtrCircle = (INT)(PI/2 / acos((tool_angle_radius - m_error) / tool_angle_radius)) + 1;// 分成的份数
	num_pts_in_yzPlane_qtrCircle = num_pts_in_yzPlane_qtrCircle + 1; //分成如上份数需要的点数

	// step2: 构造前半部分刀具
	// step2.1: 构造前半部分刀具的底边,因为环形刀刀具刀位点在底面圆圆心，因此弧形底边在环形半径高的地方
	front_margin_down.setCenter(0, 0, tool_angle_radius);
	front_margin_down.setRadius(tool_radius);
	// step2.2: 构造前半部分刀具的上边，高度为刀具长度
	front_margin_up.setCenter(0, 0, tool_length);
	front_margin_up.setRadius(tool_radius);
	// step2.4: 构造前半部分刀具没有刀头的部分
	CCloud_squareArray semi_cylinder;
	std::vector<CGeoPoint3D> vec_margin_down = front_margin_down.output_circlePts(num_pts_in_xyPlane_semiCircle_quadrant14, -90, 90);
	std::vector<CGeoPoint3D> vec_margin_up   = front_margin_up.output_circlePts(num_pts_in_xyPlane_semiCircle_quadrant14, -90, 90);
	semi_cylinder.pushBack(vec_margin_down);
	semi_cylinder.pushBack(vec_margin_up);
	CDelaunayMesh init_front_mesh_cylinder = semi_cylinder.output_mesh();
	// step2.5: 构造上半顶盖
	CCloud_Semicircle half_cover_up;
	half_cover_up.initialize3(tool_radius, num_pts_in_xyPlane_semiCircle_quadrant14, tool_length);
	init_front_mesh_withoutBlade = half_cover_up.output_mesh();
	init_front_mesh_withoutBlade.addMesh(init_front_mesh_cylinder);
	// step2.6: 构造前半部分刀具带刀头的部分，完整的前半刀
	InfoPosMachineTool initPt;
	CGeoVector3D       initDir;
	initDir.SetVector3D(1.0, 0.0, 0.0);
	init_front_mesh_Blade = createFrontSemiBlade(initPt, initDir);
	CCloud_Semicircle half_cover_down;
	half_cover_down.initialize3(tool_radius - tool_angle_radius, num_pts_in_xyPlane_semiCircle_quadrant14, 0);
	CDelaunayMesh half_bottom_mesh = half_cover_down.output_mesh();
	init_front_mesh_Blade.addMesh(half_bottom_mesh);
	init_front_mesh = init_front_mesh_withoutBlade;
	init_front_mesh.addMesh(init_front_mesh_Blade);

	// step3: 构造后半部分刀具，是front圆柱面绕Z轴旋转180度
	CRobotMatrix m_rot;
	m_rot.SetRobotMatrix(0, 0, 0, 0, 0, 180);
	init_back_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(m_rot);
	init_back_mesh_Blade = init_front_mesh_Blade.transform(m_rot);
	init_back_mesh = init_front_mesh.transform(m_rot);

	front_down_left.SetCoord( 0, (-1) * tool_radius, tool_angle_radius);
	front_down_right.SetCoord(0,        tool_radius, tool_angle_radius);
	front_up_left.SetCoord(   0, (-1) * tool_radius, tool_length);
	front_up_right.SetCoord(  0,        tool_radius, tool_length);

	// 两瓣合在一起是整个刀具
	init_mesh.addMesh(init_front_mesh);
	init_mesh.addMesh(init_back_mesh);

	// 为圆弧扫掠构造截面
	CGeoPoint3D P0(0, 0, 0);
	sectional_frame.push_back(P0);
	CGeoCircle right_circle;
	right_circle.setCenter(0, tool_radius- tool_angle_radius, tool_angle_radius);
	right_circle.setRadius(tool_angle_radius);
	right_circle.setNormal(1, 0, 0);
	right_circle.setVectorZeroDegree(0, 1, 0);
	right_circle.output_circlePts(sectional_frame, num_pts_in_yzPlane_qtrCircle, -90, 0);
	sectional_frame.push_back(front_up_right);
	sectional_frame.push_back(front_up_left);
	CGeoCircle left_circle;
	left_circle.setCenter(0, tool_angle_radius - tool_radius, tool_angle_radius);
	left_circle.setRadius(tool_angle_radius);
	left_circle.setNormal(1, 0, 0);
	left_circle.setVectorZeroDegree(0, 1, 0);
	left_circle.output_circlePts(sectional_frame, num_pts_in_yzPlane_qtrCircle, -180, -90);
}

CDelaunayMesh CDelaunayToolRoundNose::createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id)
{
	CDelaunayMesh res_mesh;

	// 求中间mesh
	CCloud_squareArray mid_cloud;
	CDelaunayMesh back_mesh;
	CDelaunayMesh front_mesh;

	InfoPosMachineTool one_order = _input_path.one_block.at(start_id);
	InfoPosMachineTool last_order = _input_path.one_block.at(end_id);
	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量
	CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
	CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(end_id - 1), last_order);
	CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
	//dirX_lastOrder = dir2; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

	// 刀位点到圆心的矢量
	CGPos3 p_o = _input_path.GCode_info.p_center;
	CGeoPoint3D po(p_o.p[0], p_o.p[1], p_o.p[2]);

	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	for (int i = start_id; i < end_id + 1; i++)
	{
		CRobotMatrix  mat_p;
		InfoPosMachineTool this_order;
		InfoPosMachineTool next_order;
		CGeoVector3D  dir_x_vir;

		if (i != end_id)
		{
			this_order = _input_path.one_block.at(i);
			next_order = _input_path.one_block.at(i + 1);
			dir_x_vir = getDirection(this_order, next_order);
		}
		else
		{
			this_order = _input_path.one_block.at(i);
			dir_x_vir = dir2;
		}
		CGeoVector3D  dir_y(po.xCoord() - this_order.info[0], po.yCoord() - this_order.info[1], po.zCoord() - this_order.info[2]);
		dir_y.Normalize();
		CGeoVector3D  dir_z = dir_x_vir.Cross(dir_y);
		dir_z.Normalize();
		CGeoVector3D  dir_x = dir_y.Cross(dir_z);
		dir_x.Normalize();
		mat_p = getMatrix_clp(this_order, dir_x);

		int num_frame = sectional_frame.size();
		std::vector<CGeoPoint3D> thisVec;
		for (int j = 0; j < num_frame; j++)
		{
			thisVec.push_back(mat_p * sectional_frame.at(j));
		}

		mid_cloud.pushBack(thisVec);

		if (i == start_id)
		{
			back_mesh = init_back_mesh.transform(mat_p);
		}

		if (i == end_id)
		{
			front_mesh = init_front_mesh.transform(mat_p);
			dirX_lastOrder = dir_x; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
		}
	}

	// 求中间mesh
	res_mesh = mid_cloud.output_mesh();
	// 后mesh
	res_mesh.addMesh(back_mesh);
	// 前mesh
	res_mesh.addMesh(front_mesh);

	//res_mesh.output_stl_file();

	return res_mesh;
}

CDelaunayMesh CDelaunayToolRoundNose::createLine(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res;

	int path_num = _input_path.number();

	// 求中间mesh
	CCloud_squareArray mid_cloud;

	InfoPosMachineTool one_order = _input_path.one_block.at(0);
	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量

	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	double ang_t_m = dirT.Angle(dir1);
	if (!(abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2))
	{
		if (ang_t_m <= PI/2)
		{
			dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

			std::vector<CGeoPoint3D> firstVec  = createSectionProfile(one_order, dir1);
			std::vector<CGeoPoint3D> secondVec = createSectionProfile(last_order, dir1);

			mid_cloud.pushBack(firstVec);
			mid_cloud.pushBack(secondVec);

			res = mid_cloud.output_mesh();

			// 求后mesh
			CDelaunayMesh back_mesh = createBackSemiBlade(one_order, dir1);
			res.addMesh(back_mesh);
			// 求前mesh
			CDelaunayMesh front_mesh = createFrontSemiBlade(last_order, dir1);
			res.addMesh(front_mesh);
		}
		else
		{
			dir1 = -1 * dir1;
			dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

			std::vector<CGeoPoint3D> firstVec  = createSectionProfile(last_order, dir1);
			std::vector<CGeoPoint3D> secondVec = createSectionProfile(one_order, dir1);

			mid_cloud.pushBack(firstVec);
			mid_cloud.pushBack(secondVec);

			res = mid_cloud.output_mesh();

			// 求后mesh
			CDelaunayMesh back_mesh  = createBackSemiBlade(last_order, dir1);
			res.addMesh(back_mesh);
			// 求前mesh
			CDelaunayMesh front_mesh = createFrontSemiBlade(one_order, dir1);
			res.addMesh(front_mesh);
		}

	}
	else
	{
		CGeoVector3D  dir2 = dirX_lastOrder;
		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
		// 与前面if内容有区别，同时做关于mat2的变换
		// 求后mesh
		CDelaunayMesh back_mesh = init_back_mesh.transform(mat2);
		res.addMesh(back_mesh);
		// 求前mesh
		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
		res.addMesh(front_mesh);
	}

	return res;
}

CDelaunayMesh CDelaunayToolRoundNose::createLines(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res_mesh;

	CDelaunayMesh front_semiBall;
	CDelaunayMesh back_semiBall;
	// 求中间mesh
	int path_num = _input_path.number();
	CCloud_squareArray mid_cloud;
	CRobotMatrix  mat0;
	CRobotMatrix  mate;

	for (int i = 0; i < path_num; i++)
	{
		InfoPosMachineTool this_order = _input_path.one_block.at(i);
		CGeoVector3D  dir;

		if (i + 1 < path_num)
		{
			InfoPosMachineTool next_order = _input_path.one_block.at(i + 1);
			dir = getDirection(this_order, next_order);   // 加工方向矢量

			CGeoVector3D  dirT(this_order.info[3], this_order.info[4], this_order.info[5]); // 刀具矢量
			double ang_t_m = dirT.Angle(dir);
			if (ang_t_m > PI / 2)
			{
				dir = -1 * dir;
			}

			dirX_lastOrder = dir; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
		}
		else
		{
			dir = dirX_lastOrder;
		}

		CRobotMatrix  mat = getMatrix_clp(this_order, dir);
		bladeMargin_semiCircle_yzPlane_x0 = createSectionProfile(this_order, dir);
		std::vector<CGeoPoint3D> firstVec;
		for (int i = 0; i < bladeMargin_semiCircle_yzPlane_x0.size(); i++)
		{
			firstVec.push_back(mat * bladeMargin_semiCircle_yzPlane_x0.at(i));
		}
		mid_cloud.pushBack(firstVec);

		if (i == 0)
		{
			back_semiBall  = createBackSemiBlade(this_order, dir);
			mat0 = mat;
		}

		if (i == path_num - 1)
		{
			front_semiBall = createFrontSemiBlade(this_order, dir);
			mate = mat;
		}
	}

	res_mesh = mid_cloud.output_mesh();

	// 求后mesh
	CDelaunayMesh back_mesh_withoutBlade = init_back_mesh_withoutBlade.transform(mat0);
	res_mesh.addMesh(back_mesh_withoutBlade);
	CDelaunayMesh back_blade = back_semiBall.transform(mat0);
	res_mesh.addMesh(back_blade);

	// 求前mesh
	CDelaunayMesh front_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(mate);
	res_mesh.addMesh(front_mesh_withoutBlade);
	CDelaunayMesh front_blade = front_semiBall.transform(mate);
	res_mesh.addMesh(front_blade);

	return res_mesh;
}

std::vector<CGeoPoint3D> CDelaunayToolRoundNose::createSectionProfile(InfoPosMachineTool& _thisPt, CGeoVector3D _movDir)
{
	std::vector<CGeoPoint3D> res_pts;

	// step1: 计算运动矢量方向和刀轴方向的夹角,圆鼻刀
	CGeoVector3D toolDir = _thisPt.getToolVector();
	double ang_toolDir_moveDir = toolDir.Angle(_movDir);

	// step2: 计算与地面平行的扫掠圆弧,求取半径
	double radiusNow = tool_radius - tool_angle_radius + tool_angle_radius* cos(ang_toolDir_moveDir);
	CGeoCircle semiCircle_down;
	semiCircle_down.setNormal(0, 0, 1);
	semiCircle_down.setVectorZeroDegree(1, 0, 0);
	semiCircle_down.setRadius(radiusNow);
	semiCircle_down.output_circlePts(res_pts, num_pts_in_xyPlane_semiCircle_quadrant14, -90, 90);

	// step3: 计算刀具侧面包络母线——小圆弧部分，逆时针顺序，面向运动方向矢量射来方向右侧
	CGeoCircle semiCircle_right;
	semiCircle_right.setNormal(1, 0, 0);
	semiCircle_right.setVectorZeroDegree(0, 1, 0);
	semiCircle_right.setRadius(tool_angle_radius);
	semiCircle_right.setCenter(0, tool_radius - tool_angle_radius, tool_angle_radius);
	semiCircle_right.output_circlePts(res_pts, num_pts_in_yzPlane_qtrCircle, -1 * ang_toolDir_moveDir * 180 / PI, 0);

	// step4: 逆时针添加刀具侧面包络母线矩形部分
	CGeoPoint3D left_up(0,     tool_radius, tool_length);
	CGeoPoint3D right_up(0, -1*tool_radius, tool_length);
	res_pts.push_back(left_up);
	res_pts.push_back(right_up);

	// step5: 计算刀具侧面包络母线——小圆弧部分，逆时针顺序，面向运动方向矢量射来方向左侧
	CGeoCircle semiCircle_left;
	semiCircle_left.setNormal(1, 0, 0);
	semiCircle_left.setVectorZeroDegree(0, 1, 0);
	semiCircle_left.setRadius(tool_angle_radius);
	semiCircle_left.setCenter(0, tool_angle_radius - tool_radius, tool_angle_radius);
	semiCircle_left.output_circlePts(res_pts, num_pts_in_yzPlane_qtrCircle, -180, -180 + ang_toolDir_moveDir * 180 / PI);

	// step6: 变换到刀位点
	CRobotMatrix  mat1 = getMatrix_clp(_thisPt, _movDir);
	for (int i = 0; i < res_pts.size(); i++)
	{
		res_pts[i] = mat1 * res_pts[i];
	}

	return res_pts;
}

CDelaunayMesh CDelaunayToolRoundNose::createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	// step1: 计算运动矢量方向和刀轴方向的夹角,圆鼻刀
	CGeoVector3D toolDir = _thisPt.getToolVector();
	double ang_toolDir_moveDir = toolDir.Angle(_dirMov);

	// step2: 计算环刀小弧需要分的份数
	//double d_ang = acos((tool_angle_radius - m_error) / tool_angle_radius);
	//int num = (INT)(ang_toolDir_moveDir / d_ang) + 1;
	//d_ang = ang_toolDir_moveDir / (double)num;
	double d_ang = ang_toolDir_moveDir / (double)(num_pts_in_yzPlane_qtrCircle-1);

	// step3: 计算与地面平行的扫掠圆弧,求取半径
	CCloud_squareArray front_blade_cloud;
	for (int i = 0; i < num_pts_in_yzPlane_qtrCircle; i++)
	{
		double thisAng =  d_ang * i;
		double radiusNow = tool_radius - tool_angle_radius + tool_angle_radius * cos(thisAng);
		double hightNow  = tool_angle_radius - tool_angle_radius * sin(thisAng);
		CGeoCircle semiCircle_down;
		semiCircle_down.setCenter(0, 0, hightNow);
		semiCircle_down.setNormal(0, 0, 1);
		semiCircle_down.setVectorZeroDegree(1, 0, 0);
		semiCircle_down.setRadius(radiusNow);
		std::vector<CGeoPoint3D> one_circle = semiCircle_down.output_circlePts(num_pts_in_xyPlane_semiCircle_quadrant14, -90, 90);
		front_blade_cloud.pushBack(one_circle);
	}

	CDelaunayMesh resMesh = front_blade_cloud.output_mesh();
	resMesh.addMesh(init_front_mesh_withoutBlade);

	CRobotMatrix  mat1 = getMatrix_clp(_thisPt, _dirMov);
	resMesh = resMesh.transform(mat1);

	return resMesh;
}

CDelaunayMesh CDelaunayToolRoundNose::createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	// step1: 计算运动矢量方向和刀轴方向的夹角,圆鼻刀
	CGeoVector3D toolDir = _thisPt.getToolVector();
	double ang_toolDir_moveDir = toolDir.Angle(_dirMov);

	// step2: 计算环刀小弧需要分的份数
	//double d_ang = acos((tool_angle_radius - m_error) / tool_angle_radius);
	//int num = (INT)(PI / 2 - ang_toolDir_moveDir) / d_ang;
	//d_ang = (PI / 2 - ang_toolDir_moveDir) / (double)num;

	double d_ang = (PI/2 - ang_toolDir_moveDir) / (double)(num_pts_in_yzPlane_qtrCircle-1);

	// step3: 计算与地面平行的扫掠圆弧,求取半径
	CCloud_squareArray back_blade_cloud;
	for (int i = 0; i < num_pts_in_yzPlane_qtrCircle; i++)
	{
		double thisAng = d_ang * i;
		double radiusNow = tool_radius - tool_angle_radius + tool_angle_radius * sin(thisAng);
		double hightNow = tool_angle_radius - tool_angle_radius * cos(thisAng);
		CGeoCircle semiCircle_down;
		semiCircle_down.setCenter(0, 0, hightNow);
		semiCircle_down.setNormal(0, 0, 1);
		semiCircle_down.setVectorZeroDegree(1, 0, 0);
		semiCircle_down.setRadius(radiusNow);
		std::vector<CGeoPoint3D> one_circle = semiCircle_down.output_circlePts(num_pts_in_xyPlane_semiCircle_quadrant14, -90, 90);
		back_blade_cloud.pushBack(one_circle);
	}

	// step4: 计算前半部分刀底
	CCloud_Semicircle front_down;
	front_down.initialize3(tool_radius - tool_angle_radius, num_pts_in_xyPlane_semiCircle_quadrant14);
	CDelaunayMesh resMesh_down = front_down.output_mesh();

	CDelaunayMesh resMesh = back_blade_cloud.output_mesh();
	resMesh.addMesh(init_back_mesh);
	resMesh.addMesh(resMesh_down);

	CRobotMatrix  mat1 = getMatrix_clp(_thisPt, _dirMov);
	resMesh = resMesh.transform(mat1);

	return resMesh;
}


//std::vector<CDelaunayMesh> CDelaunayToolRoundNose::createArcsWithSmallRadius(InfoGArc _info, double _error)
//{
//	std::vector<CDelaunayMesh> res_meshes;
//
//	CGPos6 pos_s = _info.p_start;
//	CGPos6 pos_e = _info.p_end;
//	CGPos3 pos_c = _info.p_center;
//	int elem_axis = _info.planeID;
//
//	int ifAcw = (_info.ifAcw == true ? 1 : 0);
//
//	CNCInterpolate interp_tool;
//	std::vector<CGeoVector3D> res = interp_tool.Interpolate(pos_s, pos_e, pos_c, elem_axis, ifAcw, _error);
//
//	int num = res.size();
//	for (int i = 0; i < num; i++)
//	{
//		CGeoVector3D thisV = res.at(i);
//		CRobotMatrix thisM;
//		thisM.SetRobotMatrixPos(thisV.x(), thisV.y(), thisV.z());
//		CDelaunayMesh thismesh = init_mesh;
//		thismesh = thismesh.transform(thisM);
//		res_meshes.push_back(thismesh);
//		dirX_lastOrder = thisM.GetRobotMatrixVecX(); // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//	}
//
//	return res_meshes;
//}

//CDelaunayMesh CDelaunayToolRoundNose::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res_mesh;
//
//	int path_num = _input_path.number();
//
//	// 求中间mesh
//	CCloud_squareArray mid_cloud;
//
//	InfoPosMachineTool one_order = _input_path.one_block.at(0);
//	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
//	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
//
//	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量
//	CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
//	CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
//	CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//	dirX_lastOrder = dir2; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//
//	for (int i = 0; i < path_num; i++)
//	{
//		CRobotMatrix  mat_p;
//
//		if (i != path_num - 1)
//		{
//			InfoPosMachineTool this_order = _input_path.one_block.at(i);
//			InfoPosMachineTool next_order = _input_path.one_block.at(i + 1);
//			CGeoVector3D  dir = getDirection(this_order, next_order);
//			mat_p = getMatrix_clp(this_order, dir);
//		}
//		else
//		{
//			mat_p = mat2;
//		}
//
//		int num_frame = sectional_frame.size();
//		std::vector<CGeoPoint3D> thisVec;
//		for (int j = 0; j < num_frame; j++)
//		{
//			thisVec.push_back(mat_p * sectional_frame.at(j));
//		}
//
//		mid_cloud.pushBack(thisVec);
//	}
//
//	res_mesh = mid_cloud.output_mesh();
//
//	// 求后mesh
//	CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
//	res_mesh.addMesh(back_mesh);
//
//	// 求前mesh
//	CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//	res_mesh.addMesh(front_mesh);
//
//	return res_mesh;
//}

//CDelaunayMesh CDelaunayToolRoundNose::createLine(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res;
//
//	int path_num = _input_path.number();
//
//	// 求中间mesh
//	CCloud_squareArray mid_cloud;
//
//	InfoPosMachineTool one_order = _input_path.one_block.at(0);
//	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
//	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
//	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量
//
//	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
//	double ang_t_m = dirT.Angle(dir1);
//	if (!(abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2))
//	{
//		CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
//		CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
//		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//		dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//
//		std::vector<CGeoPoint3D> firstVec;
//		std::vector<CGeoPoint3D> secondVec;
//		int num = sectional_frame.size();
//		for (int i = 0; i < num; i++)
//		{
//			firstVec.push_back(mat1 * sectional_frame.at(i));
//			secondVec.push_back(mat2 * sectional_frame.at(i));
//		}
//		mid_cloud.pushBack(firstVec);
//		mid_cloud.pushBack(secondVec);
//
//		res = mid_cloud.output_mesh();
//
//		// 求后mesh
//		CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
//		res.addMesh(back_mesh);
//
//		// 求前mesh
//		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//		res.addMesh(front_mesh);
//	}
//	else
//	{
//		// CGeoVector3D  dir2(1.0, 0.0, 0.0);
//		CGeoVector3D  dir2 = dirX_lastOrder;
//		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//		// 与前面if内容有区别，同时做关于mat2的变换
//		// 求后mesh
//		CDelaunayMesh back_mesh = init_back_mesh.transform(mat2);
//		res.addMesh(back_mesh);
//
//		// 求前mesh
//		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//		res.addMesh(front_mesh);
//	}
//
//	//res.output_stl_file();
//
//	return res;
//}