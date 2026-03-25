#include "stdafx.h"
#include "CCloud_Semicircle.h"

CCloud_Semicircle::CCloud_Semicircle()
{
	center_.SetCoord(0, 0, 0);
}

// 获得二四象限的半圆，关于X轴对称
void CCloud_Semicircle::initialize(double _radius, double _err, double _length)
{
	margin_.clear();

	center_.SetCoord(0, 0, _length);

	double l1 = _radius - _err;
	double ang = acos(l1 / _radius); // 弧度

	int num = (INT)(PI / ang) + 1;
	ang = 180 / (double)num;

	for (int i = 0; i < num + 1; i++)
	{
		double this_ang = -90.0 + ang * (double)i;
		double x_ = _radius * cos(this_ang / 180 * PI);
		double y_ = _radius * sin(this_ang / 180 * PI);
		CGeoPoint3D oneP(x_, y_, _length);
		margin_.push_back(oneP);
	}
}

void CCloud_Semicircle::initialize2(double _radius, double _divided_degree, double _length)
{
	margin_.clear();

	center_.SetCoord(0, 0, _length);

	int num = (INT)(180 / _divided_degree) + 1;
	double ang = 180 / (double)num;

	for (int i = 0; i < num + 1; i++)
	{
		double this_ang = -90.0 + ang * (double)i;
		double x_ = _radius * cos(this_ang / 180 * PI);
		double y_ = _radius * sin(this_ang / 180 * PI);
		CGeoPoint3D oneP(x_, y_, _length);
		margin_.push_back(oneP);
	}
}

void CCloud_Semicircle::initialize3(double _radius, int _num_pts, double _length)
{
	margin_.clear();

	center_.SetCoord(0, 0, _length);

	double ang = 180 / (double)(_num_pts-1);

	for (int i = 0; i < _num_pts; i++)
	{
		double this_ang = -90.0 + ang * (double)i;
		double x_ = _radius * cos(this_ang / 180 * PI);
		double y_ = _radius * sin(this_ang / 180 * PI);
		CGeoPoint3D oneP(x_, y_, _length);
		margin_.push_back(oneP);
	}
}

//void CCloud_Semicircle::initialize(double _radius, double _length, double _err)
//{
//	margin_.clear();
//
//	double l1 = _radius - _err;
//	double ang = acos(l1/ _radius); // 弧度
//
//	int num = (INT)(PI / ang) + 1;
//	ang = 180 / (double)num;
//
//	for (int i = 0; i < num + 1; i++)
//	{
//		double this_ang = -90.0 + ang * (double)i;
//		double x_ = _radius * cos(this_ang / 180 * PI);
//		double y_ = _radius * sin(this_ang / 180 * PI);
//		CGeoPoint3D oneP_d(x_, y_, 0);
//		CGeoPoint3D oneP_u(x_, y_, _length);
//		margin_down_14.push_back(oneP_d);
//		margin_up_14.push_back(oneP_u);
//	}
//
//	for (int i = 0; i < num + 1; i++)
//	{
//		double this_ang = 270.0 - ang * (double)i;
//		double x_ = _radius * cos(this_ang / 180 * PI);
//		double y_ = _radius * sin(this_ang / 180 * PI);
//		CGeoPoint3D oneP_d(x_, y_, 0);
//		CGeoPoint3D oneP_u(x_, y_, _length);
//		margin_down_23.push_back(oneP_d);
//		margin_up_23.push_back(oneP_u);
//	}
//}

std::vector<CGeoPoint3D> CCloud_Semicircle::getMarginPoints()
{
	return margin_;
}

CCloud_Semicircle CCloud_Semicircle::transform(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input, CGeoVector3D& dir_move)
{
	CCloud_Semicircle res_pts;

	CGeoVector3D v_z(_M_input.info[3], _M_input.info[4], _M_input.info[5]);
	CGeoVector3D v_x = dir_move;
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_M_input.info[0], _M_input.info[1], _M_input.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	CRobotMatrix _add_matrix;
	_add_matrix.SetRobotMatrixPos(0, 0, _dis_clp_to_toolCooerd);
	_M = _M * _add_matrix;

	int num = margin_.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D onePt = _M * margin_.at(i);
		res_pts.pushBack(onePt);
	}

	res_pts.transform_center(_M);

	return res_pts;
}

CCloud_Semicircle CCloud_Semicircle::transform(CRobotMatrix _m)
{
	CCloud_Semicircle res_pts;

	int num = margin_.size();

	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D onePt = _m * margin_.at(i);
		res_pts.pushBack(onePt);
	}

	res_pts.transform_center(_m);

	return res_pts;
}

void CCloud_Semicircle::setCenter(CGeoPoint3D _center)
{
	center_ = _center;
}

void CCloud_Semicircle::setCenter(double _centerX, double _centerY, double _centerZ)
{
	center_.SetCoord(_centerX, _centerY, _centerZ);
}

void CCloud_Semicircle::pushBack(CGeoPoint3D _onePt)
{
	margin_.push_back(_onePt);
}

void CCloud_Semicircle::pushBack(std::vector<CGeoPoint3D>& _onePts)
{
	margin_ = _onePts;
}

void CCloud_Semicircle::transform_center(CRobotMatrix _m)
{
	center_ = _m * center_;
}

CDelaunayMesh CCloud_Semicircle::output_mesh()
{
	CDelaunayMesh res_mesh;

	res_mesh.pushBack_point(center_);

	int num = margin_.size();
	for (int i = 0; i < num; i++)
	{
		res_mesh.pushBack_point(margin_.at(i));
	}

//#pragma omp parallel for
	for (int i = 1; i < num; i++)
	{
		res_mesh.pushBack_index(0, i, i + 1);
	}

	return res_mesh;
}

CGeoPoint3D CCloud_Semicircle::getNegtiveEnd()
{
	return margin_.at(0);
}

CGeoPoint3D CCloud_Semicircle::getPositiveEnd()
{
	int num = margin_.size();
	return margin_.at(num-1);
}