#include "stdafx.h"
#include "CDelaunayToolConeArc.h"
#include "CCloud_Semiball.h"
#include "CNCInterpolate.h"

CDelaunayToolConeArc::CDelaunayToolConeArc()
{

}

CDelaunayToolConeArc::~CDelaunayToolConeArc()
{

}

void CDelaunayToolConeArc::inputToolInfo(InfoTool& _toolSet, double _error)
{
	//ConeArc是带圆弧半径的锥形刀，构造方法与其它不同
	// 赋值相关的参数
	tool_radius = _toolSet.tool_radius;
	tool_length = _toolSet.tool_length;
	tool_angle = _toolSet.tool_angle;
	tool_angle_radius = _toolSet.tool_nose_radius;
	m_error = _error;

	// 计算多少角度扫掠一次
	double step_angle = acos((tool_radius-m_error) / tool_radius) * 180 / PI *2;

	half_sectional_frame.clear();
	// 刀尖旋转个圆弧，在半截面里旋转角度为
	int num = 10;
	double nose_ang = (180 - tool_angle) / 2;
	double d_ang = nose_ang / num;
	for (int i = 0; i < num; i++)
	{
		double this_ang = d_ang * i;
		double _x = tool_angle_radius * sin(this_ang * PI / 180);
		double _z = tool_angle_radius * (1 - cos(this_ang * PI / 180));
		CGeoPoint3D P(_x, 0, _z);
		half_sectional_frame.push_back(P);
	}

	double hightCone = tool_radius / tan(tool_angle / 2 * PI / 180) - (tool_angle_radius/sin(tool_angle / 2 * PI / 180) - tool_angle_radius);
	CGeoPoint3D P1(tool_radius, 0, hightCone);
	half_sectional_frame.push_back(P1);
	CGeoPoint3D P2(tool_radius, 0, tool_length);
	half_sectional_frame.push_back(P2);
	CGeoPoint3D P3(0, 0, tool_length);
	half_sectional_frame.push_back(P3);

	// 旋转截面
	CCloud_squareArray semi_cylinder;
	int num_circle = (INT)(180.0 / step_angle)+1;
	step_angle = 180.0 / (double)num_circle;
	for (int i = 0; i < num_circle; i++)
	{
		double thisAngle = -90 + step_angle * i;
		CRobotMatrix thisM;
		thisM.SetRobotMatrix(0, 0, 0, 0, 0, thisAngle);

		std::vector<CGeoPoint3D> this_frame;
		for (int j = 0; j < half_sectional_frame.size(); j++)
		{
			CGeoPoint3D newP = thisM * half_sectional_frame.at(j);
			this_frame.push_back(newP);
		}
		semi_cylinder.pushBack(this_frame);
	}

	init_front_mesh = semi_cylinder.output_mesh();

	// 构造back方向的圆柱面，是front圆柱面绕Z轴旋转180度
	CRobotMatrix m_rot;
	m_rot.SetRobotMatrix(0, 0, 0, 0, 0, 180);
	init_back_mesh = init_front_mesh.transform(m_rot);

	// 两瓣合在一起是整个刀具
	init_mesh.addMesh(init_front_mesh);
	init_mesh.addMesh(init_back_mesh);
}

//std::vector<CDelaunayMesh> CDelaunayToolConeArc::outputToolMeshes(InfoPosMachineToolBlock& _input_path)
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

//std::vector<CDelaunayMesh> CDelaunayToolConeArc::createArcsWithSmallRadius(InfoGArc _info, double _error)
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

//CDelaunayMesh CDelaunayToolConeArc::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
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
//		int num_frame = half_sectional_frame.size();
//		std::vector<CGeoPoint3D> thisVec;
//		for (int j = 0; j < num_frame; j++)
//		{
//			thisVec.push_back(mat_p * half_sectional_frame.at(j));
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

CDelaunayMesh CDelaunayToolConeArc::createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id)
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

	// 刀尖
	CGeoPoint3D pA(0, 0, 0);
	std::vector<CGeoPoint3D> baseVec;
	baseVec.push_back(front_up_right);
	baseVec.push_back(front_up_left);
	baseVec.push_back(front_down_left);
	baseVec.push_back(pA);
	baseVec.push_back(front_down_right);
	baseVec.push_back(front_up_right);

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

CDelaunayMesh CDelaunayToolConeArc::createLine(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res;

	int path_num = _input_path.number();

	// 求中间mesh
	CCloud_squareArray mid_cloud;

	InfoPosMachineTool one_order = _input_path.one_block.at(0);
	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量

	// 刀尖
	CGeoPoint3D po(0, 0, 0);

	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	double ang_t_m = dirT.Angle(dir1);
	if (!(abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2))
	{
		CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
		CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
		dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

		std::vector<CGeoPoint3D> firstVec;
		firstVec.push_back(mat1 * front_down_left);
		firstVec.push_back(mat1 * po);
		firstVec.push_back(mat1 * front_down_right);
		firstVec.push_back(mat1 * front_up_right);
		firstVec.push_back(mat1 * front_up_left);
		firstVec.push_back(mat1 * front_down_left);
		mid_cloud.pushBack(firstVec);

		std::vector<CGeoPoint3D> secondVec;
		secondVec.push_back(mat2 * front_down_left);
		secondVec.push_back(mat2 * po);
		secondVec.push_back(mat2 * front_down_right);
		secondVec.push_back(mat2 * front_up_right);
		secondVec.push_back(mat2 * front_up_left);
		secondVec.push_back(mat2 * front_down_left);
		mid_cloud.pushBack(secondVec);

		res = mid_cloud.output_mesh();

		// 求后mesh
		CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
		res.addMesh(back_mesh);

		// 求前mesh
		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
		res.addMesh(front_mesh);
	}
	else
	{
		//CGeoVector3D  dir2(1.0, 0.0, 0.0);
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