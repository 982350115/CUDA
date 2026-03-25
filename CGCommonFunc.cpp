#include "stdafx.h"
#include "CGCommonFunc.h"

CGCommonFunc::CGCommonFunc()
{

}

CGCommonFunc::~CGCommonFunc()
{

}

QStringList CGCommonFunc::splitBy(QString text, QString ch) {
	QStringList res;
	res = text.split(ch);
	return res;
}

//QPoint类整形精度的点，ry()来直接改变当前点的坐标并返回其引用
void CGCommonFunc::reversePointByX_Axis(QPointF& point) {
	point.ry() = -point.y();
}


void CGCommonFunc::expandPointByScale(QPointF& point, double scale) {
	point.rx() = point.x() * scale;
	point.ry() = point.y() * scale;
}

void CGCommonFunc::offsetPoint(QPointF& point, int xoff, int yoff) {
	point.rx() += xoff;
	point.ry() += yoff;
}

void CGCommonFunc::offsetPoint1(QPointF& point, int xoff, int yoff) {
	point.rx() += xoff;
	point.ry() -= yoff;
}

void CGCommonFunc::radianToAngle(double& num) {
	num = num / PI * 180;
}

void CGPos6::trans(CRobotMatrix _M)
{
	CGeoPoint3D pt, vt;
	pt.SetCoord(p[0], p[1], p[2]);
	vt.SetCoord(v[0], v[1], v[2]);

	CRobotMatrix _rM = _M;
	_rM.SetRobotMatrixPos(0, 0, 0);

	CGeoPoint3D pt1, vt1;
	pt1 = _M * pt;
	vt1 = _rM * vt;

	p[0] = pt1.xCoord();
	p[1] = pt1.yCoord();
	p[2] = pt1.zCoord();

	v[0] = vt1.xCoord();
	v[1] = vt1.yCoord();
	v[2] = vt1.zCoord();
}

void CGPos6::getPt(CGeoPoint3D _pt)
{
	p[0] = _pt.xCoord();
	p[1] = _pt.yCoord();
	p[2] = _pt.zCoord();
}

CGPos3 CGPos6::getPt()
{
	CGPos3 res;

	res.p[0] = p[0];
	res.p[1] = p[1];
	res.p[2] = p[2];

	return res;
}

bool CGPos6::ifSamePosition(CGPos6 _otherP)
{
	double sum = 0;

	for (int i = 0; i < 3; i++)
	{
		sum = sum + (p[i] - _otherP.p[i]) * (p[i] - _otherP.p[i]);
	}

	if (sqrt(sum) < 0.01)
	{
		return true;
	}
	else
	{
		return false;
	}
}

double CGPos6::distance(CGPos6 _p6)
{
	double res = 0;

	for (int i = 0; i < 3; i++)
	{
		res += (p[i] - _p6.p[i]) * (p[i] - _p6.p[i]);
	}

	return sqrt(res);
}

double CGPos6::distance(CGPos3 _p3)
{
	double res = 0;

	for (int i = 0; i < 3; i++)
	{
		res += (p[i] - _p3.p[i]) * (p[i] - _p3.p[i]);
	}

	return sqrt(res);
}

void CGPos3::trans(CRobotMatrix _M)
{
	CGeoPoint3D pt;
	pt.SetCoord(p[0], p[1], p[2]);

	CGeoPoint3D pt1;
	pt1 = _M * pt;

	p[0] = pt1.xCoord();
	p[1] = pt1.yCoord();
	p[2] = pt1.zCoord();
}

bool CGPos3::ifSame(CGPos3 _otherP)
{
	double sum = 0;

	for (int i = 0; i < 3; i++)
	{
		sum = sum + (p[i] - _otherP.p[i])* (p[i] - _otherP.p[i]);
	}
	
	if (sqrt(sum) < 0.01)
	{
		return true;
	} 
	else
	{
		return false;
	}
}

double CGPos3::dis(CGPos3 _otherP)
{
	double sum = 0;

	for (int i = 0; i < 3; i++)
	{
		sum = sum + (p[i] - _otherP.p[i]) * (p[i] - _otherP.p[i]);
	}

	return sqrt(sum);
}