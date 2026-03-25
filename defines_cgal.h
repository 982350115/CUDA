#pragma once

#include <CGAL/draw_polyhedron.h>
#include <CGAL/Exact_predicates_exact_constructions_kernel.h>
#include <CGAL/IO/STL.h>
#include <CGAL/IO/polygon_mesh_io.h>
#include <CGAL/Plane_3.h>
#include <CGAL/Polyhedron_3.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/Surface_mesh_approximation/approximate_triangle_mesh.h>
#include <CGAL/Polygon_mesh_processing.h>
#include <CGAL/Polygon_mesh_processing/distance.h>
#include <CGAL/Polygon_mesh_processing/measure.h>
#include <CGAL/Polygon_mesh_processing/intersection.h>
#include <CGAL/Polygon_mesh_processing/orient_polygon_soup.h>
#include <CGAL/Polygon_mesh_processing/repair_polygon_soup.h>
#include <CGAL/Polygon_mesh_processing/polygon_soup_to_polygon_mesh.h>
#include <CGAL/Polygon_mesh_processing/orientation.h>
#include <CGAL/Polygon_mesh_processing/clip.h>
#include <CGAL/Polygon_mesh_slicer.h>
#include <CGAL/point_generators_3.h>
#include <CGAL/Reconstruction_triangulation_3.h>
#include <CGAL/Scale_space_surface_reconstruction_3.h>
#include <CGAL/Side_of_triangle_mesh.h>
#include <CGAL/Simple_cartesian.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/Timer.h>


#include <CGAL/AABB_halfedge_graph_segment_primitive.h>
#include <CGAL/AABB_tree.h>
#include <CGAL/AABB_traits.h>

//重建
#include <CGAL/Advancing_front_surface_reconstruction.h>
#include <CGAL/poisson_surface_reconstruction.h>

//IO
#include <CGAL/IO/read_points.h>
#include <CGAL/Polygon_mesh_processing/IO/polygon_mesh_io.h>
#include <CGAL/Surface_mesh_parameterization/IO/File_off.h>
#include <CGAL/IO/WKT.h>

//可视化
#include <CGAL/draw_point_set_3.h>
#include <CGAL/draw_triangulation_2.h>
#include <CGAL/draw_surface_mesh.h>
#include <CGAL/draw_polygon_2.h>
#include <CGAL/draw_face_graph.h>
#include <CGAL/draw_arrangement_2.h>


typedef CGAL::Exact_predicates_inexact_constructions_kernel		K;             //内核
typedef CGAL::Exact_predicates_exact_constructions_kernel		Kernel;
typedef CGAL::Surface_mesh<K::Point_3>							CGALMesh;
typedef std::vector<K::Point_3>									Polyline_type;
typedef std::list<Polyline_type>								Polylines;
typedef CGAL::AABB_halfedge_graph_segment_primitive<CGALMesh>   HGSP;
typedef CGAL::AABB_traits<K, HGSP>								AABB_traits;
typedef CGAL::AABB_tree<AABB_traits>							AABB_tree;
typedef CGAL::Point_set_3<K::Point_3>							Point_set;     //点集
typedef CGAL::Simple_cartesian<double>							Cartesian;
typedef Cartesian::Point_3										Point_3;
typedef Cartesian::Plane_3										Plane_3;
typedef Cartesian::Vector_3										Vector_3;
typedef CGAL::Polyhedron_3<Kernel>								Polyhedron_3;
typedef CGALMesh::Vertex_index									vertex_descriptor;
typedef CGALMesh::Face_index									face_descriptor;
typedef CGALMesh::Edge_index									edge_descriptor;
typedef CGAL::Advancing_front_surface_reconstruction<>          Reconstruction;
typedef CGAL::Scale_space_surface_reconstruction_3<K>           Reconstruction2;
typedef Reconstruction::Triangulation_3                         Triangulation_3;
typedef Reconstruction::Triangulation_data_structure_2          TDS_2;
typedef Reconstruction2::Facet_const_iterator                   Facet_iterator;


using Affine_transformation_3 = CGAL::Aff_transformation_3<K>;

//typedef std::array<std::size_t, 3> Facet; // Triple of indices

using Point = K::Point_3;

namespace VSA = CGAL::Surface_mesh_approximation;
namespace PMP = CGAL::Polygon_mesh_processing;