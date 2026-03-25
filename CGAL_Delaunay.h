#pragma once
#include "CFCLObject.h"
#include "CGeoPoint3D.h"
#include "CGeoMesh.h"

class CGAL_Delaunay
{
public:
	CGAL_Delaunay();
	~CGAL_Delaunay();

	CGeoMesh stl_construction(std::vector<CGeoPoint3D>& pts_out);
};

