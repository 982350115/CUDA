#include "stdafx.h"
#include "CGeoCircle.h"
#include "CRobotMatrix.h"

CGeoCircle::CGeoCircle()
{
	m_normalPlane.SetVector3D(0, 0, 1);
	m_vectorStart.SetVector3D(1, 0, 0);
	m_radius = 1.0;
}

void CGeoCircle::setParas(CGeoPoint3D  _center, CGeoVector3D _vecNormal, CGeoVector3D _vecStart, double _radius)
{
	m_center      = _center;
	m_normalPlane = _vecNormal;
	m_vectorStart = _vecStart;
	m_radius      = _radius;
}

void CGeoCircle::setCenter(CGeoPoint3D  _center)
{
	m_center = _center;
}

void CGeoCircle::setCenter(double p_x, double p_y, double p_z)
{
	m_center.SetCoord(p_x, p_y, p_z);
}

void CGeoCircle::setNormal(CGeoVector3D _vector)
{
	m_normalPlane = _vector;
}

void CGeoCircle::setNormal(double v_x, double v_y, double v_z)
{
	m_normalPlane.SetVector3D(v_x, v_y, v_z);
}

void CGeoCircle::setVectorZeroDegree(CGeoVector3D _vector)
{
	m_vectorStart = _vector;
}

void CGeoCircle::setVectorZeroDegree(double v_x, double v_y, double v_z)
{
	m_vectorStart.SetVector3D(v_x, v_y, v_z);
}

void CGeoCircle::setRadius(double _radius)
{
	m_radius = _radius;
}

std::vector<CGeoPoint3D> CGeoCircle::output_circlePts(int _numPts, double angle_start, double angle_end)
{
	std::vector<CGeoPoint3D> res_pts;

	// step1: 计算圆所在的坐标系
	CRobotMatrix mCir;
	m_normalPlane.Normalize();									// Z方向：平面的法向矢量
	m_vectorStart.Normalize();									// X方向：平面上圆弧0°对应的方向
	CGeoVector3D ydir = m_normalPlane.Cross(m_vectorStart);     // Y方向
	mCir.SetRobotMatrixPos(m_center.xCoord(), m_center.yCoord(), m_center.zCoord());
	mCir.SetRobotMatrixVecX(m_vectorStart.x(), m_vectorStart.y(), m_vectorStart.z());
	mCir.SetRobotMatrixVecY(ydir.x(), ydir.y(), ydir.z());
	mCir.SetRobotMatrixVecZ(m_normalPlane.x(), m_normalPlane.y(), m_normalPlane.z());

	// step2: 在圆心为(0,0,0),XY平面内画一个半径为m_radius的圆
	double d_ang = (angle_end - angle_start) / (double)(_numPts - 1);
	for (int i = 0; i < _numPts; i++)
	{
		double thisAng = (angle_start + d_ang* (double)i)* PI/180;
		CGeoPoint3D thisPt(m_radius * cos(thisAng), m_radius * sin(thisAng), 0);
		thisPt = mCir * thisPt;
		res_pts.push_back(thisPt);
	}

	return res_pts;
}

void CGeoCircle::output_circlePts(std::vector<CGeoPoint3D>& outputPts_, int _numPts, double angle_start, double angle_end)
{
	// step1: 计算圆所在的坐标系
	CRobotMatrix mCir;
	m_normalPlane.Normalize();									// Z方向：平面的法向矢量
	m_vectorStart.Normalize();									// X方向：平面上圆弧0°对应的方向
	CGeoVector3D ydir = m_normalPlane.Cross(m_vectorStart);     // Y方向
	mCir.SetRobotMatrixPos(m_center.xCoord(), m_center.yCoord(), m_center.zCoord());
	mCir.SetRobotMatrixVecX(m_vectorStart.x(), m_vectorStart.y(), m_vectorStart.z());
	mCir.SetRobotMatrixVecY(ydir.x(), ydir.y(), ydir.z());
	mCir.SetRobotMatrixVecZ(m_normalPlane.x(), m_normalPlane.y(), m_normalPlane.z());

	// step2: 在圆心为(0,0,0),XY平面内画一个半径为m_radius的圆
	double d_ang = (angle_end - angle_start) / (double)(_numPts - 1);
	for (int i = 0; i < _numPts; i++)
	{
		double thisAng = (angle_start + d_ang * (double)i) * PI / 180;
		CGeoPoint3D thisPt(m_radius * cos(thisAng), m_radius * sin(thisAng), 0);
		thisPt = mCir * thisPt;
		outputPts_.push_back(thisPt);
	}

}