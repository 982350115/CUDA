#pragma once

//#include "defines_cgal.h"

class CGAL_plane
{
public:
	CGAL_plane(K::Point_3 _p, K::Vector_3 _v);
	~CGAL_plane(){}

	K::Plane_3 getModel();
	K::Plane_3 getReversePlane();

private:
	std::shared_ptr<K::Plane_3> PTR_plane;
};

