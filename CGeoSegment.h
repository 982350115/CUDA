#pragma once
#include "CGeoPoint3D.h"

class CGeoSegment
{
public:
	CGeoSegment();
	CGeoSegment(CGeoPoint3D _pt_a, CGeoPoint3D _pt_b);
	~CGeoSegment();

	void setSegment(CGeoPoint3D _pt_a, CGeoPoint3D _pt_b);
	CGeoPoint3D getStartPt() { return pt_a; };
	CGeoPoint3D getEndPt() { return pt_b; };

private:
	CGeoPoint3D pt_a;
	CGeoPoint3D pt_b;
};

