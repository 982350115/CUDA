#include "stdafx.h"
#include "CGAL_Delaunay.h"
#include "CGeoPointSet.h"
#include "CGAL_model_STL.h"

CGAL_Delaunay::CGAL_Delaunay()
{

}

CGAL_Delaunay::~CGAL_Delaunay()
{

}

CGeoMesh CGAL_Delaunay::stl_construction(std::vector<CGeoPoint3D>& pts_out)
{
	// 导入点云
	CGeoPointSet input_point_sets;
	input_point_sets.pushBack(pts_out);

	// 将点云转化为cgal格式
	std::vector<K::Point_3> points = input_point_sets.getPoints();

	//******************************泊松曲面重建算法********************************
	std::vector<Facet> facets;
	CGAL::advancing_front_surface_reconstruction(points.begin(), points.end(), std::back_inserter(facets));

	//**********************************保存数据**************************************
	 // copy points for random access
	std::vector<Point> vertices;
	vertices.reserve(points.size());
	std::copy(points.begin(), points.end(), std::back_inserter(vertices));
	CGAL::Surface_mesh<Point> output_mesh;
	CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(vertices, facets, output_mesh);

	CGeoMesh res_mesh(output_mesh);

	return res_mesh;
}