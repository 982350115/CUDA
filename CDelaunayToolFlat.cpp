#include "stdafx.h"
#include "CDelaunayToolFlat.h"
#include "CCloud_squareArray.h"
#include "CNCInterpolate.h"

CDelaunayToolFlat::CDelaunayToolFlat()
{

}

CDelaunayToolFlat::~CDelaunayToolFlat()
{

}

void CDelaunayToolFlat::inputToolInfo(InfoTool& _toolSet, double _error)
{
	// step1: 赋值重要参数
	tool_radius = _toolSet.tool_radius;
	tool_length = _toolSet.tool_length;
	m_error = _error;

	// step2: 初始化刀具底上的半圆弧线,构造前半部分刀具的底,在z=0的xy平面内
	base_circle.initialize(_toolSet.tool_radius, _error);
	CDelaunayMesh init_mesh_front_down = base_circle.output_mesh();

	// step3: 构造前半部分刀具的盖,在z=tool_length的xy平面内
	CRobotMatrix m_up;
	m_up.SetRobotMatrixPos(0, 0, _toolSet.tool_length);
	CCloud_Semicircle front_cloud_up = base_circle.transform(m_up);
	CDelaunayMesh init_mesh_front_up = front_cloud_up.output_mesh();

	// step4: 构造前面的柱面
	CCloud_squareArray semi_cylinder;
	std::vector<CGeoPoint3D> line_down = base_circle.getMarginPoints();
	std::vector<CGeoPoint3D> line_up = front_cloud_up.getMarginPoints();
	semi_cylinder.pushBack(line_down);
	semi_cylinder.pushBack(line_up);
	CDelaunayMesh init_mesh_front_middle = semi_cylinder.output_mesh();

	// step5: 构造前面的柱面
	init_front_mesh_withoutBlade = init_mesh_front_up;
	init_front_mesh_withoutBlade.addMesh(init_mesh_front_middle);
	init_front_mesh = init_front_mesh_withoutBlade;

	// step6: 构造back方向的圆柱面，是front圆柱面绕Z轴旋转180度
	CRobotMatrix m_rot;
	m_rot.SetRobotMatrix(0, 0, 0, 0, 0, 180);
	CDelaunayMesh init_front_mesh_add_blade = init_front_mesh;
	init_front_mesh_add_blade.addMesh(init_mesh_front_down);
	init_back_mesh = init_front_mesh_add_blade.transform(m_rot);
	init_back_mesh.addMesh(init_mesh_front_down);           // 前半底应该放在后面的网格内
	init_back_mesh_withoutBlade = init_front_mesh_withoutBlade.transform(m_rot);

	// step7: 得到刀具截面框
	sectional_frame  = base_circle.getMarginPoints();
	front_up_left    = front_cloud_up.getNegtiveEnd();
	front_up_right   = front_cloud_up.getPositiveEnd();
	front_down_left  = base_circle.getNegtiveEnd();
	sectional_frame.push_back(front_up_right);
	sectional_frame.push_back(front_up_left);
	sectional_frame.push_back(front_down_left);

	// 两瓣合在一起是整个刀具
	init_mesh.addMesh(init_front_mesh);
	init_mesh.addMesh(init_back_mesh);
}

CDelaunayMesh CDelaunayToolFlat::createLine(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res;

	// step1: 定义中间mesh、刀位点、刀具矢量和加工矢量
	int path_num = _input_path.number();
	CCloud_squareArray mid_cloud;
	InfoPosMachineTool one_order  = _input_path.one_block.at(0);
	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量

	// step2: 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	double ang_t_m = dirT.Angle(dir1);
	CRobotMatrix  mat1;
	CRobotMatrix  mat2;
	if (!(abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2))
	{
		// step2.1: 位姿矩阵
		if (ang_t_m <= PI / 2)
		{
			mat1 = getMatrix_clp(one_order, dir1);
			mat2 = getMatrix_clp(last_order, dir1);
		}
		else
		{
			dir1 = -1 * dir1;
			mat1 = getMatrix_clp(last_order, dir1);
			mat2 = getMatrix_clp(one_order, dir1);
		}
		dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

		// step2.2: 编织中间面
		std::vector<CGeoPoint3D> firstVec;
		std::vector<CGeoPoint3D> secondVec;
		int num_pts_in_frame = sectional_frame.size();
		for (int i = 0; i < num_pts_in_frame; i++)
		{
			firstVec.push_back(mat1 * sectional_frame.at(i));
			secondVec.push_back(mat2 * sectional_frame.at(i));
		}
		mid_cloud.pushBack(firstVec);
		mid_cloud.pushBack(secondVec);
		res = mid_cloud.output_mesh();

		// step2.3: 求后mesh
		CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
		res.addMesh(back_mesh);

		// step2.4: 求前mesh
		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
		res.addMesh(front_mesh);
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

CDelaunayMesh CDelaunayToolFlat::createLines(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res_mesh;

	// step1: 定义变量
	CCloud_squareArray mid_cloud;
	CRobotMatrix       mat0;
	CRobotMatrix       mate;

	// step2: 编织中间面
	int path_num = _input_path.number();
	for (int i = 0; i < path_num; i++)
	{
		// step2.1: 定义变换矩阵
		InfoPosMachineTool this_order = _input_path.one_block.at(i);
		CGeoVector3D  dirT(this_order.info[3], this_order.info[4], this_order.info[5]); // 刀具矢量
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

		double ang_t_m = dirT.Angle(dir);
		if (ang_t_m > PI / 2)
		{
			dir = -1 * dir;
		}

		CRobotMatrix  mat = getMatrix_clp(this_order, dir);

		// step2.2: 中间截面变换
		std::vector<CGeoPoint3D> midVec;
		int num_pts_in_frame = sectional_frame.size();
		for (int i = 0; i < num_pts_in_frame; i++)
		{
			midVec.push_back(mat * sectional_frame.at(i));
		}
		mid_cloud.pushBack(midVec);

		// step2.3: 中间截面变换矩阵的存储
		if (i == 0)
		{
			if (ang_t_m > PI / 2)
			{
				mate = mat;
			}
			else
			{
				mat0 = mat;
			}
			
		}

		if (i == path_num - 1)
		{
			if (ang_t_m > PI / 2)
			{
				mat0 = mat;
			}
			else
			{
				mate = mat;
			}
		}
	}
	res_mesh = mid_cloud.output_mesh();
	//res_mesh.output_stl_file();

	// step3: 求后mesh
	CDelaunayMesh back_mesh = init_back_mesh.transform(mat0);
	res_mesh.addMesh(back_mesh);
	//res_mesh.output_stl_file();

	// step4: 求前mesh
	CDelaunayMesh front_mesh = init_front_mesh.transform(mate);
	res_mesh.addMesh(front_mesh);
	//res_mesh.output_stl_file();

	return res_mesh;
}

CDelaunayMesh CDelaunayToolFlat::createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id)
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

	// 刀位点到圆心的矢量
	CGPos3 p_o = _input_path.GCode_info.p_center;
	CGeoPoint3D po(p_o.p[0], p_o.p[1], p_o.p[2]);

	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	for (int i = start_id; i < end_id+1; i++)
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

CDelaunayMesh CDelaunayToolFlat::createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	CDelaunayMesh resMesh;

	return resMesh;
}

CDelaunayMesh CDelaunayToolFlat::createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	CDelaunayMesh resMesh;

	return resMesh;
}


std::vector<CGeoPoint3D> CDelaunayToolFlat::createSectionProfile(InfoPosMachineTool& _thisPt, CGeoVector3D _movDir)
{
	std::vector<CGeoPoint3D> resPts;

	return resPts;
}


//std::vector<CDelaunayMesh> CDelaunayToolFlat::createArcsWithSmallRadius(InfoGArc _info, double _error)
//{
//	std::vector<CDelaunayMesh> res_meshes;
//
//	CGPos6 pos_s  = _info.p_start;
//	CGPos6 pos_e  = _info.p_end;
//	CGPos3 pos_c  = _info.p_center;
//	int elem_axis = _info.planeID;
//
//	int ifAcw = (_info.ifAcw == true? 1:0);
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
//		CDelaunayMesh thatmesh = thismesh.transform(thisM);
//		res_meshes.push_back(thatmesh);
//		thatmesh.output_stl_file();
//		dirX_lastOrder = thisM.GetRobotMatrixVecX(); // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//	}
//
//	return res_meshes;
//}

//std::vector<CDelaunayMesh> CDelaunayToolFlat::createArcsWithSmallRadius(InfoPosMachineToolBlock& _input_path, double _error)
//{
//	std::vector<CDelaunayMesh> res_meshes;
//
//	
//
//	int num = _input_path.one_block.size();
//	for (int i = 0; i < num; i++)
//	{
//		// 五轴此处修改补充
//		InfoPosMachineTool one_order = _input_path.one_block.at(i);
//		CGeoVector3D thisV(one_order.info[0], one_order.info[1], one_order.info[2]);
//		CRobotMatrix thisM;
//		thisM.SetRobotMatrixPos(thisV.x(), thisV.y(), thisV.z());
//		CDelaunayMesh thismesh = init_mesh;
//		CDelaunayMesh thatmesh = thismesh.transform(thisM);
//		res_meshes.push_back(thatmesh);
//		//thatmesh.output_stl_file();
//		dirX_lastOrder = thisM.GetRobotMatrixVecX(); // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//	}
//
//	return res_meshes;
//}

//CDelaunayMesh CDelaunayToolFlat::outputToolMesh(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res;
//
//	int path_num = _input_path.number();
//	if (path_num > 1)
//	{
//		if (_input_path.Gcode_type == 1 )
//		{
//			res = createLine(_input_path);
//		}
//		else if ( _input_path.Gcode_type == 2 && _input_path.GCode_info.radius > tool_radius )
//		{
//			res = createArcWithLargeRadius(_input_path);
//		}
//		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius <= tool_radius)
//		{
//			res = createArcWithSmallRadius(_input_path.GCode_info, m_error);
//			CRobotMatrix  mat2 = getMatrix_clp(_input_path.GCode_info);
//			res = res.transform(mat2);
//		}
//	}
//
//	return res;
//}

//CDelaunayMesh CDelaunayToolFlat::createArcWithSmallRadius(InfoGArc _info, double _error)
//{
//	CDelaunayMesh res;
//
//	// 求初始和终止两个点的中间点
//	CGeoPoint3D p_sta(_info.p_start.p[0], _info.p_start.p[1], _info.p_start.p[2]);
//	CGeoPoint3D p_end(_info.p_end.p[0], _info.p_end.p[1], _info.p_end.p[2]);
//	CGeoPoint3D p_cet(_info.p_center.p[0], _info.p_center.p[1], _info.p_center.p[2]);
//	CGeoPoint3D p_mid = 0.5 * (p_sta + p_end);
//
//	CGeoVector3D dir_short = p_cet - p_mid;
//	double dis_s_e = p_sta.DistanceFromPoint(p_end);
//	double dis_short = sqrt(tool_radius * tool_radius - 0.25* dis_s_e * dis_s_e) - dir_short.Length();
//	dir_short.Normalize();
//	CGeoPoint3D p_short = p_cet + dis_short * dir_short;
//
//	// 三个半圆当底
//	CCloud_Semicircle arc_s;
//	CCloud_Semicircle arc_e;
//
//	CGeoVector3D dir_x(1, 0, 0);
//	CGeoVector3D dir_start_to_connect = p_short - p_sta;
//	dir_start_to_connect.Normalize();
//	double angle = dir_x.Angle(dir_start_to_connect) *180 / PI;
//
//	double ang_step = asin(_error / _info.radius) *180 / PI; // 弧度
//	int num = (INT)(angle / ang_step) + 1;
//	ang_step = angle / (double)num;
//
//	
//	// 起始外圆弧
//	std::vector<CGeoPoint3D> vec_arc_start;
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
//	// 半个大圆弧
//	double l2 = _info.radius + tool_radius - _error;
//	double ang_step2 = acos(l2 / (_info.radius + tool_radius)) * 180 / PI; // 弧度
//	int num2 = (INT)(abs(_info.ang_move) * 0.5 / ang_step2) + 1;
//	ang_step = _info.ang_move * 0.5 / (double)num2;
//
//	std::vector<CGeoPoint3D> vec_arc_half_large;
//	for (int i = 0; i < num2; i++)
//	{
//		double angleNow = double(i) * ang_step;
//		double x = (_info.radius + tool_radius) * cos(angleNow / 180 * PI);
//		double y = (_info.radius + tool_radius) * sin(angleNow / 180 * PI);
//		CGeoPoint3D p_temp(x, y, 0);
//		vec_arc_half_large.push_back(p_temp);
//	}
//
//	reverse(vec_arc_start.begin(), vec_arc_start.end());
//	vec_arc_start.insert(vec_arc_start.end(), vec_arc_half_large.begin(), vec_arc_half_large.end());
//
//	// 镜像
//	double A = p_short.yCoord() - p_cet.yCoord();
//	double B = -1 * (p_short.xCoord() - p_cet.xCoord());
//	double C = 0;
//
//	std::vector<CGeoPoint3D> vec_arc_end;
//	num = vec_arc_start.size();
//	for (int i = 0; i < num; i++)
//	{
//		double x1 = vec_arc_start.at(i).xCoord();
//		double y1 = vec_arc_start.at(i).yCoord();
//		double x2 = x1 - 2 * A * (A * x1 + B * y1 + C) / (A * A + B * B);
//		double y2 = y1 - 2 * B * (A * x1 + B * y1 + C) / (A * A + B * B);
//		CGeoPoint3D p_temp(x2, y2, 0);
//		vec_arc_end.push_back(p_temp);
//	}
//	reverse(vec_arc_end.begin(), vec_arc_end.end());
//	vec_arc_start.insert(vec_arc_start.end(), vec_arc_end.begin(), vec_arc_end.end());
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
//	up_face.setCenter(p_cet.xCoord(), p_cet.yCoord(), p_cet.zCoord() + tool_length);
//	CDelaunayMesh face2 = up_face.output_mesh();
//
//	// 底
//	CCloud_Semicircle down_face;
//	down_face.pushBack(vec_arc_start);
//	down_face.setCenter(p_cet);
//	CDelaunayMesh face1 = down_face.output_mesh();
//	
//	res = side_face.output_mesh();
//	res.addMesh(face1);
//	res.addMesh(face2);
//
//	return res;
//}

//CDelaunayMesh CDelaunayToolFlat::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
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
//	CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
//	CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
//	CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//	dirX_lastOrder = dir2; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//
//	std::vector<CGeoPoint3D> baseVec;
//	baseVec.push_back(front_down_left);
//	baseVec.push_back(front_down_right);
//	baseVec.push_back(front_up_right);
//	baseVec.push_back(front_up_left);
//	baseVec.push_back(front_down_left);
//
//	// 刀位点到圆心的矢量
//	CGPos3 p_o = _input_path.GCode_info.p_center;
//	CGeoPoint3D po(p_o.p[0], p_o.p[1], p_o.p[2]);
//
//	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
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
//		//CGeoPoint3D  p_c(this_order.info[0], this_order.info[1], this_order.info[2]); 
//		//CGeoVector3D dir_o_p = p_c - po;// 刀位点到圆心矢量
//		//CGeoVector3D dir_p_n(this_order.info[3], this_order.info[4], this_order.info[5]); //刀具矢量
//		//CGeoVector3D dir_t = dir_o_p.Cross(dir_p_n); // 切线方向
//		//dir_t.Normalize();
//		//CRobotMatrix  mat_p = getMatrix_clp(this_order, dir_t);
//
//		int num_frame = baseVec.size();
//		std::vector<CGeoPoint3D> thisVec;
//		for (int j = 0; j < num_frame; j++)
//		{
//			thisVec.push_back(mat_p * baseVec.at(j));
//		}
//
//		mid_cloud.pushBack(thisVec);
//	}
//
//	//CDelaunayMesh mid_mesh = mid_cloud.output_mesh();
//	res = mid_cloud.output_mesh();
//
//	// 求后mesh
//	CDelaunayMesh back_mesh  = init_back_mesh.transform(mat1);
//	res.addMesh(back_mesh);
//	// 求前mesh
//	CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
//	res.addMesh(front_mesh);
//
//	return res;
//}


////不太成功：全弧+两端刀具
//std::vector<CDelaunayMesh> CDelaunayToolFlat::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
//{
//	std::vector<CDelaunayMesh> res_all;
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
//	CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
//	CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
//	CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//	dirX_lastOrder = dir2; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//
//	std::vector<CGeoPoint3D> baseVec;
//	baseVec.push_back(front_down_left);
//	baseVec.push_back(front_down_right);
//	baseVec.push_back(front_up_right);
//	baseVec.push_back(front_up_left);
//	baseVec.push_back(front_down_left);
//
//	// 刀位点到圆心的矢量
//	CGPos3 p_o = _input_path.GCode_info.p_center;
//	CGeoPoint3D po(p_o.p[0], p_o.p[1], p_o.p[2]);
//
//	CCloud_Semicircle mid_cloud_end1;
//	CCloud_Semicircle mid_cloud_end2;
//
//	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
//	for (int i = 0; i < path_num; i++)
//	{
//		CRobotMatrix  mat_p;
//		InfoPosMachineTool this_order;
//		InfoPosMachineTool next_order;
//		CGeoVector3D  dir_x_vir;
//
//		if (i != path_num - 1)
//		{
//			this_order = _input_path.one_block.at(i);
//			next_order = _input_path.one_block.at(i + 1);
//			dir_x_vir = getDirection(this_order, next_order);
//		}
//		else
//		{
//			this_order = _input_path.one_block.at(i);
//			dir_x_vir = dir2;
//		}
//		CGeoVector3D  dir_y(po.xCoord() - this_order.info[0], po.yCoord() - this_order.info[1], po.zCoord() - this_order.info[2]);
//		dir_y.Normalize();
//		CGeoVector3D  dir_z = dir_x_vir.Cross(dir_y);
//		dir_z.Normalize();
//		CGeoVector3D  dir_x = dir_y.Cross(dir_z);
//		dir_x.Normalize();
//		mat_p = getMatrix_clp(this_order, dir_x);
//
//		//CGeoPoint3D  p_c(this_order.info[0], this_order.info[1], this_order.info[2]); 
//		//CGeoVector3D dir_o_p = p_c - po;// 刀位点到圆心矢量
//		//CGeoVector3D dir_p_n(this_order.info[3], this_order.info[4], this_order.info[5]); //刀具矢量
//		//CGeoVector3D dir_t = dir_o_p.Cross(dir_p_n); // 切线方向
//		//dir_t.Normalize();
//		//CRobotMatrix  mat_p = getMatrix_clp(this_order, dir_t);
//
//		int num_frame = baseVec.size();
//		std::vector<CGeoPoint3D> thisVec;
//		for (int j = 0; j < num_frame; j++)
//		{
//			thisVec.push_back(mat_p * baseVec.at(j));
//		}
//
//		mid_cloud.pushBack(thisVec);
//	}
//
//	std::vector<CGeoPoint3D> end1_pts = mid_cloud.get_firstArray();
//	mid_cloud_end1.pushBack(end1_pts);
//	mid_cloud_end1.setCenter(end1_pts.at(0));
//
//	std::vector<CGeoPoint3D> end2_pts = mid_cloud.get_lastArray();
//	mid_cloud_end2.pushBack(end2_pts);
//	mid_cloud_end2.setCenter(end2_pts.at(0));
//
//	// 求中间mesh
//	CDelaunayMesh mid_mesh = mid_cloud.output_mesh();
//	CDelaunayMesh end1_mesh = mid_cloud_end1.output_mesh();
//	CDelaunayMesh end2_mesh = mid_cloud_end2.output_mesh();
//	mid_mesh.addMesh(end1_mesh);
//	mid_mesh.addMesh(end2_mesh);
//	res_all.push_back(mid_mesh);
//	mid_mesh.output_stl_file();
//	// 求后mesh
//	CDelaunayMesh thismesh = init_mesh;
//	CDelaunayMesh back_mesh = thismesh.transform(mat1);
//	res_all.push_back(back_mesh);
//	// 求前mesh
//	CDelaunayMesh thatmesh = init_mesh;
//	CDelaunayMesh front_mesh = thatmesh.transform(mat2);
//	res_all.push_back(front_mesh);
//
//	return res_all;
//}

//std::vector<CDelaunayMesh> CDelaunayToolFlat::outputToolMeshes(InfoPosMachineToolBlock& _input_path)
//{
//	std::vector<CDelaunayMesh> res_meshes;
//
//	int path_num = _input_path.number();
//	if (path_num > 1)
//	{
//		if (_input_path.Gcode_type == 1)
//		{
//			CDelaunayMesh one_mesh;
//			one_mesh = createLine(_input_path);
//			res_meshes.push_back(one_mesh);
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

//std::vector<CDelaunayMesh> CDelaunayToolFlat::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
//{
//	std::vector<CDelaunayMesh> res_all;
//
//	int path_num = _input_path.number();
//	int mid_num = INT(path_num / 2);
//
//	CDelaunayMesh first_mesh = createSubArcWithLargeRadius(_input_path, 0, mid_num);
//	CDelaunayMesh second_mesh = createSubArcWithLargeRadius(_input_path, mid_num, path_num-1);
//	res_all.push_back(first_mesh);
//	res_all.push_back(second_mesh);
//
//	return res_all;
//}

//CDelaunayMesh CDelaunayToolFlat::createLines(InfoPosMachineToolBlock& _input_path)
//{
//	CDelaunayMesh res_mesh;
//
//	// step1: 定义变量
//	CCloud_squareArray mid_cloud;
//	CRobotMatrix       mat0;
//	CRobotMatrix       mate;
//
//	// step2: 编织中间面
//	int path_num = _input_path.number();
//	for (int i = 0; i < path_num; i++)
//	{
//		// step2.1: 定义变换矩阵
//		InfoPosMachineTool this_order = _input_path.one_block.at(i);
//		CGeoVector3D  dir;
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
//		// step2.2: 中间截面变换
//		std::vector<CGeoPoint3D> midVec;
//		int num_pts_in_frame = sectional_frame.size();
//		for (int i = 0; i < num_pts_in_frame; i++)
//		{
//			midVec.push_back(mat * sectional_frame.at(i));
//		}
//		mid_cloud.pushBack(midVec);
//
//		// step2.3: 中间截面变换矩阵的存储
//		if (i == 0)
//		{
//			mat0 = mat;
//		}
//
//		if (i == path_num - 1)
//		{
//			mate = mat;
//		}
//	}
//	res_mesh = mid_cloud.output_mesh();
//
//	// step3: 求后mesh
//	CDelaunayMesh back_mesh = init_back_mesh.transform(mat0);
//	res_mesh.addMesh(back_mesh);
//
//	// step4: 求前mesh
//	CDelaunayMesh front_mesh = init_front_mesh.transform(mate);
//	res_mesh.addMesh(front_mesh);
//
//	return res_mesh;
//}

//CDelaunayMesh CDelaunayToolFlat::createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id)
//{
//	CDelaunayMesh res_mesh;
//
//	// 求中间mesh
//	CCloud_squareArray mid_cloud;
//	CDelaunayMesh back_mesh;
//	CDelaunayMesh front_mesh;
//
//	InfoPosMachineTool one_order = _input_path.one_block.at(start_id);
//	InfoPosMachineTool last_order = _input_path.one_block.at(end_id);
//	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
//	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量
//	CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
//	CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(end_id - 1), last_order);
//	CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
//	//dirX_lastOrder = dir2; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//
//	std::vector<CGeoPoint3D> baseVec;
//	baseVec.push_back(front_down_left);
//	baseVec.push_back(front_down_right);
//	baseVec.push_back(front_up_right);
//	baseVec.push_back(front_up_left);
//	baseVec.push_back(front_down_left);
//
//	// 刀位点到圆心的矢量
//	CGPos3 p_o = _input_path.GCode_info.p_center;
//	CGeoPoint3D po(p_o.p[0], p_o.p[1], p_o.p[2]);
//
//	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
//	for (int i = start_id; i < end_id + 1; i++)
//	{
//		CRobotMatrix  mat_p;
//		InfoPosMachineTool this_order;
//		InfoPosMachineTool next_order;
//		CGeoVector3D  dir_x_vir;
//
//		if (i != end_id)
//		{
//			this_order = _input_path.one_block.at(i);
//			next_order = _input_path.one_block.at(i + 1);
//			dir_x_vir = getDirection(this_order, next_order);
//		}
//		else
//		{
//			this_order = _input_path.one_block.at(i);
//			dir_x_vir = dir2;
//		}
//		CGeoVector3D  dir_y(po.xCoord() - this_order.info[0], po.yCoord() - this_order.info[1], po.zCoord() - this_order.info[2]);
//		dir_y.Normalize();
//		CGeoVector3D  dir_z = dir_x_vir.Cross(dir_y);
//		dir_z.Normalize();
//		CGeoVector3D  dir_x = dir_y.Cross(dir_z);
//		dir_x.Normalize();
//		mat_p = getMatrix_clp(this_order, dir_x);
//
//		int num_frame = baseVec.size();
//		std::vector<CGeoPoint3D> thisVec;
//		for (int j = 0; j < num_frame; j++)
//		{
//			thisVec.push_back(mat_p * baseVec.at(j));
//		}
//
//		mid_cloud.pushBack(thisVec);
//
//		if (i == start_id)
//		{
//			back_mesh = init_back_mesh.transform(mat_p);
//		}
//
//		if (i == end_id)
//		{
//			front_mesh = init_front_mesh.transform(mat_p);
//			dirX_lastOrder = dir_x; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
//		}
//	}
//
//	// 求中间mesh
//	res_mesh = mid_cloud.output_mesh();
//	// 后mesh
//	res_mesh.addMesh(back_mesh);
//	// 前mesh
//	res_mesh.addMesh(front_mesh);
//
//	//res_mesh.output_stl_file();
//
//	return res_mesh;
//}