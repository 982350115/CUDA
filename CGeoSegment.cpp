#include "stdafx.h"
#include "CGeoSegment.h"

CGeoSegment::CGeoSegment()
{

}

CGeoSegment::CGeoSegment(CGeoPoint3D _pt_a, CGeoPoint3D _pt_b)
{
	pt_a = _pt_a;
	pt_b = _pt_b;
}

CGeoSegment::~CGeoSegment()
{

}

void CGeoSegment::setSegment(CGeoPoint3D _pt_a, CGeoPoint3D _pt_b)
{
	pt_a = _pt_a;
	pt_b = _pt_b;
}