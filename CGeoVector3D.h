#pragma once
#include "camtoolsqilib_global.h"
class CGeoPoint3D;

class CAMTOOLSQILIB_EXPORT CGeoVector3D
{
private:
	double vec[3];           // store the 3d data (x, y, z)
public:
	CGeoVector3D Interpolate(CGeoVector3D& next, double percent);
	double Magnitude() const;
	bool IsNull() const;
	CGeoVector3D Crossed(const CGeoVector3D& V1) const;
	double Angle(const CGeoVector3D& Other) const;
	// constructor
	CGeoVector3D() { vec[0] = 0.0; vec[1] = 0.0; vec[2] = 0.0; }
	CGeoVector3D(double x, double y, double z) { vec[0] = x; vec[1] = y; vec[2] = z; }
	CGeoVector3D(const double v[3]) { vec[0] = v[0]; vec[1] = v[1]; vec[2] = v[2]; }
	CGeoVector3D(const CGeoVector3D& rVector) { SetVector3D(rVector); }
	CGeoVector3D(const CGeoVector3D* pVector) { SetVector3D(pVector); }
	CGeoVector3D(const CGeoPoint3D& rPoint);
	CGeoVector3D(const CGeoPoint3D& rP1, const CGeoPoint3D& rP2);

	virtual ~CGeoVector3D();

	// data setting
	void SetVector3D(double x, double y, double z) { vec[0] = x;    vec[1] = y;    vec[2] = z; }
	void SetVector3D(const double v[3]) { vec[0] = v[0]; vec[1] = v[1]; vec[2] = v[2]; }
	void SetVector3D(const CGeoVector3D* pVector) { SetVector3D(pVector->GetVector()); }
	void SetVector3D(const CGeoVector3D& rVector) { SetVector3D(rVector.GetVector()); }

	// data accessing
	const double* GetVector() const { return vec; }
	void GetVector(double& x, double& y, double& z) { x = vec[0]; y = vec[1]; z = vec[2]; }

	double x() const { return (vec[0]); }
	double y() const { return (vec[1]); }
	double z() const { return (vec[2]); }

	// Data access using indices
	double& operator[](int i) { return (vec[i]); }
	const double& operator[](int i) const { return (vec[i]); }

	// Operators
	CGeoVector3D& operator+=(const CGeoVector3D& rVector);
	CGeoVector3D& operator+=(const CGeoVector3D* pVector);
	CGeoVector3D& operator-=(const CGeoVector3D& rVector);
	CGeoVector3D& operator-=(const CGeoVector3D* pVector);
	CGeoVector3D& operator*=(double d);
	CGeoVector3D& operator/=(double d) { return *this *= (1.f / d); }

	CGeoVector3D  operator-() const;

	// Binary operators
	friend CGeoVector3D operator+  (const CGeoVector3D& lhs, const CGeoVector3D& rhs);
	friend CGeoVector3D operator-  (const CGeoVector3D& lhs, const CGeoVector3D& rhs);
	friend CGeoVector3D operator*  (double s, const CGeoVector3D& rhs);
	friend CGeoVector3D operator*  (const CGeoVector3D& lhs, double s) { return s * lhs; }
	friend CGeoVector3D operator/  (const CGeoVector3D& lhs, double s) { return (1.0 / s) * lhs; }
	friend CGeoVector3D operator^  (const CGeoVector3D& lhs, const CGeoVector3D& rhs);
	friend int       operator== (const CGeoVector3D& lhs, const CGeoVector3D& rhs);
	friend int       operator!= (const CGeoVector3D& lhs, const CGeoVector3D& rhs) { return !(lhs == rhs); }

	double       Dot(const CGeoVector3D& rVector)   const;
	double       Dot(const CGeoVector3D* pVector)   const;
	CGeoVector3D Cross(const CGeoVector3D& rVector)  const;
	CGeoVector3D Cross(const CGeoVector3D* pVector)  const;

	// data processing
	void         Rotate(double T[3][3]);
	double       Normalize();
	double       Length() const;
	double       XYProjectLength() const;
	double       YZProjectLength() const;
	double       ZXProjectLength() const;
	double       AngleBetweenTwoVector(const CGeoVector3D& rVector) const;
};

