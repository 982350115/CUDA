#include "stdafx.h"
#include "CGeoPoint3D.h"
#include "CGeoVector3D.h"
#include "math.h"


CGeoPoint3D::CGeoPoint3D()
{
	x = 0.0;
	y = 0.0;
	z = 0.0;
}

CGeoPoint3D::~CGeoPoint3D()
{

}

void CGeoPoint3D::SetPoint3D(const CGeoPoint3D& rPoint3d)
{
	SetCoord(rPoint3d.x, rPoint3d.y, rPoint3d.z);
}

void CGeoPoint3D::SetPoint3D(const CGeoPoint3D* pPoint3d)
{
	SetCoord(pPoint3d->x, pPoint3d->y, pPoint3d->z);
}

bool CGeoPoint3D::operator ==(const CGeoPoint3D& p) const
{
	return ((fabs(x - p.x) <= 1e-6) &&
		(fabs(y - p.y) <= 1e-6) &&
		(fabs(z - p.z) <= 1e-6));
}

bool CGeoPoint3D::operator !=(const CGeoPoint3D& p)const
{
	return !(*this == p);
}

CGeoPoint3D& CGeoPoint3D::operator+=(const CGeoPoint3D& rhs)
{
	x = x + rhs.x;
	y = y + rhs.y;
	z = z + rhs.z;

	return *this;
}

CGeoPoint3D operator+(const CGeoPoint3D& lhs, const CGeoPoint3D& rhs)
{
	CGeoPoint3D ret(lhs);
	ret += rhs;
	return ret;
}

CGeoPoint3D operator+(const CGeoVector3D& lhs, const CGeoPoint3D& rhs)
{
	double x = lhs.x() + rhs.xCoord();
	double y = lhs.y() + rhs.yCoord();
	double z = lhs.z() + rhs.zCoord();

	return CGeoPoint3D(x, y, z);
}

CGeoPoint3D operator+(const CGeoPoint3D& lhs, const CGeoVector3D& rhs)
{
	double x = lhs.xCoord() + rhs.x();
	double y = lhs.yCoord() + rhs.y();
	double z = lhs.zCoord() + rhs.z();

	return CGeoPoint3D(x, y, z);
}

CGeoPoint3D operator-(const CGeoPoint3D& lhs, const CGeoPoint3D& rhs)
{
	CGeoPoint3D ret;

	ret.x = lhs.x - rhs.x;
	ret.y = lhs.y - rhs.y;
	ret.z = lhs.z - rhs.z;
	return ret;
}

CGeoPoint3D operator-(const CGeoVector3D& lhs, const CGeoPoint3D& rhs)
{
	double x = lhs.x() - rhs.xCoord();
	double y = lhs.y() - rhs.yCoord();
	double z = lhs.z() - rhs.zCoord();

	return CGeoPoint3D(x, y, z);
}

CGeoPoint3D operator-(const CGeoPoint3D& lhs, const CGeoVector3D& rhs)
{
	double x = lhs.xCoord() - rhs.x();
	double y = lhs.yCoord() - rhs.y();
	double z = lhs.zCoord() - rhs.z();

	return CGeoPoint3D(x, y, z);
}

CGeoPoint3D operator*(const double& it, const CGeoPoint3D& rhs)
{
	CGeoPoint3D ret;

	ret.x = it * rhs.x;
	ret.y = it * rhs.y;
	ret.z = it * rhs.z;

	return ret;
}

CGeoPoint3D operator*(const CGeoPoint3D& lhs, const double& it)
{
	CGeoPoint3D ret;

	ret.x = it * lhs.x;
	ret.y = it * lhs.y;
	ret.z = it * lhs.z;

	return ret;
}

CGeoPoint3D operator*(const CGeoPoint3D& lhs, const CGeoPoint3D& rhs)
{
	CGeoPoint3D ret;

	ret.x = lhs.y * rhs.z - lhs.z * rhs.y;
	ret.y = lhs.z * rhs.x - lhs.x * rhs.z;
	ret.z = lhs.x * rhs.y - lhs.y * rhs.x;

	return ret;
}

double CGeoPoint3D::DotMultiply(const CGeoPoint3D& point) const
{
	return (x * point.x + y * point.y + z * point.z);
}

double CGeoPoint3D::Lenght()
{
	return sqrt(x * x + y * y + z * z);
}

double CGeoPoint3D::Normalize()
{
	double dist = Lenght();

	if (dist == 0.0)
		return 0.0;
	else
	{
		x *= 1.0 / dist;
		y *= 1.0 / dist;
		z *= 1.0 / dist;
	}

	return dist;
}

double CGeoPoint3D::DistanceFromPoint(const CGeoPoint3D& point) const
{
	return sqrt((x - point.x) * (x - point.x) +
		(y - point.y) * (y - point.y) +
		(z - point.z) * (z - point.z));
}

void CGeoPoint3D::Translate(double T[3])
{
	x += T[0];
	y += T[1];
	z += T[2];
}

void CGeoPoint3D::Translate(const CGeoVector3D& rVector)
{
	x += rVector.x();
	y += rVector.y();
	z += rVector.z();
}

void CGeoPoint3D::Rotate(double T[3][3])
{
	double _x, _y, _z;

	_x = T[0][0] * x + T[0][1] * y + T[0][2] * z;
	_y = T[1][0] * x + T[1][1] * y + T[1][2] * z;
	_z = T[2][0] * x + T[2][1] * y + T[2][2] * z;

	x = _x;
	y = _y;
	z = _z;
}

void CGeoPoint3D::ResetPoint()
{
	x = 0.0;
	y = 0.0;
	z = 0.0;
}

//lcg::point_3d_ptr CGeoPoint3D::toLcgPoint()
//{
//	lcg::point_3d_ptr res = std::make_shared<lcg::point_3d>(x, y, z);
//	return res;
//}

