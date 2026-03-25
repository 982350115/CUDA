#pragma once
#include "CGeoPoint3D.h"
#include "CDelaunayMesh.h"

class CCloud_Semiball
{
public:
	CCloud_Semiball();
	~CCloud_Semiball() {};

	void initialize(double _radius, double _error, double _angle_start_rotZ, double _angle_end_rotZ, CGeoPoint3D _center); // _angle_start和_angle_end分别是XY平面内半球边缘的起始和终止角度
	void setMarginPoints(std::vector<CGeoPoint3D>& _margin);
	void addMarginPoints(std::vector<CGeoPoint3D>& _margin);
	void addMarginPoints(CGeoPoint3D& _newP);
	void setCenter(CGeoPoint3D& _center);

	// 转换成Mesh
	CDelaunayMesh				 output_mesh();

private:
	std::vector<CGeoPoint3D>	 margin_;
	CGeoPoint3D					 center_;
	double                       error_;
	double                       radius_;
	double                       deta_angle; // 增量角度
};

