#include "stdafx.h"
#include "CDelaunayToolBall.h"
#include "CCloud_Semiball.h"
#include "CNCInterpolate.h"

CDelaunayToolBall::CDelaunayToolBall(){}
CDelaunayToolBall::~CDelaunayToolBall(){}

void CDelaunayToolBall::inputToolInfo(InfoTool& _toolSet, double _error)
{
	// 赋值相关的参数
	tool_radius = _toolSet.tool_radius;
	tool_length = _toolSet.tool_length;
	m_error = _error;

	// 刀刃在X=0处，YZ平面内34象限的截面半圆，圆心在原点处
	int num = (INT)(PI / acos((tool_radius - m_error) / tool_radius)) + 1;
	double d_ang = PI / (double)num;
	for (int i = 0; i < num + 1; i++)
	{
		double _y = tool_radius * cos(-PI + d_ang * (double)i);
		double _z = tool_radius * sin(-PI + d_ang * (double)i);
		CGeoPoint3D thisP(0, _y, _z);
		bladeMargin_semiCircle_yzPlane_x0.push_back(thisP);
	}


	CCloud_Semicircle xy_circle;
	xy_circle.initialize(tool_radius, m_error, 0.0);
	bladeMargin_semiCircle_xyPlane_z0 = xy_circle.getMarginPoints();

	// 构造前半部分刀具的盖
	base_circle.initialize(_toolSet.tool_radius, _error, tool_length);
	init_front_mesh_withoutBlade = base_circle.output_mesh();

	// 构造前半部分刀具的底边,因为球头刀刀具刀位点在球头尖端，因此弧形底边在半径高的地方
	CCloud_Semicircle front_cloud_down;
	front_cloud_down.initialize(_toolSet.tool_radius, _error, tool_radius);

	// 底面半球
	CGeoPoint3D _center_p(0, 0, tool_radius);
	CCloud_Semiball front_cloud_ball;
	front_cloud_ball.initialize(_toolSet.tool_radius, _error, -90.0, 90.0, _center_p);
	CDelaunayMesh ball_mesh = front_cloud_ball.output_mesh();
	init_front_mesh.addMesh(ball_mesh);

	// 构造底和盖之间的半圆柱面
	CCloud_squareArray semi_cylinder;
	std::vector<CGeoPoint3D> line_up = base_circle.getMarginPoints();
	std::vector<CGeoPoint3D> line_down = front_cloud_down.getMarginPoints();
	semi_cylinder.pushBack(line_down);
	semi_cylinder.pushBack(line_up);
	CDelaunayMesh front_mesh_middle = semi_cylinder.output_mesh();
	init_front_mesh_withoutBlade.addMesh(front_mesh_middle);
	init_front_mesh.addMesh(init_front_mesh_withoutBlade);

	// 构造back方向的圆柱面，是front圆柱面绕Z轴旋转180度
	CRobotMatrix m_rot;
	m_rot.SetRobotMatrix(0, 0, 0, 0, 0, 180);
	init_back_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(m_rot);
	init_back_mesh = init_front_mesh.transform(m_rot);

	front_down_left.SetCoord(0, (-1) * tool_radius, tool_radius);
	front_down_right.SetCoord(0, tool_radius, tool_radius);
	front_up_left.SetCoord(0, (-1) * tool_radius, tool_length);
	front_up_right.SetCoord(0, tool_radius, tool_length);

	// 两瓣合在一起是整个刀具
	init_mesh.addMesh(init_front_mesh);
	init_mesh.addMesh(init_back_mesh);

	//init_mesh.output_stl_file();
}

CDelaunayMesh CDelaunayToolBall::createLine(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res_mesh;

	int path_num = _input_path.number();
	CDelaunayMesh front_semiBall;
	CDelaunayMesh back_semiBall;
	CCloud_squareArray mid_cloud;      // 求中间mesh
	InfoPosMachineTool one_order = _input_path.one_block.at(0);
	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
	CGeoVector3D  dir1 = getDirection(one_order, last_order);   // 加工方向矢量

	CRobotMatrix  mat0;
	CRobotMatrix  mate;

	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	double ang_t_m = dirT.Angle(dir1);
	if (!(abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2))
	{
		// 首个刀位点处的中间截面线
		CRobotMatrix  mat0 = getMatrix_clp(one_order, dir1);
		std::vector<CGeoPoint3D> firstVec;
		CRobotMatrix  mat0_blade = getMatrix_clp_fixedX(one_order, dir1, tool_radius);
		for (int i = 0; i < bladeMargin_semiCircle_yzPlane_x0.size(); i++)
		{
			firstVec.push_back(mat0_blade * bladeMargin_semiCircle_yzPlane_x0.at(i));
		}
		firstVec.push_back(mat0 * front_up_right);
		firstVec.push_back(mat0 * front_up_left);
		firstVec.push_back(mat0 * front_down_left);
		mid_cloud.pushBack(firstVec);

		// 最后刀位点处的中间截面线
		CRobotMatrix  mate = getMatrix_clp(last_order, dir1);
		std::vector<CGeoPoint3D> secondVec;
		CRobotMatrix  mate_blade = getMatrix_clp_fixedX(last_order, dir1, tool_radius);
		for (int i = 0; i < bladeMargin_semiCircle_yzPlane_x0.size(); i++)
		{
			secondVec.push_back(mate_blade * bladeMargin_semiCircle_yzPlane_x0.at(i));
		}
		secondVec.push_back(mate * front_up_right);
		secondVec.push_back(mate * front_up_left);
		secondVec.push_back(mate * front_down_left);
		mid_cloud.pushBack(secondVec);

		// 在总mesh中加入中间面
		res_mesh = mid_cloud.output_mesh();

		// 首个刀位点处的半个刀具
		back_semiBall  = createBackSemiBlade(one_order, dir1);
		// 最末刀位点处的半个刀具
		front_semiBall = createFrontSemiBlade(last_order, dir1);

		// 求后mesh
		CDelaunayMesh back_mesh_withoutBlade = init_back_mesh_withoutBlade.transform(mat0);
		res_mesh.addMesh(back_mesh_withoutBlade);
		CDelaunayMesh back_mesh = back_semiBall.transform(mat0);

		// 求前mesh
		CDelaunayMesh front_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(mate);
		res_mesh.addMesh(front_mesh_withoutBlade);
		CDelaunayMesh front_mesh = front_semiBall.transform(mate);

		res_mesh.addMesh(back_mesh);
		res_mesh.addMesh(front_mesh);
	}
	else
	{
		CGeoVector3D  dir2 = dirX_lastOrder;
		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
		CDelaunayMesh z_dir_mesh = init_mesh.transform(mat2);
		res_mesh.addMesh(z_dir_mesh);
	}

	return res_mesh;
}

CDelaunayMesh CDelaunayToolBall::createLines(InfoPosMachineToolBlock& _input_path)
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
			dirX_lastOrder = dir; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
		}
		else
		{
			dir = dirX_lastOrder;
		}
		CRobotMatrix  mat = getMatrix_clp(this_order, dir);

		std::vector<CGeoPoint3D> firstVec;
		CRobotMatrix  mat_blade = getMatrix_clp_fixedX(this_order, dir, tool_radius);
		for (int i = 0; i < bladeMargin_semiCircle_yzPlane_x0.size(); i++)
		{
			firstVec.push_back(mat_blade * bladeMargin_semiCircle_yzPlane_x0.at(i));
		}
		firstVec.push_back(mat * front_up_right);
		firstVec.push_back(mat * front_up_left);
		firstVec.push_back(mat * front_down_left);
		mid_cloud.pushBack(firstVec);

		if (i == 0)
		{
			back_semiBall = createBackSemiBlade(this_order, dir);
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
	CDelaunayMesh back_mesh = back_semiBall.transform(mat0);
	res_mesh.addMesh(back_mesh);

	// 求前mesh
	CDelaunayMesh front_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(mate);
	res_mesh.addMesh(front_mesh_withoutBlade);
	CDelaunayMesh front_mesh = front_semiBall.transform(mate);
	res_mesh.addMesh(front_mesh);

	return res_mesh;
}

CDelaunayMesh CDelaunayToolBall::createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id)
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

	std::vector<CGeoPoint3D> baseVec;
	baseVec.push_back(front_up_left);
	baseVec.push_back(front_up_right);
	baseVec.push_back(front_down_right);
	int num = (INT)(PI / asin(m_error / tool_radius)) + 1;
	double d_ang = PI / (double)num;
	for (int i = 1; i < num; i++)
	{
		double _y = tool_radius * sin(PI / 2 + d_ang * (double)i);
		double _z = tool_radius * cos(PI / 2 + d_ang * (double)i) + tool_radius;
		CGeoPoint3D thisP(0, _y, _z);
		baseVec.push_back(thisP);
	}
	baseVec.push_back(front_down_left);
	baseVec.push_back(front_up_left);

	// 圆心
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

		int num_frame = baseVec.size();
		std::vector<CGeoPoint3D> thisVec;
		for (int j = 0; j < num_frame; j++)
		{
			thisVec.push_back(mat_p * baseVec.at(j));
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

CDelaunayMesh CDelaunayToolBall::createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	CCloud_squareArray mid_cloud;

	// 求方向矢量和刀具矢量的夹角
	CGeoVector3D toolDir = _thisPt.getToolVector();
	double ang_toolDir_moveDir = toolDir.Angle(_dirMov);
	double ang_step = asin(m_error / tool_radius);

	//// 刀刃在X=0处，YZ平面内14象限的截面半圆
	//CCloud_Semicircle xy_circle; 
	//xy_circle.initialize(tool_radius, m_error, 0.0);
	//std::vector<CGeoPoint3D> xy_circle_margin = xy_circle.getMarginPoints();
	//int num_pts = xy_circle_margin.size();

	int num_pts = bladeMargin_semiCircle_xyPlane_z0.size();

	int num_sweep = (INT)(ang_toolDir_moveDir / ang_step) + 1;
	ang_step = ang_toolDir_moveDir / (double)num_sweep;
	for (int i = 0; i < num_sweep + 1; i++)
	{
		double this_ang = ang_step * i;
		CRobotMatrix this_m;
		this_m.SetRobotMatrix(0, 0, tool_radius, 0, this_ang * 180 / PI, 0);

		std::vector<CGeoPoint3D> sweepVec;
		//for (int j = 0; j < num_pts; j++)
		//{
		//	sweepVec.push_back(this_m * xy_circle_margin.at(j));
		//}
		for (int j = 0; j < num_pts; j++)
		{
			sweepVec.push_back(this_m * bladeMargin_semiCircle_xyPlane_z0.at(j));
		}
		mid_cloud.pushBack(sweepVec);
	}

	CDelaunayMesh res_mesh = mid_cloud.output_mesh();

	return res_mesh;
}

CDelaunayMesh CDelaunayToolBall::createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	CCloud_squareArray mid_cloud;

	// 求方向矢量和刀具矢量的夹角
	CGeoVector3D toolDir = _thisPt.getToolVector();
	double ang_toolDir_moveDir = toolDir.Angle(_dirMov);
	double ang_step = asin(m_error / tool_radius);

	//// 刀刃在Z=0处，XY平面内14象限的截面半圆
	//CCloud_Semicircle xy_circle;
	//xy_circle.initialize(tool_radius, m_error, 0.0);
	//std::vector<CGeoPoint3D> xy_circle_margin = xy_circle.getMarginPoints();
	//int num_pts = xy_circle_margin.size();

	int num_pts = bladeMargin_semiCircle_xyPlane_z0.size();

	int num_sweep = (INT)((PI - ang_toolDir_moveDir) / ang_step) + 1;
	ang_step = (PI - ang_toolDir_moveDir) / (double)num_sweep;
	for (int i = 0; i < num_sweep + 1; i++)
	{
		double this_ang = ang_toolDir_moveDir + ang_step * i;
		CRobotMatrix this_m;
		this_m.SetRobotMatrix(0, 0, tool_radius, 0, this_ang * 180 / PI, 0);

		std::vector<CGeoPoint3D> sweepVec;
		//for (int j = 0; j < num_pts; j++)
		//{
		//	sweepVec.push_back(this_m * xy_circle_margin.at(j));
		//}
		for (int j = 0; j < num_pts; j++)
		{
			sweepVec.push_back(this_m * bladeMargin_semiCircle_xyPlane_z0.at(j));
		}
		mid_cloud.pushBack(sweepVec);
	}

	CDelaunayMesh res_mesh = mid_cloud.output_mesh();

	return res_mesh;
}

//std::vector<CDelaunayMesh> CDelaunayToolBall::outputToolMeshes(InfoPosMachineToolBlock& _input_path)
//{
//	std::vector<CDelaunayMesh> res_meshes;
//
//	int path_num = _input_path.number();
//	if (path_num > 1)
//	{
//		if (_input_path.Gcode_type == 1)
//		{
//			CDelaunayMesh res_mesh;
//			if (_input_path.number() == 2)
//			{
//				res_mesh = createLine(_input_path);
//				//res_mesh.output_stl_file();
//				res_meshes.push_back(res_mesh);
//			}
//			else 
//			{
//				res_mesh = createLines(_input_path);
//				//res_mesh.output_stl_file();
//				res_meshes.push_back(res_mesh);
//			}
//
//		}
//		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius > tool_radius)
//		{
//			std::vector<CDelaunayMesh> meshes = createArcWithLargeRadius(_input_path);
//
//			int out_num = meshes.size();
//			for (int i = 0; i < out_num; i++)
//			{
//				res_meshes.push_back(meshes.at(i));
//			}
//		}
//		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius <= tool_radius)
//		{
//			std::vector<CDelaunayMesh> meshes = createArcsWithSmallRadius(_input_path, 0.01);
//
//			int out_num = meshes.size();
//			for (int i = 0; i < out_num; i++)
//			{
//				res_meshes.push_back(meshes.at(i));
//			}
//		}
//	}
//
//	return res_meshes;
//}


//std::vector<CDelaunayMesh> CDelaunayToolBall::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
//{
//	std::vector<CDelaunayMesh> res_all;
//
//	int path_num = _input_path.number();
//	int mid_num = INT(path_num / 2);
//
//	CDelaunayMesh first_mesh  = createSubArcWithLargeRadius(_input_path, 0, mid_num);
//	CDelaunayMesh second_mesh = createSubArcWithLargeRadius(_input_path, mid_num, path_num - 1);
//	res_all.push_back(first_mesh);
//	res_all.push_back(second_mesh);
//
//	return res_all;
//}


//CDelaunayMesh CDelaunayToolBall::createLine(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res_mesh;
//
//	// 求中间mesh
//	int path_num = _input_path.number();
//	CCloud_squareArray mid_cloud;
//
//	InfoPosMachineTool one_order = _input_path.one_block.at(0);
//	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
//	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
//	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量
//
//	std::vector<CGeoPoint3D> midVec;
//	int num = (INT)(PI / asin(m_error / tool_radius)) + 1;
//	double d_ang = PI / (double)num;
//	for (int i = 1; i < num; i++)
//	{
//		double _y = tool_radius * sin(PI / 2 + d_ang * (double)i);
//		double _z = tool_radius * cos(PI / 2 + d_ang * (double)i) + tool_radius;
//		CGeoPoint3D thisP(0, _y, _z);
//		midVec.push_back(thisP);
//	}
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
//		firstVec.push_back(mat1 * front_up_left);
//		firstVec.push_back(mat1 * front_up_right);
//		firstVec.push_back(mat1 * front_down_right);
//		for (int i = 0; i < midVec.size(); i++)
//		{
//			firstVec.push_back(mat1 * midVec.at(i));
//		}
//		firstVec.push_back(mat1 * front_down_left);
//		firstVec.push_back(mat1 * front_up_left);
//		mid_cloud.pushBack(firstVec);
//
//		std::vector<CGeoPoint3D> secondVec;
//		secondVec.push_back(mat2 * front_up_left);
//		secondVec.push_back(mat2 * front_up_right);
//		secondVec.push_back(mat2 * front_down_right);
//		for (int i = 0; i < midVec.size(); i++)
//		{
//			secondVec.push_back(mat2 * midVec.at(i));
//		}
//		secondVec.push_back(mat2 * front_down_left);
//		secondVec.push_back(mat2 * front_up_left);
//		mid_cloud.pushBack(secondVec);
//
//		res_mesh = mid_cloud.output_mesh();
//
//		// 求后mesh
//		CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
//		res_mesh.addMesh(back_mesh);
//
//		// 求前mesh
//		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//		res_mesh.addMesh(front_mesh);
//	}
//	else
//	{
//		//CGeoVector3D  dir2(1.0, 0.0, 0.0);
//		CGeoVector3D  dir2 = dirX_lastOrder;
//		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//		// 与前面if内容有区别，同时做关于mat2的变换
//		//// 求后mesh
//		//CDelaunayMesh back_mesh = init_back_mesh.transform(mat2);
//		//res_mesh.addMesh(back_mesh);
//
//		//// 求前mesh
//		//CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//		//res_mesh.addMesh(front_mesh);
//		CDelaunayMesh z_dir_mesh = init_mesh.transform(mat2);
//		res_mesh.addMesh(z_dir_mesh);
//	}
//
//	return res_mesh;
//}
//
//CDelaunayMesh CDelaunayToolBall::createLines(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res_mesh;
//
//	CDelaunayMesh front_semiBall;
//	CDelaunayMesh back_semiBall;
//	// 求中间mesh
//	int path_num = _input_path.number();
//	CCloud_squareArray mid_cloud;
//	CRobotMatrix  mat0;
//	CRobotMatrix  mate;
//
//	//std::vector<CGeoPoint3D> midVec;
//	//int num = (INT)(PI / asin(m_error / tool_radius)) + 1;
//	//double d_ang = PI / (double)num;
//	//for (int i = 1; i < num; i++)
//	//{
//	//	double _y = tool_radius * sin(PI / 2 + d_ang * (double)i);
//	//	double _z = tool_radius * cos(PI / 2 + d_ang * (double)i) + tool_radius;
//	//	CGeoPoint3D thisP(0, _y, _z);
//	//	midVec.push_back(thisP);
//	//}
//
//	for (int i = 0; i < path_num; i++)
//	{
//		InfoPosMachineTool this_order = _input_path.one_block.at(i);
//		CGeoVector3D  dir;
//
//		if (i + 1 < path_num)
//		{
//			InfoPosMachineTool next_order = _input_path.one_block.at(i + 1);
//			dir = getDirection(this_order, next_order);   // 加工方向矢量
//			dirX_lastOrder = dir; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//		}
//		else
//		{
//			dir = dirX_lastOrder;
//		}
//		CRobotMatrix  mat = getMatrix_clp(this_order, dir);
//
//		std::vector<CGeoPoint3D> firstVec;
//		firstVec.push_back(mat * front_up_left);
//		firstVec.push_back(mat * front_up_right);
//		firstVec.push_back(mat * front_down_right);
//		CRobotMatrix  mat_blade = getMatrix_clp_fixedX(this_order, dir, tool_radius);
//		for (int i = 0; i < bladeMargin_semiCircle_yzPlane_x0.size(); i++)
//		{
//			firstVec.push_back(mat_blade * bladeMargin_semiCircle_yzPlane_x0.at(i));
//		}
//		firstVec.push_back(mat * front_down_left);
//		firstVec.push_back(mat * front_up_left);
//		mid_cloud.pushBack(firstVec);
//
//		if (i == 0)
//		{
//			back_semiBall = createBackSemiBlade(this_order, dir);
//			mat0 = mat;
//		}
//
//		if (i == path_num - 1)
//		{
//			front_semiBall = createFrontSemiBlade(this_order, dir);
//			mate = mat;
//		}
//	}
//
//	res_mesh = mid_cloud.output_mesh();
//
//	// 求后mesh
//	CDelaunayMesh back_mesh_withoutBlade = init_back_mesh_withoutBlade.transform(mat0);
//	res_mesh.addMesh(back_mesh_withoutBlade);
//	CDelaunayMesh back_mesh = back_semiBall.transform(mat0);
//	res_mesh.addMesh(back_mesh);
//
//	// 求前mesh
//	CDelaunayMesh front_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(mate);
//	res_mesh.addMesh(front_mesh_withoutBlade);
//	CDelaunayMesh front_mesh = front_semiBall.transform(mate);
//	res_mesh.addMesh(front_mesh);
//
//	return res_mesh;
//}

//std::vector<CDelaunayMesh> CDelaunayToolBall::createArcsWithSmallRadius(InfoGArc _info, double _error)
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

//CDelaunayMesh CDelaunayToolBall::outputToolMesh(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res_mesh;
//
//	int path_num = _input_path.number();
//	if (path_num > 1)
//	{
//		if (_input_path.Gcode_type == 1)
//		{
//			res_mesh = createLine(_input_path);
//		}
//		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius > tool_radius)
//		{
//			res_mesh = createArcWithLargeRadius(_input_path);
//		}
//		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius <= tool_radius)
//		{
//			res_mesh = createArcWithSmallRadius(_input_path.GCode_info, m_error);
//			CRobotMatrix  mat2 = getMatrix_clp(_input_path.GCode_info);
//			res_mesh = res_mesh.transform(mat2);
//		}
//	}
//
//	return res_mesh;
//}

//CDelaunayMesh CDelaunayToolBall::createArcWithSmallRadius(InfoGArc _info, double _error)
//{
//	CDelaunayMesh res_mesh;
//
//	// 求初始和终止两个点的中间点
//	CGeoPoint3D p_start(_info.p_start.p[0], _info.p_start.p[1], _info.p_start.p[2]);
//	CGeoPoint3D p_end(_info.p_end.p[0], _info.p_end.p[1], _info.p_end.p[2]);
//	CGeoPoint3D p_center(_info.p_center.p[0], _info.p_center.p[1], _info.p_center.p[2]);
//	CGeoPoint3D p_mid = 0.5 * (p_start + p_end);
//	// 求取相交点
//	CGeoVector3D dir_intersect = p_center - p_mid;
//	double dis_s_e = p_start.DistanceFromPoint(p_end);
//	double dis_intersect = sqrt(tool_radius * tool_radius - 0.25 * dis_s_e * dis_s_e) - dir_intersect.Length();
//	dir_intersect.Normalize();
//	CGeoPoint3D p_intersect = p_center + dis_intersect * dir_intersect;
//	// 求起始半圆角度步长
//	CGeoVector3D dir_x(1, 0, 0);
//	CGeoVector3D dir_start_to_intersect = p_intersect - p_start;
//	dir_start_to_intersect.Normalize();
//	double angle_x_to_intersect = dir_x.Angle(dir_start_to_intersect) * 180 / PI;
//	double ang_step = asin(_error / tool_radius) * 180 / PI; 
//	int num = (INT)(angle_x_to_intersect / ang_step) + 1;
//	ang_step = angle_x_to_intersect / (double)num;
//
//	// 底面起始半球
//	CCloud_Semiball front_cloud_ball;
//	front_cloud_ball.initialize(tool_radius, _error, 0.0, angle_x_to_intersect);
//	int line_pt_num = (INT)dis_intersect / _error + 1;
//	double line_error = dis_intersect / (double)line_pt_num;
//	CGeoPoint3D P0(0, 0, 0);
//	for (int i = line_pt_num-1; i > -1; i--)
//	{
//		CGeoPoint3D thisP = P0 + dir_intersect * (double)i * line_error;
//		front_cloud_ball.addMarginPoints(thisP);
//	}
//	CDelaunayMesh ball_mesh = front_cloud_ball.output_mesh(); // 小瓜瓣类
//	res_mesh.addMesh(ball_mesh);
//
//	// 起始外圆弧
//	std::vector<CGeoPoint3D> vec_arc_start;   // 小瓜瓣边缘
//	// 以圆弧原点为原点计算
//	for (int i = 0; i < num + 1; i++)
//	{
//		double angleNow = double(i) * ang_step;
//		double x = tool_radius * cos(angleNow / 180 * PI) + _info.radius;
//		double y = tool_radius * sin(angleNow / 180 * PI);
//		CGeoPoint3D p_temp(x, y, 0);
//		vec_arc_start.push_back(p_temp);
//	}
//
//	// 处理大圆弧和瓜瓣
//	// 水平方向角
//	double ang_step_horizontal = asin(_error / (_info.radius + tool_radius)) * 180 / PI; // 角度
//	int num_step_horizontal = (INT)(abs(_info.ang_move) * 0.5 / ang_step_horizontal) + 1;
//	ang_step_horizontal = _info.ang_move * 0.5 / (double)num_step_horizontal;
//	// 竖直平面角
//	double ang_theta_vertical = 180 - acos(_info.radius/ tool_radius) * 180 / PI;
//	int num_step_vertical = ang_theta_vertical / ang_step + 1;
//	double ang_step_vertical = ang_theta_vertical / (double)num_step_vertical;
//
//	CCloud_squareArray array_half_large;  
//	std::vector<CGeoPoint3D> vec_arc_half_large;  // 大瓜瓣边缘
//	for (int i = 0; i < num_step_horizontal+1; i++)
//	{
//		// 中间大瓜瓣
//		double phi = double(i) * ang_step_horizontal; // 水平方向的旋转角
//		std::vector<CGeoPoint3D> one_curve_frame;
//		for (int j = 0; j < num_step_vertical+1; j++)
//		{
//			double theta = double(j) * ang_step_vertical; // 竖直方向的旋转角
//
//			double dis = tool_radius * cos(theta * PI / 180) + _info.radius;
//			double _z = (-1) * tool_radius * sin(theta * PI / 180);
//			double _x = dis * cos(phi * PI / 180);
//			double _y = dis * sin(phi * PI / 180);
//
//			CGeoPoint3D tempP(_x, _y, _z);
//			one_curve_frame.push_back(tempP);
//		}
//		array_half_large.pushBack(one_curve_frame);
//
//		// 中间大圆弧
//		double angleNow = double(i) * ang_step_horizontal;
//		double x_edge = (_info.radius + tool_radius) * cos(angleNow / 180 * PI);
//		double y_edge = (_info.radius + tool_radius) * sin(angleNow / 180 * PI);
//		CGeoPoint3D p_temp(x_edge, y_edge, 0);
//		vec_arc_half_large.push_back(p_temp);
//	}
//	CDelaunayMesh large_ball_mesh = array_half_large.output_mesh(); // 大瓜瓣类
//	res_mesh.addMesh(large_ball_mesh);
//	
//	reverse(vec_arc_start.begin(), vec_arc_start.end());
//	vec_arc_start.insert(vec_arc_start.end(), vec_arc_half_large.begin(), vec_arc_half_large.end());
//
//	//// 镜像
//	// 对二维边缘镜像
//	double A1 = p_intersect.yCoord() - p_center.yCoord();
//	double B1 = -1 * (p_intersect.xCoord() - p_center.xCoord());
//	double C1 = 0;
//
//	std::vector<CGeoPoint3D> vec_arc_end;
//	num = vec_arc_start.size();
//	for (int i = 0; i < num; i++)
//	{
//		double x1 = vec_arc_start.at(i).xCoord();
//		double y1 = vec_arc_start.at(i).yCoord();
//		double x2 = x1 - 2 * A1 * (A1 * x1 + B1 * y1 + C1) / (A1 * A1 + B1 * B1);
//		double y2 = y1 - 2 * B1 * (A1 * x1 + B1 * y1 + C1) / (A1 * A1 + B1 * B1);
//		CGeoPoint3D p_temp(x2, y2, 0);
//		vec_arc_end.push_back(p_temp);
//	}
//	reverse(vec_arc_end.begin(), vec_arc_end.end());
//	vec_arc_start.insert(vec_arc_start.end(), vec_arc_end.begin(), vec_arc_end.end());
//
//	// 对三维弧面镜像
//	double A2 = dir_intersect.y();
//	double B2 = dir_intersect.x();
//	double C2 = 0;
//	double D2 = 0;
//	CDelaunayMesh mirror_ball_small = ball_mesh.mirror(A2, B2, C2, D2);
//	CDelaunayMesh mirror_ball_large = large_ball_mesh.mirror(A2, B2, C2, D2);
//	res_mesh.addMesh(mirror_ball_small);
//	res_mesh.addMesh(mirror_ball_large);
//
//	// 侧面点集
//	CCloud_squareArray side_face;
//	side_face.pushBack(vec_arc_start);
//	num = vec_arc_start.size();
//	std::vector<CGeoPoint3D> vec_arc_start_up;
//	for (int i = 0; i < num; i++)
//	{
//		CGeoPoint3D temp_p(vec_arc_start.at(i).xCoord(), vec_arc_start.at(i).yCoord(), tool_length);
//		vec_arc_start_up.push_back(temp_p);
//	}
//	side_face.pushBack(vec_arc_start_up);
//
//	// 盖
//	CCloud_Semicircle up_face;
//	up_face.pushBack(vec_arc_start_up);
//	up_face.setCenter(p_center.xCoord(), p_center.yCoord(), p_center.zCoord() + tool_length);
//	CDelaunayMesh face2 = up_face.output_mesh();
//
//	res_mesh = side_face.output_mesh();
//	res_mesh.addMesh(face2);
//
//	return res_mesh;
//}

//CDelaunayMesh CDelaunayToolBall::createLine(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res_mesh;
//
//	// 求中间mesh
//	int path_num = _input_path.number();
//	CCloud_squareArray mid_cloud;
//
//	InfoPosMachineTool one_order = _input_path.one_block.at(0);
//	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
//	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
//	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量
//
//	std::vector<CGeoPoint3D> midVec;
//	int num = (INT)(PI / asin(m_error / tool_radius)) + 1;
//	double d_ang = PI / (double)num;
//	for (int i = 1; i < num; i++)
//	{
//		double _y = tool_radius * sin(PI / 2 + d_ang * (double)i);
//		double _z = tool_radius * cos(PI / 2 + d_ang * (double)i) + tool_radius;
//		CGeoPoint3D thisP(0, _y, _z);
//		midVec.push_back(thisP);
//	}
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
//		firstVec.push_back(mat1 * front_up_left);
//		firstVec.push_back(mat1 * front_up_right);
//		firstVec.push_back(mat1 * front_down_right);
//		for (int i = 0; i < midVec.size(); i++)
//		{
//			firstVec.push_back(mat1 * midVec.at(i));
//		}
//		firstVec.push_back(mat1 * front_down_left);
//		firstVec.push_back(mat1 * front_up_left);
//		mid_cloud.pushBack(firstVec);
//
//		std::vector<CGeoPoint3D> secondVec;
//		secondVec.push_back(mat2 * front_up_left);
//		secondVec.push_back(mat2 * front_up_right);
//		secondVec.push_back(mat2 * front_down_right);
//		for (int i = 0; i < midVec.size(); i++)
//		{
//			secondVec.push_back(mat2 * midVec.at(i));
//		}
//		secondVec.push_back(mat2 * front_down_left);
//		secondVec.push_back(mat2 * front_up_left);
//		mid_cloud.pushBack(secondVec);
//
//		res_mesh = mid_cloud.output_mesh();
//
//		// 求后mesh
//		CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
//		res_mesh.addMesh(back_mesh);
//
//		// 求前mesh
//		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//		res_mesh.addMesh(front_mesh);
//	}
//	else
//	{
//		CGeoVector3D  dir2 = dirX_lastOrder;
//		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//		CDelaunayMesh z_dir_mesh = init_mesh.transform(mat2);
//		res_mesh.addMesh(z_dir_mesh);
//	}
//
//	return res_mesh;
//}