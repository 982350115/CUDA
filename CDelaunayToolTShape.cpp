#include "stdafx.h"
#include "CDelaunayToolTShape.h"

CDelaunayToolTShape::CDelaunayToolTShape()
{

}

CDelaunayToolTShape::~CDelaunayToolTShape()
{

}

void CDelaunayToolTShape::inputToolInfo(InfoTool& _toolSet, double _error)
{
	// 赋值相关的参数
	tool_radius = _toolSet.tool_radius;
	tool_length = _toolSet.tool_length;
	m_error = _error;

	// 初始化刀具底上的半圆弧线
	double l1 = tool_radius - _error;
	double ang = acos(l1 / tool_radius); // 弧度
	int num = (INT)(PI / ang) + 1;
	ang = 180 / (double)num;
	base_circle.initialize2(_toolSet.tool_radius, ang); // 底边半弧

	// 刃高处半径等于刃径的半圆弧线
	CCloud_Semicircle blade_length_circle_;
	blade_length_circle_.initialize2(_toolSet.tool_radius, ang, _toolSet.tool_length_blade); // 刃高的半弧

	// 刃高处半径等于颈径的半圆弧线
	CCloud_Semicircle blade_length_circle_neck;
	blade_length_circle_neck.initialize2(_toolSet.tool_radius_neck, ang, _toolSet.tool_length_blade); // 刃高处刀颈半径的半弧

	// 刀颈高处半径等于颈径的半圆弧线
	CCloud_Semicircle neck_length_circle_neck;
	neck_length_circle_neck.initialize2(_toolSet.tool_radius_neck, ang, _toolSet.tool_length_blade + _toolSet.tool_length_neck); // 刃高处刀颈半径的半弧
	
	// 刀柄低处半径等于柄径的半圆弧线
	CCloud_Semicircle neck_length_circle_handle;
	neck_length_circle_handle.initialize2(_toolSet.tool_radius_handle, ang, _toolSet.tool_length_blade + _toolSet.tool_length_neck);

	// 刀柄高处半径等于柄径的半圆弧线
	CCloud_Semicircle circle_handle;
	circle_handle.initialize2(_toolSet.tool_radius_handle, ang, _toolSet.tool_length);

	// 构造前半部分刀具的底,在z=0的xy平面内
	init_front_mesh = base_circle.output_mesh();

	// 构造刀刃圆柱
	CCloud_squareArray semi_cylinder_blade;
	std::vector<CGeoPoint3D> line_down = base_circle.getMarginPoints();
	std::vector<CGeoPoint3D> line_up = blade_length_circle_.getMarginPoints();
	semi_cylinder_blade.pushBack(line_down);
	semi_cylinder_blade.pushBack(line_up);
	CDelaunayMesh front_mesh_middle1 = semi_cylinder_blade.output_mesh();
	init_front_mesh.addMesh(front_mesh_middle1);

	// 构造刀刃肩部半环面
	CCloud_squareArray semi_cylinder_blade_up;//刀刃和刀颈的连接面，是个半环
	std::vector<CGeoPoint3D> line_neck_down = neck_length_circle_neck.getMarginPoints();
	semi_cylinder_blade_up.pushBack(line_down);
	semi_cylinder_blade_up.pushBack(line_neck_down);
	CDelaunayMesh front_mesh_middle2 = semi_cylinder_blade_up.output_mesh();
	init_front_mesh.addMesh(front_mesh_middle2);

	// 构造刀颈柱面
	CCloud_squareArray semi_cylinder_neck;//刀刃和刀颈的连接面，是个半环
	std::vector<CGeoPoint3D> line_neck_up_inner = neck_length_circle_neck.getMarginPoints();
	semi_cylinder_neck.pushBack(line_neck_down);
	semi_cylinder_neck.pushBack(line_neck_up_inner);
	CDelaunayMesh front_mesh_middle3 = semi_cylinder_neck.output_mesh();
	init_front_mesh.addMesh(front_mesh_middle3);

	// 构造刀颈半环面
	CCloud_squareArray semi_cylinder_handle_down;//刀刃和刀颈的连接面，是个半环
	std::vector<CGeoPoint3D> line_handle_down = neck_length_circle_handle.getMarginPoints();
	semi_cylinder_handle_down.pushBack(line_neck_up_inner);
	semi_cylinder_handle_down.pushBack(line_handle_down);
	CDelaunayMesh front_mesh_middle4 = semi_cylinder_handle_down.output_mesh();
	init_front_mesh.addMesh(front_mesh_middle4);

	// 构造刀柄柱面
	CCloud_squareArray semi_cylinder_handle;//刀刃和刀颈的连接面，是个半环
	std::vector<CGeoPoint3D> line_handle_up = circle_handle.getMarginPoints();
	semi_cylinder_handle.pushBack(line_handle_down);
	semi_cylinder_handle.pushBack(line_handle_up);
	CDelaunayMesh front_mesh_middle5 = semi_cylinder_handle.output_mesh();
	init_front_mesh.addMesh(front_mesh_middle5);

	// 构造刀柄盖面
	CDelaunayMesh handle_end = circle_handle.output_mesh();
	init_front_mesh.addMesh(handle_end);

	// 构造back方向的圆柱面，是front圆柱面绕Z轴旋转180度
	CRobotMatrix m_rot;
	m_rot.SetRobotMatrix(0, 0, 0, 0, 0, 180);
	init_back_mesh = init_front_mesh.transform(m_rot);

	//得到刀具截面框上角点
	CGeoPoint3D P0(0.0, 0.0, 0.0);
	sectional_frame.push_back(P0);

	CGeoPoint3D P1(0.0, _toolSet.tool_radius, 0.0);
	sectional_frame.push_back(P1);

	CGeoPoint3D P2(0.0, _toolSet.tool_radius, _toolSet.tool_length_blade);
	sectional_frame.push_back(P2);

	CGeoPoint3D P3(0.0, _toolSet.tool_radius_neck, _toolSet.tool_length_blade);
	sectional_frame.push_back(P3);

	CGeoPoint3D P4(0.0, _toolSet.tool_radius_neck, _toolSet.tool_length_blade + _toolSet.tool_length_handle);
	sectional_frame.push_back(P4);

	CGeoPoint3D P5(0.0, _toolSet.tool_radius_handle, _toolSet.tool_length_blade + _toolSet.tool_length_handle);
	sectional_frame.push_back(P5);

	CGeoPoint3D P6(0.0, _toolSet.tool_radius_handle, _toolSet.tool_length);
	sectional_frame.push_back(P6);

	CGeoPoint3D P6_(0.0, -1* _toolSet.tool_radius_handle, _toolSet.tool_length);
	sectional_frame.push_back(P6_);

	CGeoPoint3D P5_(0.0, -1* _toolSet.tool_radius_handle, _toolSet.tool_length_blade + _toolSet.tool_length_handle);
	sectional_frame.push_back(P5_);

	CGeoPoint3D P4_(0.0, -1 * _toolSet.tool_radius_neck, _toolSet.tool_length_blade + _toolSet.tool_length_handle);
	sectional_frame.push_back(P4_);

	CGeoPoint3D P3_(0.0, -1 * _toolSet.tool_radius_neck, _toolSet.tool_length_blade);
	sectional_frame.push_back(P3_);

	CGeoPoint3D P2_(0.0, -1 * _toolSet.tool_radius, _toolSet.tool_length_blade);
	sectional_frame.push_back(P2_);

	CGeoPoint3D P1_(0.0, -1 * _toolSet.tool_radius, 0.0);
	sectional_frame.push_back(P1_); 
	
	CGeoPoint3D P0_(0.0, 0.0, 0.0);
	sectional_frame.push_back(P0_);

	// 两瓣合在一起是整个刀具
	init_mesh.addMesh(init_front_mesh);
	init_mesh.addMesh(init_back_mesh);
}

CDelaunayMesh CDelaunayToolTShape::createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id)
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

CDelaunayMesh CDelaunayToolTShape::createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	CDelaunayMesh resMesh;

	return resMesh;
}

CDelaunayMesh CDelaunayToolTShape::createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov)
{
	CDelaunayMesh resMesh;

	return resMesh;
}

CDelaunayMesh CDelaunayToolTShape::createLine(InfoPosMachineToolBlock& _input_path)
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
		CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
		CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
		dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

		std::vector<CGeoPoint3D> firstVec;
		std::vector<CGeoPoint3D> secondVec;
		int num = sectional_frame.size();
		for (int i = 0; i < num; i++)
		{
			firstVec.push_back(mat1 * sectional_frame.at(i));
			secondVec.push_back(mat2 * sectional_frame.at(i));
		}
		mid_cloud.pushBack(firstVec);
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

	//res.output_stl_file();

	return res;
}

//std::vector<CDelaunayMesh> CDelaunayToolTShape::outputToolMeshes(InfoPosMachineToolBlock& _input_path)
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
//			//one_mesh.output_stl_file();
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
//			std::vector<CDelaunayMesh> meshes = createArcsWithSmallRadius(_input_path, 0.1);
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
