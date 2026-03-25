#include "stdafx.h"
#include "CGAL_plane.h"
#include "defines_cgal.h"

CGAL_plane::CGAL_plane(K::Point_3 _p, K::Vector_3 _v)
{
	PTR_plane = std::make_shared<K::Plane_3>(_p, _v);
}

K::Plane_3 CGAL_plane::getModel()
{
	K::Plane_3 res;
	res = *PTR_plane;
	return res;
}

K::Plane_3 CGAL_plane::getReversePlane()
{
	K::Plane_3 res = PTR_plane->opposite();
	return res;
}