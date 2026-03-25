#pragma once
#include "camtoolsqilib_global.h"
#include "CGeoVector3D.h"



class CAMTOOLSQILIB_EXPORT CGeoPoint3D
{
protected:
	double x;
	double y;
	double z;

public:
	CGeoPoint3D();
	CGeoPoint3D(double _x, double _y, double _z);
	CGeoPoint3D(CGeoVector3D& rvector) { x = rvector[0]; y = rvector[1]; z = rvector[2]; }
	virtual ~CGeoPoint3D();

	// data setting
	void SetCoord(double _x, double _y, double _z) { x = _x;   y = _y;   z = _z; }
	void SetCoord(const double v[3]) { x = v[0]; y = v[1]; z = v[2]; }
	void SetPoint3D(const CGeoVector3D& rvector) { x = rvector[0]; y = rvector[1]; z = rvector[2]; }
	void SetPoint3D(const CGeoPoint3D& rPoint3d);
	void SetPoint3D(const CGeoPoint3D* pPoint3d);
	void SetX(double _x) { x = _x; }
	void SetY(double _y) { y = _y; }
	void SetZ(double _z) { z = _z; }
	void ResetPoint();

	// data accessing
	double xCoord() const { return x; }
	double yCoord() const { return y; }
	double zCoord() const { return z; }

	//lcg::point_3d_ptr toLcgPoint();

	// operator
	friend CGeoPoint3D operator+(const CGeoPoint3D&, const CGeoPoint3D&);
	friend CGeoPoint3D operator+(const CGeoVector3D&, const CGeoPoint3D&);
	friend CGeoPoint3D operator+(const CGeoPoint3D&, const CGeoVector3D&);
	friend CGeoPoint3D operator-(const CGeoPoint3D&, const CGeoPoint3D&);
	friend CGeoPoint3D operator-(const CGeoVector3D&, const CGeoPoint3D&);
	friend CGeoPoint3D operator-(const CGeoPoint3D&, const CGeoVector3D&);
	friend CGeoPoint3D operator*(const double&, const CGeoPoint3D&);
	friend CGeoPoint3D operator*(const CGeoPoint3D&, const double&);
	friend CGeoPoint3D operator*(const CGeoPoint3D&, const CGeoPoint3D&);

	bool operator==(const CGeoPoint3D& p)const;
	bool operator!=(const CGeoPoint3D& p)const;

	CGeoPoint3D& operator+=(const CGeoPoint3D&);
	double DotMultiply(const CGeoPoint3D& point) const;

	// data process
	double      Lenght();
	double      Normalize();
	double      DistanceFromPoint(const CGeoPoint3D& point) const;
	void        Translate(double T[3]);
	void        Translate(const CGeoVector3D& rVector);
	void        Rotate(double T[3][3]);

};

inline CGeoPoint3D::CGeoPoint3D(double _x, double _y, double _z)
{
	x = _x;
	y = _y;
	z = _z;
}

//class InfoPosMachineTool;
//
//class CAMTOOLSQILIB_EXPORT CGeoPointSet
//{
//public:
//	CGeoPointSet() {}
//	~CGeoPointSet() {}
//
//	CGeoPointSet             transform(InfoPosMachineTool _M_input);
//	int                      size();
//	void                     clear();
//	void                     pushBack(CGeoPoint3D _pt);
//	void                     pushBack(CGeoPointSet _pts);
//	void                     pushBack(std::vector<CGeoPoint3D>& _pts);
//
//	friend CGeoPointSet      operator+(CGeoPointSet&, CGeoPointSet&);
//
//private:
//	std::vector<CGeoPoint3D> pt_sets;
//};