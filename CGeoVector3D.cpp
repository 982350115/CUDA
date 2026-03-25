#include "stdafx.h"
#include "CGeoVector3D.h"
#include "CGeoPoint3D.h"
#include <math.h>

CGeoVector3D::~CGeoVector3D()
{

}


CGeoVector3D::CGeoVector3D(const CGeoPoint3D& rP1, const CGeoPoint3D& rP2)
{
	vec[0] = rP2.xCoord() - rP1.xCoord();
	vec[1] = rP2.yCoord() - rP1.yCoord();
	vec[2] = rP2.zCoord() - rP1.zCoord();
}

CGeoVector3D::CGeoVector3D(const CGeoPoint3D& rPoint)
{
	vec[0] = rPoint.xCoord();
	vec[1] = rPoint.yCoord();
	vec[2] = rPoint.zCoord();
}

CGeoVector3D& CGeoVector3D::operator +=(const CGeoVector3D& rVector)
{
	vec[0] += rVector[0];
	vec[1] += rVector[1];
	vec[2] += rVector[2];

	return *this;
}

CGeoVector3D& CGeoVector3D::operator +=(const CGeoVector3D* pVector)
{
	vec[0] += pVector->x();
	vec[1] += pVector->y();
	vec[2] += pVector->z();

	return *this;
}

CGeoVector3D& CGeoVector3D::operator -=(const CGeoVector3D& rVector)
{
	vec[0] -= rVector[0];
	vec[1] -= rVector[1];
	vec[2] -= rVector[2];

	return *this;
}

CGeoVector3D& CGeoVector3D::operator -=(const CGeoVector3D* pVector)
{
	vec[0] -= pVector->x();
	vec[1] -= pVector->y();
	vec[2] -= pVector->z();

	return *this;
}

CGeoVector3D& CGeoVector3D::operator *=(const double d)
{
	vec[0] *= d;
	vec[1] *= d;
	vec[2] *= d;
	return *this;
}

CGeoVector3D CGeoVector3D::operator -() const
{
	return CGeoVector3D(-vec[0], -vec[1], -vec[2]);
}

CGeoVector3D operator+(const CGeoVector3D& lhs, const CGeoVector3D& rhs)
{
	return CGeoVector3D(lhs[0] + rhs[0], lhs[1] + rhs[1], lhs[2] + rhs[2]);
}

CGeoVector3D operator-(const CGeoVector3D& lhs, const CGeoVector3D& rhs)
{
	return CGeoVector3D(lhs[0] - rhs[0], lhs[1] - rhs[1], lhs[2] - rhs[2]);
}

CGeoVector3D operator*(double s, const CGeoVector3D& rhs)
{
	return CGeoVector3D(s * rhs[0], s * rhs[1], s * rhs[2]);
}

CGeoVector3D operator^(const CGeoVector3D& lhs, const CGeoVector3D& rhs)
{
	return CGeoVector3D(lhs[1] * rhs[2] - lhs[2] * rhs[1],
		lhs[2] * rhs[0] - lhs[0] * rhs[2],
		lhs[0] * rhs[1] - lhs[1] * rhs[0]);
}

int operator==(const CGeoVector3D& lhs, const CGeoVector3D& rhs)
{
	return (lhs[0] == rhs[0] && lhs[1] == rhs[1] && lhs[2] == rhs[2]);
}

double CGeoVector3D::Dot(const CGeoVector3D& rVector) const
{
	return vec[0] * rVector[0] + vec[1] * rVector[1] + vec[2] * rVector[2];
}

double CGeoVector3D::Dot(const CGeoVector3D* pVector) const
{
	return vec[0] * pVector->x() + vec[1] * pVector->y() + vec[2] * pVector->z();
}

CGeoVector3D CGeoVector3D::Cross(const CGeoVector3D& rVector) const
{
	return CGeoVector3D(vec[1] * rVector[2] - vec[2] * rVector[1],
		vec[2] * rVector[0] - vec[0] * rVector[2],
		vec[0] * rVector[1] - vec[1] * rVector[0]);
}

CGeoVector3D CGeoVector3D::Cross(const CGeoVector3D* pVector) const
{
	return CGeoVector3D(vec[1] * pVector->z() - vec[2] * pVector->y(),
		vec[2] * pVector->x() - vec[0] * pVector->z(),
		vec[0] * pVector->y() - vec[1] * pVector->x());
}

double CGeoVector3D::Length() const
{
	return sqrt(vec[0] * vec[0] +
		vec[1] * vec[1] +
		vec[2] * vec[2]);
}

double CGeoVector3D::XYProjectLength() const
{
	return sqrt(vec[0] * vec[0] + vec[1] * vec[1]);
}

double CGeoVector3D::YZProjectLength() const
{
	return sqrt(vec[1] * vec[1] + vec[2] * vec[2]);
}

double CGeoVector3D::ZXProjectLength() const
{
	return sqrt(vec[0] * vec[0] + vec[2] * vec[2]);
}


double CGeoVector3D::Normalize()
{
	double dist = Length();

	if (dist == 0.0)
		return 0.0;
	else
	{
		vec[0] *= 1.0 / dist;
		vec[1] *= 1.0 / dist;
		vec[2] *= 1.0 / dist;
	}

	return dist;
}

double CGeoVector3D::AngleBetweenTwoVector(const CGeoVector3D& rVector) const
{
	return acos(Dot(rVector) / (Length() * rVector.Length()));
}

void CGeoVector3D::Rotate(double T[3][3])
{
	double _x, _y, _z;

	_x = T[0][0] * vec[0] + T[0][1] * vec[1] + T[0][2] * vec[2];
	_y = T[1][0] * vec[0] + T[1][1] * vec[1] + T[1][2] * vec[2];
	_z = T[2][0] * vec[0] + T[2][1] * vec[1] + T[2][2] * vec[2];

	SetVector3D(_x, _y, _z);
}

double CGeoVector3D::Angle(const CGeoVector3D& Other) const
{
	double theta, a, b, dot;
	CGeoVector3D tempV = Other;
	if (!this->IsNull() && !tempV.IsNull())
	{
		dot = this->Dot(Other);
		a = this->Magnitude();
		b = tempV.Magnitude();
		double d = dot / (a * b);
		//theta = acos();
		if (fabs(d - 1) < 1e-4)
		{
			theta = 0;
		}
		else
		{
			theta = acos(d);
		}
		return theta;
	}
	else
		return 0;

}

CGeoVector3D CGeoVector3D::Crossed(const CGeoVector3D& V1) const
{
	CGeoVector3D result;
	result.SetVector3D(
		(y() * V1.z() - z() * V1.y()),
		(z() * V1.x() - x() * V1.z()),
		(x() * V1.y() - y() * V1.x())
	);

	// 	result.SetX(GetY()*V1.GetZ()-GetZ()*V1.GetY());
	// 	result.SetY(GetZ()*V1.GetX()-GetX()*V1.GetZ());
	// 	result.SetZ(GetX()*V1.GetY()-GetY()*V1.GetX());
	return result;


}

bool CGeoVector3D::IsNull() const
{
	if (vec[0] == 0 && vec[1] == 0 && vec[2] == 0)
		return true;
	else
		return false;
}

double CGeoVector3D::Magnitude() const
{
	if (!IsNull())
	{
		double result;
		result = sqrt(pow((double)x(), 2) + pow((double)y(), 2) + pow((double)z(), 2));
		return result;
	}
	else
	{
		return 0;
	}

}

CGeoVector3D CGeoVector3D::Interpolate(CGeoVector3D& next, double percent)
{
	double a = this->Angle(next);
	CGeoVector3D v;
	if (sin(a) > 1e-3)
	{
		v = ((*this) * sin(a * (1 - percent)) + (next * sin(a * percent))) / sin(a);
	}
	else
	{
		//v = next;
		v.SetVector3D((vec[0] + next.x())/2, (vec[1] + next.y()) / 2, (vec[2] + next.z()) / 2);
	}
	
	return v;
}