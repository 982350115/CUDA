#include "stdafx.h"
#include "CCloud_Semiball.h"
#include "CCloud_squareArray.h"

CCloud_Semiball::CCloud_Semiball()
{

}

void CCloud_Semiball::initialize(double _radius, double _error, double _angle_start_rotZ, double _angle_end_rotZ, CGeoPoint3D _center)
{
	margin_.clear();
	error_		 = _error;
	radius_		 = _radius;
	center_      = _center;

	double ang = asin(_error / _radius); // 弧度
	int num = (INT)(abs(_angle_end_rotZ - _angle_start_rotZ) / (ang*180/PI)) + 1;
	deta_angle = (_angle_end_rotZ - _angle_start_rotZ) / (double)num;
	
	for (int i = 0; i < num+1; i++)
	{
		double thisAngle = _angle_start_rotZ + deta_angle * (double)i;
		double _x = _radius * cos(thisAngle * PI / 180) + _center.xCoord();
		double _y = _radius * sin(thisAngle * PI / 180) + _center.yCoord();
		CGeoPoint3D oneP(_x, _y, _center.zCoord());
		//CGeoPoint3D oneP(_x, _y, 0.0);

		margin_.push_back(oneP);
	}

	
}

void CCloud_Semiball::setMarginPoints(std::vector<CGeoPoint3D>& _margin)
{
	margin_.clear();

	int num = _margin.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D thisP = _margin.at(i);
		margin_.push_back(thisP);
	}
}

void CCloud_Semiball::addMarginPoints(std::vector<CGeoPoint3D>& _margin)
{
	int num = _margin.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D thisP = _margin.at(i);
		margin_.push_back(thisP);
	}
}

void CCloud_Semiball::addMarginPoints(CGeoPoint3D& _newP)
{
	margin_.push_back(_newP);
}

void CCloud_Semiball::setCenter(CGeoPoint3D& _center)
{
	center_ = _center;
}

// 转换成Mesh
CDelaunayMesh CCloud_Semiball::output_mesh()
{
	CDelaunayMesh res_ball;

	CCloud_squareArray line_arrays;

	int num_line = margin_.size();
	int num_theta = 90.0 / deta_angle + 1;

	for (int i = 0; i < num_line; i++)
	{
		std::vector<CGeoPoint3D> line_r;

		// 针对每一条线（半径方向的线），计算竖直面方向的角度范围
		double dis = center_.DistanceFromPoint(margin_.at(i));

		double ratio = dis / radius_;
		if ( abs(ratio) > 1.0)
		{
			ratio = 1.0;
		}

		double ang_max = asin(ratio);

		//球坐标：theta为z轴负向矢量与点和圆心连线的角度，phi是XY平面内与x轴正向夹角
		double d_theta = ang_max / (double)num_theta;

		CGeoVector3D tempV = margin_.at(i) - center_;
		double phi = atan2(tempV.y(), tempV.x());

		for (int j = 0; j < num_theta + 1; j++)
		{
			double _z = (-1) * radius_ * cos(d_theta* (double)j) + center_.zCoord();
			double dis = radius_* sin(d_theta * (double)j);
			double _x = dis * cos(phi) + center_.xCoord();
			double _y = dis * sin(phi) + center_.yCoord();

			CGeoPoint3D tempP(_x, _y,_z);
			line_r.push_back(tempP);
		}

		line_arrays.pushBack(line_r);
	}

	res_ball = line_arrays.output_mesh();

	return res_ball;
}