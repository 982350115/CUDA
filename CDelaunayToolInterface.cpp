#include "stdafx.h"
#include "CDelaunayToolInterface.h"

CDelaunayToolInterface::CDelaunayToolInterface()
{
	dirX_lastOrder.SetVector3D(1.0, 0.0, 0.0);
}

CDelaunayToolInterface::~CDelaunayToolInterface()
{

}

std::vector<CDelaunayMesh> CDelaunayToolInterface::outputToolMeshes(InfoPosMachineToolBlock& _input_path)
{
	std::vector<CDelaunayMesh> res_meshes;

	int path_num = _input_path.number();
	if (path_num > 1)
	{
		if (_input_path.Gcode_type == 1)
		{
			CDelaunayMesh res_mesh;
			if (_input_path.number() == 2)
			{
				res_mesh = createLine(_input_path);
				//res_mesh.output_stl_file();
				res_meshes.push_back(res_mesh);
			}
			else
			{
				res_mesh = createLines(_input_path);
				//res_mesh.output_stl_file();
				res_meshes.push_back(res_mesh);
			}
		}
		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius > tool_radius)
		{
			std::vector<CDelaunayMesh> meshes = createArcWithLargeRadius(_input_path);

			int out_num = meshes.size();
			for (int i = 0; i < out_num; i++)
			{
				res_meshes.push_back(meshes.at(i));
				//meshes.at(i).output_stl_file();
			}
		}
		else if (_input_path.Gcode_type == 2 && _input_path.GCode_info.radius <= tool_radius)
		{
			std::vector<CDelaunayMesh> meshes = createArcsWithSmallRadius(_input_path, 0.1);

			int out_num = meshes.size();
			for (int i = 0; i < out_num; i++)
			{
				res_meshes.push_back(meshes.at(i));
			}
		}
	}

	return res_meshes;
}

CDelaunayMesh CDelaunayToolInterface::createLine(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res_mesh;

	// 求中间mesh
	int path_num = _input_path.number();
	CCloud_squareArray mid_cloud;

	InfoPosMachineTool one_order = _input_path.one_block.at(0);
	InfoPosMachineTool last_order = _input_path.one_block.at(path_num - 1);
	CGeoVector3D  dirT(one_order.info[3], one_order.info[4], one_order.info[5]); // 刀具矢量
	CGeoVector3D  dir1 = getDirection(one_order, _input_path.one_block.at(1));   // 加工方向矢量

	std::vector<CGeoPoint3D> midVec;
	int num = (INT)(PI / asin(m_error / tool_radius)) + 1;
	double d_ang = PI / (double)num;
	for (int i = 1; i < num; i++)
	{
		double _y = tool_radius * sin(PI / 2 + d_ang * (double)i);
		double _z = tool_radius * cos(PI / 2 + d_ang * (double)i) + tool_radius;
		CGeoPoint3D thisP(0, _y, _z);
		midVec.push_back(thisP);
	}

	// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
	double ang_t_m = dirT.Angle(dir1);
	if (!(abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2))
	{
		CRobotMatrix  mat1 = getMatrix_clp(one_order, dir1);
		CGeoVector3D  dir2 = getDirection(_input_path.one_block.at(path_num - 2), last_order);
		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
		dirX_lastOrder = dir1; // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来

		std::vector<CGeoPoint3D> firstVec;
		firstVec.push_back(mat1 * front_up_left);
		firstVec.push_back(mat1 * front_up_right);
		firstVec.push_back(mat1 * front_down_right);
		for (int i = 0; i < midVec.size(); i++)
		{
			firstVec.push_back(mat1 * midVec.at(i));
		}
		firstVec.push_back(mat1 * front_down_left);
		firstVec.push_back(mat1 * front_up_left);
		mid_cloud.pushBack(firstVec);

		std::vector<CGeoPoint3D> secondVec;
		secondVec.push_back(mat2 * front_up_left);
		secondVec.push_back(mat2 * front_up_right);
		secondVec.push_back(mat2 * front_down_right);
		for (int i = 0; i < midVec.size(); i++)
		{
			secondVec.push_back(mat2 * midVec.at(i));
		}
		secondVec.push_back(mat2 * front_down_left);
		secondVec.push_back(mat2 * front_up_left);
		mid_cloud.pushBack(secondVec);

		res_mesh = mid_cloud.output_mesh();

		// 求后mesh
		CDelaunayMesh back_mesh = init_back_mesh.transform(mat1);
		res_mesh.addMesh(back_mesh);

		// 求前mesh
		CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
		res_mesh.addMesh(front_mesh);
	}
	else
	{
		//CGeoVector3D  dir2(1.0, 0.0, 0.0);
		CGeoVector3D  dir2 = dirX_lastOrder;
		CRobotMatrix  mat2 = getMatrix_clp(last_order, dir2);
		// 与前面if内容有区别，同时做关于mat2的变换
		//// 求后mesh
		//CDelaunayMesh back_mesh = init_back_mesh.transform(mat2);
		//res_mesh.addMesh(back_mesh);

		//// 求前mesh
		//CDelaunayMesh front_mesh = init_front_mesh.transform(mat2);
		//res_mesh.addMesh(front_mesh);
		CDelaunayMesh z_dir_mesh = init_mesh.transform(mat2);
		res_mesh.addMesh(z_dir_mesh);
	}

	return res_mesh;
}

CDelaunayMesh CDelaunayToolInterface::createLines(InfoPosMachineToolBlock& _input_path)
{
	CDelaunayMesh res_mesh;

	CDelaunayMesh front_semiBall;
	CDelaunayMesh back_semiBall;
	// 求中间mesh
	int path_num = _input_path.number();
	CCloud_squareArray mid_cloud;
	CRobotMatrix  mat0;
	CRobotMatrix  mate;

	//std::vector<CGeoPoint3D> midVec;
	//int num = (INT)(PI / asin(m_error / tool_radius)) + 1;
	//double d_ang = PI / (double)num;
	//for (int i = 1; i < num; i++)
	//{
	//	double _y = tool_radius * sin(PI / 2 + d_ang * (double)i);
	//	double _z = tool_radius * cos(PI / 2 + d_ang * (double)i) + tool_radius;
	//	CGeoPoint3D thisP(0, _y, _z);
	//	midVec.push_back(thisP);
	//}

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
		firstVec.push_back(mat * front_up_left);
		firstVec.push_back(mat * front_up_right);
		firstVec.push_back(mat * front_down_right);
		CRobotMatrix  mat_blade = getMatrix_clp_fixedX(this_order, dir, tool_radius-tool_angle_radius);
		for (int i = 0; i < bladeMargin_semiCircle_yzPlane_x0.size(); i++)
		{
			firstVec.push_back(mat_blade * bladeMargin_semiCircle_yzPlane_x0.at(i));
		}
		firstVec.push_back(mat * front_down_left);
		firstVec.push_back(mat * front_up_left);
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


CGeoVector3D CDelaunayToolInterface::getDirection(InfoPosMachineTool& _firPt, InfoPosMachineTool& _secPt)
{
	CGeoPoint3D p_first(_firPt.info[0], _firPt.info[1], _firPt.info[2]);
	CGeoPoint3D p_second(_secPt.info[0], _secPt.info[1], _secPt.info[2]);
	CGeoVector3D res_x = p_second - p_first;
	res_x.Normalize();

	return res_x;
}

CRobotMatrix CDelaunayToolInterface::getMatrix_clp(InfoPosMachineTool& _thisPt, CGeoVector3D& _thisVt)
{
	CGeoVector3D v_z(_thisPt.info[3], _thisPt.info[4], _thisPt.info[5]);
	CGeoVector3D v_x = _thisVt;
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_y.Normalize();
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_thisPt.info[0], _thisPt.info[1], _thisPt.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	return _M;
}

CRobotMatrix CDelaunayToolInterface::getMatrix_clp(InfoGArc _info)
{
	CRobotMatrix res;

	res.SetRobotMatrixPos(_info.p_center.p[0], _info.p_center.p[1], _info.p_center.p[2]);
	CGeoVector3D v_x(1, 0, 0);
	CGeoVector3D v_z(_info.p_end.v[0], _info.p_end.v[1], _info.p_end.v[2]);
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	v_x.Normalize();

	res.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	res.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	res.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	return res;
}

CRobotMatrix CDelaunayToolInterface::getMatrix_clp_fixedX(InfoPosMachineTool& _thisPt, CGeoVector3D& _thisVt, double _radius)
{
	CGeoVector3D v_z(_thisPt.info[3], _thisPt.info[4], _thisPt.info[5]);
	CGeoVector3D v_x = _thisVt;
	v_x.Normalize();
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_y.Normalize();
	v_z = v_x.Cross(v_y);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_thisPt.info[0] + _radius * _thisPt.info[3], _thisPt.info[1] + _radius * _thisPt.info[4], _thisPt.info[2] + _radius * _thisPt.info[5]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	return _M;
}

std::vector<CDelaunayMesh> CDelaunayToolInterface::createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path)
{
	std::vector<CDelaunayMesh> res_all;

	int path_num = _input_path.number();
	int mid_num = INT(path_num / 2);

	CDelaunayMesh first_mesh  = createSubArcWithLargeRadius(_input_path, 0, mid_num);
	CDelaunayMesh second_mesh = createSubArcWithLargeRadius(_input_path, mid_num, path_num - 1);
	res_all.push_back(first_mesh);
	res_all.push_back(second_mesh);

	return res_all;
}

std::vector<CDelaunayMesh> CDelaunayToolInterface::createArcsWithSmallRadius(InfoPosMachineToolBlock& _input_path, double _error)
{
	std::vector<CDelaunayMesh> res_meshes;

	int num = _input_path.one_block.size();
	for (int i = 0; i < num; i++)
	{
		// 五轴此处修改补充
		InfoPosMachineTool one_order = _input_path.one_block.at(i);
		CGeoVector3D thisV(one_order.info[0], one_order.info[1], one_order.info[2]);
		CRobotMatrix thisM;
		thisM.SetRobotMatrixPos(thisV.x(), thisV.y(), thisV.z());
		CDelaunayMesh thismesh = init_mesh;
		CDelaunayMesh thatmesh = thismesh.transform(thisM);
		res_meshes.push_back(thatmesh);
		//thatmesh.output_stl_file();
		dirX_lastOrder = thisM.GetRobotMatrixVecX(); // 如果这一次加工指令的加工方向，也就是X方向是不是Z轴下刀，则存下来
	}

	return res_meshes;
}