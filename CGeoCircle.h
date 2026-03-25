#pragma once
#include "CGeoPoint3D.h"
#include "CGeoVector3D.h"


class CGeoCircle
{
public:
	CGeoCircle();
	~CGeoCircle(){}

	// 输入设置
	void setParas(CGeoPoint3D  _center, CGeoVector3D _vecNormal, CGeoVector3D _vecStart, double _radius);
	void setCenter(CGeoPoint3D  _center);
	void setCenter(double p_x, double p_y, double p_z);
	void setNormal(CGeoVector3D _vector);
	void setNormal(double v_x, double v_y, double v_z);
	void setVectorZeroDegree(CGeoVector3D _vector);
	void setVectorZeroDegree(double v_x, double v_y, double v_z);
	void setRadius(double _radius);

	// 输出, 逆着矢量m_normalPlane方向看逆时针
	std::vector<CGeoPoint3D> output_circlePts(int _numPts, double angle_start = 0, double angle_end = 0);
	void                     output_circlePts(std::vector<CGeoPoint3D>& outputPts_, int _numPts, double angle_start = 0, double angle_end = 0);
	
private:
	CGeoPoint3D		m_center;
	CGeoVector3D    m_normalPlane;    // 平面的法向矢量
	CGeoVector3D    m_vectorStart;    // 平面上圆弧0°对应的方向
	double			m_radius;
};

