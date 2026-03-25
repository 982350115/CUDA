#include "stdafx.h"
#include "CGAL_model_STL.h"
#include "CGeoVector3D.h"
#include "CGeoPoint3D.h"
#include "defines_cgal.h"

void CGAL_model_STL::read_stl(std::string _path)
{
	mesh.clear();													// 重要：不清空刀具Mesh会叠加导致刀具切片等错误而闪退 
	std::vector<CGAL::cpp11::array<double, 3> >		points;
	std::vector<CGAL::cpp11::array<int, 3> >		triangles;

	CGAL::IO::read_STL(_path, points, triangles);

	//cout << "number of points in soup : " << points.size() << "\n";
	//cout << "number of triangles in soup : " << triangles.size() << "\n";

	CGAL::Polygon_mesh_processing::orient_polygon_soup(points, triangles);
	//CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(points, triangles, poly_Partition);
    CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(points, triangles, mesh);

	//cout << "number of points : " << points.size() << "\n";
	//cout << "number of triangles : " << triangles.size() << "\n";
	//cout << "number of facets : " << poly_Partition.size_of_facets() << "\n";
	//CGAL::draw(poly_Partition);
	discrete_model();
}

void CGAL_model_STL::read_stl2(std::string _path)
{
	//CGAL::IO::read_polygon_mesh(_path, poly_Partition);
    CGAL::IO::read_polygon_mesh(_path, mesh);

	//CGAL::draw(poly_Partition);
	discrete_model();
}

void CGAL_model_STL::write_stl(std::string _path)
{
	//CGAL::IO::write_STL(_path, poly_Partition);
    CGAL::IO::write_STL(_path, mesh);
}

void CGAL_model_STL::write_stl2(std::string _path)
{
	//CGAL::IO::write_polygon_mesh(_path, poly_Partition);
    CGAL::IO::write_polygon_mesh(_path, mesh);
}

CGeoPointSet CGAL_model_STL::intersect_with_plane(CGAL_plane _plane)
{
	CGeoPointSet res_points;

	//std::string outputFile = "XXXX.xyz";

	//std::vector< std::vector<Point_3> > polyline;

    if (!CGAL::is_empty(mesh) && CGAL::is_triangle_mesh(mesh))
    {
        // 一般方法
		CGAL::Polygon_mesh_slicer<CGALMesh, K> slicer(mesh);
		Polylines polylines;
		slicer(_plane.getModel(), std::back_inserter(polylines));   //指定平面实现对网格的剖分

        // 使用AABB树加速相交测试
  //      Polylines polylines;
		//AABB_tree tree(edges(mesh).first, edges(mesh).second, mesh);
		//CGAL::Polygon_mesh_slicer<CGALMesh, K> slicer_aabb(mesh, tree);
		//slicer_aabb(_plane.getModel(), std::back_inserter(polylines));

		Point_set points;
		for (const Polyline_type& poly : polylines)
		{
			for (int i = 0; i < poly.size(); ++i)
			{
				points.insert(poly[i]);
			}
		}
		//points.add_normal_map();

		//***********************************保存文件************************************
		//if (!CGAL::IO::write_XYZ(outputFile, points)) {
		//	std::cerr << "Error: cannot save file " << outputFile << std::endl;
		//}

		int num_pt = points.size();
		if (num_pt > 1)
		{
			for (int i = 1; i < num_pt; i++)
			{
				//CGeoPoint3D onePt(points.point(i).x(), points.point(i).y(), points.point(i).z());
				//res_points.pushBack(onePt);

				if (i == 1)
				{
					CGeoPoint3D onePt(points.point(i - 1).x(), points.point(i - 1).y(), points.point(i - 1).z());
					res_points.pushBack(onePt);
				}

				std::vector<K::Point_3> inter_pts = interpolate(points.point(i-1), points.point(i), 1.0);

				int num_inter = inter_pts.size();
				for (int j = 0; j < num_inter; j++)
				{
					CGeoPoint3D onePt(inter_pts.at(j).x(), inter_pts.at(j).y(), inter_pts.at(j).z());
					res_points.pushBack(onePt);
				}
			}
		}

		//***********************************保存文件************************************
		//std::vector<K::Point_3> pointss = res_points.getPoints();
		//std::string outputFile2 = "XXXX.xyz";
		//if (!CGAL::IO::write_XYZ(outputFile2, pointss)) {
		//	std::cerr << "Error: cannot save file " << outputFile2 << std::endl;
		//}

    }

	return res_points;
}

CGeoPointSet CGAL_model_STL::extract_vertexes()
{
	CGeoPointSet res_points;
	Point_set points;//测试

	CGALMesh::Vertex_range::iterator  vb, ve;
	CGALMesh::Vertex_range r = mesh.vertices();	// The iterators can be accessed through the C++ range API
	vb = r.begin();
	ve = r.end();

	for (vertex_descriptor vd : mesh.vertices()) {
		CGAL::Epick::Point_3 point = mesh.point(vd);
		CGeoPoint3D onePt(point.x(), point.y(), point.z());
		res_points.pushBack(onePt);
		
		points.insert(point);//测试
	}
	points.add_normal_map();


	// 计算包围盒
	res_points.calcuAABBBox();
	double z_max = res_points.AABB_max_pt.zCoord();
	double z_min = res_points.AABB_min_pt.zCoord();
	double dis = abs(z_max -z_min);
	int inter_num = (INT)(dis / error) + 1;
	double inter_dis = dis / (double)inter_num;

	for (int i = 1; i < inter_num-1; i++)
	{
		//构造平面
		double z_val = z_min + inter_dis * double(i);
		K::Point_3     _p(0, 0, z_val);
		K::Vector_3    _v(0, 0, 1);
		CGAL_plane     _plane(_p, _v);
		CGeoPointSet   inter_pts = intersect_with_plane(_plane);
		res_points.pushBack(inter_pts);

		std::vector<K::Point_3>  ss = inter_pts.getPoints();

		int sd = ss.size();
		for (int j = 0; j < sd; j++)
		{
			points.insert(ss.at(j));
		}
		
	}

	//***********************************保存文件************************************
	//std::string outputFile = "extract_vertexes.xyz";
	//if (!CGAL::IO::write_XYZ(outputFile, points)) {
	//	std::cerr << "Error: cannot save file " << outputFile << std::endl;
	//}

	return res_points;
}

CGAL_model_STL CGAL_model_STL::clip_by_plane(CGAL_plane _plane)
{
	CGAL_model_STL res_mesh;

	CGALMesh new_mesh = mesh;

	bool status = CGAL::Polygon_mesh_processing::clip(
		new_mesh,		//mesh数据
		_plane.getModel(),			//平面
		CGAL::Polygon_mesh_processing::parameters::clip_volume(false)		//true是输出一个封闭的Mesh，false则是输出一个开放的Mesh
	);

	res_mesh.set_model(new_mesh);

	//CGAL::draw(res_mesh, "Mesh");

	return res_mesh;
}

CGAL_model_STL CGAL_model_STL::clip_by_plane_inv(CGAL_plane _plane)
{
	CGAL_model_STL res_mesh;

	CGALMesh new_mesh = mesh;

	bool status = CGAL::Polygon_mesh_processing::clip(
		new_mesh,						    //mesh数据
		_plane.getReversePlane(),			//平面
		CGAL::Polygon_mesh_processing::parameters::clip_volume(false)		//true是输出一个封闭的Mesh，false则是输出一个开放的Mesh
	);

	res_mesh.set_model(new_mesh);

	//CGAL::draw(res_mesh, "Mesh");

	return res_mesh;
}

std::vector<CGAL_model_STL> CGAL_model_STL::split_by_plane(CGAL_plane _plane)
{
	std::vector<CGAL_model_STL> res_models;

	CGALMesh new_mesh = mesh;
	CGAL::Polygon_mesh_processing::split(new_mesh, _plane.getModel(), CGAL::Polygon_mesh_processing::parameters::use_compact_clipper(true));
	std::vector<CGALMesh> meshes;
	PMP::split_connected_components(new_mesh, meshes, CGAL::Polygon_mesh_processing::parameters::all_default());
	CGALMesh mesh1 = meshes[0];//分割为2个多面体
	CGALMesh mesh2 = meshes[1];
	CGAL_model_STL res_mesh1;
	CGAL_model_STL res_mesh2;
	res_mesh1.set_model(mesh1);
	res_mesh2.set_model(mesh2);
	res_models.push_back(res_mesh1);
	res_models.push_back(res_mesh2);

	return res_models;
}

Mesh CGAL_model_STL::union_models(CGAL_model_STL model1, CGAL_model_STL model2)
{
	CGALMesh mesh1 = model1.get_model_cgal();
	CGALMesh mesh2 = model2.get_model_cgal();
	CGALMesh meshout1;
	CGALMesh meshout2;
	//bool valid_union1 = PMP::corefine_and_compute_difference(mesh1, mesh, meshout1);
	bool valid_union2 = PMP::corefine_and_compute_union(mesh1, mesh, meshout1);

	//std::string outputFile = "union.stl";
	//CGAL::IO::write_polygon_mesh(outputFile, meshout1);

	return get_model(meshout1);
}

Mesh CGAL_model_STL::union_models(CGALMesh model1, CGALMesh model2)
{
	CGALMesh meshout1;
	CGALMesh meshout2;
	bool valid_union1 = PMP::corefine_and_compute_union(model1, mesh, meshout1);
	bool valid_union2 = PMP::corefine_and_compute_union(model2, meshout1, meshout2);

	//std::string outputFile = "union.stl";
	//CGAL::IO::write_polygon_mesh(outputFile, meshout2);

	return get_model(meshout2);
}

Mesh CGAL_model_STL::union_models(CGAL_model_STL model)
{
	CGALMesh mesh1 = model.get_model_cgal();

	CGALMesh meshout1;

	bool valid_union1 = PMP::corefine_and_compute_union(mesh1, mesh, meshout1);

	//std::string outputFile = "union.stl";
	//CGAL::IO::write_polygon_mesh(outputFile, meshout1);

	return get_model(meshout1);
}

Mesh CGAL_model_STL::sweep_tool(double _tool_len, InfoPosMachineToolBlock& _toolpath)
{
	CGALMesh back_mesh;
	CGALMesh front_mesh;

	//根据轨迹获得点云
	CGeoPointSet sweep_cloud;
	int path_num = _toolpath.number();
	if (path_num > 1)
	{
		for (int i = 0; i < path_num; i++)
		{
			InfoPosMachineTool one_order = _toolpath.one_block.at(i);

			if (i == 0)
			{
				//back_mesh = trans_model(back_model, _tool_len, one_order);
				CGeoVector3D  dir = get_move_dir(one_order, _toolpath.one_block.at(i+1));
				CGeoPointSet back_cloud = backPts.transform(_tool_len, one_order, dir);
				sweep_cloud.pushBack(back_cloud);
			}
			else if (i == path_num - 1)
			{
				//front_mesh = trans_model(front_model, _tool_len, one_order);
				CGeoVector3D  dir = get_move_dir(_toolpath.one_block.at(i - 1), one_order);
				CGeoPointSet front_cloud = frontPts.transform(_tool_len, one_order, dir);
				sweep_cloud.pushBack(front_cloud);
			}
			else
			{
				CGeoVector3D  dir = get_move_dir(_toolpath.one_block.at(i - 1), _toolpath.one_block.at(i + 1));
				CGeoPointSet bone_cloud = bonePts.transform(_tool_len, one_order, dir);
				sweep_cloud.pushBack(bone_cloud);
			}
		}
	}

	//根据点云开展重建
	std::vector<K::Point_3> points = sweep_cloud.getPoints();
	//std::string outputFile2 = "XXXX2.xyz";
	//if (!CGAL::IO::write_XYZ(outputFile2, points)) {
	//	std::cerr << "Error: cannot save file " << outputFile2 << std::endl;
	//}

	std::vector<Facet> facets;
	CGAL::advancing_front_surface_reconstruction(points.begin(), points.end(), std::back_inserter(facets));

	CGAL::Surface_mesh<Point> complex_mesh;
	CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(points, facets, complex_mesh);
	//std::ofstream out("complex_mesh.stl");
	//out << complex_mesh;
	//out.close();

	CGAL_model_STL sweep_mesh;
	sweep_mesh.set_model(complex_mesh);

	Mesh res_mesh = sweep_mesh.union_models(back_mesh, front_mesh);
	return res_mesh;
	
	//Mesh res_mesh = sweep_mesh.get_model();
	//return res_mesh;

}

Mesh CGAL_model_STL::sweep(double _tool_len, InfoPosMachineToolBlock& _toolpath)
{
	//Mesh res_mesh;

	//将原始刀具模型切开得到2个STL模型，一个中间点集
	K::Point_3     _p(0, 0, 0);
	K::Vector_3    _v(-1, 0, 0);  // 这个影响扫掠体面三角面片的顺逆时针，从而影响bool运算的正确性
	CGAL_plane     _plane(_p, _v);
	CGeoPointSet   bonePts = intersect_with_plane(_plane);

	//std::vector<K::Point_3> pointss = bonePts.getPoints();
	//std::string outputFile = "sweep_cloud.xyz";
	//if (!CGAL::IO::write_XYZ(outputFile, pointss)) {
	//	std::cerr << "Error: cannot save file " << outputFile << std::endl;
	//}

	//CGAL_model_STL back_model  = clip_by_plane(_plane);
	//CGAL_model_STL front_model = clip_by_plane_inv(_plane);
	//CGeoPointSet   backPts  = back_model.extract_vertexes();
	//CGeoPointSet   frontPts = front_model.extract_vertexes();


	CGALMesh back_model;
	CGALMesh front_model;
	//根据轨迹获得点云
	CGeoPointSet sweep_cloud;
	int path_num = _toolpath.number();
	if (path_num > 1)
	{
		for (int i = 0; i < path_num; i++)
		{
			InfoPosMachineTool one_order = _toolpath.one_block.at(i);

			if (i == 0)
			{
				back_model = this->trans_model(_tool_len, one_order);
			}
			else if (i == path_num - 1)
			{
				front_model = this->trans_model(_tool_len, one_order);
			}
			else
			{
				CGeoPointSet bone_cloud = bonePts.transform(_tool_len, one_order);
				sweep_cloud.pushBack(bone_cloud);
			}
		}
	}

	//根据点云开展重建
	std::vector<K::Point_3> points = sweep_cloud.getPoints();
	//std::string outputFile = "sweep_cloud.xyz";
	//if (!CGAL::IO::write_XYZ(outputFile, points)) {
	//	std::cerr << "Error: cannot save file " << outputFile << std::endl;
	//}
	// 



	std::vector<Facet> facets;
	CGAL::advancing_front_surface_reconstruction(points.begin(), points.end(), std::back_inserter(facets));

	// **********************************生成并显示网格模型**************************************
	//std::vector<K::Point_3> vertices;
	//vertices.reserve(points.size());
	//std::copy(points.begin(), points.end(), std::back_inserter(vertices));

	CGAL::Surface_mesh<Point> complex_mesh;
	CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(points, facets, complex_mesh);
	//std::ofstream out("complex_mesh.stl");
	//out << complex_mesh;
	//out.close();

	CGAL_model_STL sweep_mesh;
	sweep_mesh.set_model(complex_mesh);


	// **********************************简化模型**************************************

	//std::vector<K::Point_3> anchors;
	//std::vector<std::array<std::size_t, 3> > triangles;
	//bool is_manifold = VSA::approximate_triangle_mesh(complex_mesh,
	//	CGAL::parameters::seeding_method(VSA::HIERARCHICAL). // 分级种子
	//	max_number_of_proxies(200). // 最大代理种子数量
	//	number_of_iterations(50). // 聚类迭代次数
	//	anchors(std::back_inserter(anchors)). // 锚点
	//	triangles(std::back_inserter(triangles))); // 三角形索引

	//PMP::orient_polygon_soup(anchors, triangles);

	//CGALMesh simple_mesh;
	//PMP::polygon_soup_to_polygon_mesh(anchors, triangles, simple_mesh);
	//std::ofstream simple_out("simple_mesh.stl");
	//simple_out << simple_mesh;
	//simple_out.close();

	// **********************************保存数据**************************************
	//// copy points for random access
	//const std::string output_filename = "xxxkitten.ply";        //输出数据路径
	//std::vector<Point> vertices;
	//vertices.reserve(points.size());
	//std::copy(points.begin(), points.end(), std::back_inserter(vertices));
	//CGAL::Surface_mesh<Point> output_mesh;
	//CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(vertices, facets, output_mesh);
	//std::ofstream f(output_filename);
	//f << output_mesh;
	//f.close();

	//Mesh res_mesh = get_model(anchors, triangles);

	//********************************************************************************

	//Mesh res_mesh = get_model(points, facets);
	Mesh res_mesh = sweep_mesh.union_models(back_model, front_model);

	return res_mesh;



	//////////////////////////////////////////////////////////////////////////////
//#include <iostream>
//#include <iterator>
//#include <map>
//#include <utility>
//#include <vector>
//
//#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
//#include <CGAL/Polyhedron_3.h>
//#include <CGAL/Polygon_mesh_processing/IO/polygon_mesh_io.h>
//#include <CGAL/Polygon_mesh_processing/remesh.h>
//#include <CGAL/Polygon_mesh_processing/corefinement.h>
//#include <CGAL/boost/graph/selection.h>
//
////IO
//#include <CGAL/IO/read_points.h>
//
////可视化
//#include <CGAL/draw_point_set_3.h>
//#include <CGAL/draw_triangulation_2.h>
//#include <CGAL/draw_surface_mesh.h>
//#include <CGAL/draw_polygon_2.h>
//#include <CGAL/draw_face_graph.h>
//
//	typedef CGAL::Exact_predicates_inexact_constructions_kernel Kernel;
//	typedef CGAL::Surface_mesh<Kernel::Point_3>                        Mesh;
//	typedef boost::graph_traits<Mesh>::halfedge_descriptor        halfedge_descriptor;
//	typedef boost::graph_traits<Mesh>::edge_descriptor            edge_descriptor;
//	typedef boost::graph_traits<Mesh>::face_descriptor            face_descriptor;
//	namespace PMP = CGAL::Polygon_mesh_processing;
//	namespace params = CGAL::parameters;
//
//	int main(int argc, char** argv)
//	{
//		//**********************************获取顶点数据***************************************
//		const std::string filename1 = (argc > 1) ? argv[1] :
//			CGAL::data_file_path(R"(C:\Users\23547\Desktop\TEST\CGAL\data\meshes\blobby.off)");
//		const std::string filename2 = (argc > 2) ? argv[2] :
//			CGAL::data_file_path(R"(C:\Users\23547\Desktop\TEST\CGAL\data\meshes\eight.off)");
//
//		const std::string outputFile = R"(C:\Users\23547\Desktop\TEST\CGAL\data\test\result.off)";
//
//		Mesh mesh1, mesh2;
//		if (!PMP::IO::read_polygon_mesh(filename1, mesh1) || !PMP::IO::read_polygon_mesh(filename2, mesh2))
//		{
//			std::cerr << "Invalid input." << std::endl;
//			return 1;
//		}
//
//		//**********************************网格并集***************************************
//		Mesh out;
//		bool valid_union = PMP::corefine_and_compute_union(mesh1, mesh2, out);
//
//		//***********************************保存文件*****************************************
//		CGAL::IO::write_polygon_mesh(outputFile
//			, out, CGAL::parameters::stream_precision(17));
//
//		//************************************可视化*****************************************
//		CGAL::draw(out, "SurfaceMesh");
//
//		std::cout << "计算成功！" << std::endl;
//		system("pause");
//		return EXIT_SUCCESS;
//	}


}

std::vector<K::Point_3> CGAL_model_STL::interpolate(K::Point_3 _start, K::Point_3 _end, double _err)
{
	std::vector<K::Point_3> res_pts;
	//res_pts.push_back(_start);

	CGeoPoint3D pt_s(_start.x(), _start.y(), _start.z());
	CGeoPoint3D pt_e(_end.x(), _end.y(), _end.z());
	CGeoVector3D vt( _end.x() - _start.x(), _end.y() - _start.y(), _end.z() - _start.z());

	double dis = vt.Length();
	vt.Normalize();

	if (dis > _err)
	{
		int num = (INT)(dis / _err) + 1;
		double dis_step = dis / (double)num;
		for (int i = 1; i < num; i++)
		{
			CGeoPoint3D one_pt = pt_s + vt *dis_step * i;
			K::Point_3 K_pt(one_pt.xCoord(), one_pt.yCoord(), one_pt.zCoord());
			res_pts.push_back(K_pt);
		}
	}
	else
	{
		res_pts.push_back(_end);
	}
	
	return res_pts;
}


void CGAL_model_STL::set_model(CGALMesh _mesh)
{
	mesh = _mesh;
}

void CGAL_model_STL::set_model(std::shared_ptr<CFCLObject>& _obj)
{
	Mesh input_mesh = _obj->get_mesh_initial(0);

	std::vector<CGAL::cpp11::array<double, 3> >		points;
	std::vector<CGAL::cpp11::array<int, 3> >		triangles;

	int num_vtx = input_mesh.vertices.size();
	for (int i = 0; i < num_vtx; i++)
	{
		CGAL::cpp11::array<double, 3> one_pt;
		one_pt[0] = input_mesh.vertices.at(i).x();
		one_pt[1] = input_mesh.vertices.at(i).y();
		one_pt[2] = input_mesh.vertices.at(i).z();
		points.push_back(one_pt);
	}

	int num_fac = input_mesh.indices.size();
	for (int i = 0; i < num_fac; i++)
	{
		CGAL::cpp11::array<int, 3> one_fs;
		one_fs[0] = input_mesh.indices.at(i)[0];
		one_fs[1] = input_mesh.indices.at(i)[1];
		one_fs[2] = input_mesh.indices.at(i)[2];
		triangles.push_back(one_fs);
	}

	//CGAL::Polygon_mesh_processing::orient_polygon_soup(points, triangles);
	CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(points, triangles, mesh);

	//const std::string output_filename = "setmodel.ply";        //输出数据路径
	//std::ofstream f(output_filename);
	//f << mesh;
	//f.close();
}

Mesh CGAL_model_STL::get_model(std::vector<K::Point_3>& pts, std::vector<Facet>& _fts)
{
	Mesh res_mesh(pts, _fts);

	int num_vtx = pts.size();
	for (int i = 0; i < num_vtx; i++)
	{
		K::Point_3 one_pt = pts.at(i);
		fcl::Vector3d fcl_pt;
		fcl_pt[0] = one_pt.x();
		fcl_pt[1] = one_pt.y();
		fcl_pt[2] = one_pt.z();

		res_mesh.vertices.push_back(fcl_pt);
	}

	int num_fac = _fts.size();
	for (int i = 0; i < num_fac; i++)
	{
		Facet one_fs = _fts.at(i);
		fcl::Triangle fcl_fs;
		fcl_fs[0] = one_fs[0];
		fcl_fs[1] = one_fs[1];
		fcl_fs[2] = one_fs[2];
		res_mesh.indices.push_back(fcl_fs);
	}

	return res_mesh;
}

Mesh CGAL_model_STL::get_model(CGALMesh _mesh)
{
	std::vector<K::Point_3> _vertices;
	std::vector<Facet>      _indices;

	for (vertex_descriptor vd : _mesh.vertices()) {
		//CGAL::Epick::Point_3 point = mesh.point(vd);
		K::Point_3 point = _mesh.point(vd);
		_vertices.push_back(point);
	}

	for (face_descriptor fd : _mesh.faces())
	{
		Facet f_index; int i = 0;
		for (vertex_descriptor vd : vertices_around_face(_mesh.halfedge(fd), _mesh)) {
			if (i < 3)
			{
				f_index[i] = vd.idx();
				i++;
			}
		}
		_indices.push_back(f_index);
	}

	Mesh res_mesh(_vertices, _indices);
	return res_mesh;
}

CGALMesh CGAL_model_STL::get_model_cgal()
{
	return mesh;
}

Mesh CGAL_model_STL::get_model()
{
	std::vector<K::Point_3> _vertices; 
	std::vector<Facet>      _indices;

	for (vertex_descriptor vd : mesh.vertices()) {
		//CGAL::Epick::Point_3 point = mesh.point(vd);
		K::Point_3 point = mesh.point(vd);
		_vertices.push_back(point);
	}

	//for (face_descriptor fd : mesh.faces()) {
	//	CGAL::Vertex_around_face_iterator<Mesh> vbegin, vend;
	//	for (boost::tie(vbegin, vend) = CGAL::vertices_around_face(mesh.halfedge(fd), mesh); vbegin != vend; vbegin++) {
	//		
	//	}
	//}

	for (face_descriptor fd : mesh.faces())
	{
		Facet f_index; int i = 0;
		for (vertex_descriptor vd : vertices_around_face(mesh.halfedge(fd), mesh)) {
			if (i < 3)
			{
				f_index[i] = vd.idx();
				i++;
			}
		}
		_indices.push_back(f_index);
	}

	Mesh res_mesh(_vertices, _indices);
	return res_mesh;
}

void CGAL_model_STL::discrete_model()
{
	//将原始刀具模型切开得到2个STL模型，一个中间点集
	K::Point_3     _p(0, 0, 0);
	K::Vector_3    _v(-1, 0, 0);
	CGAL_plane     _plane(_p, _v);
	bonePts.clear();
	bonePts = intersect_with_plane(_plane);

	//****************************************************************************
	//std::vector<K::Point_3> pointss = bonePts.getPoints();
	//std::string outputFile2 = "XXXX.xyz";
	//if (!CGAL::IO::write_XYZ(outputFile2, pointss)) {
	//	std::cerr << "Error: cannot save file " << outputFile2 << std::endl;
	//}

	CGAL_model_STL front_stl = this->clip_by_plane(_plane);
	CGAL_model_STL back_stl = this->clip_by_plane_inv(_plane);

	backPts  = back_stl.extract_vertexes();
	frontPts = front_stl.extract_vertexes();

	//****************************************************************************
	//std::vector<K::Point_3> pointss = bonePts.getPoints();
	//std::string outputFile2 = "XXXX.xyz";
	//if (!CGAL::IO::write_XYZ(outputFile2, pointss)) {
	//	std::cerr << "Error: cannot save file " << outputFile2 << std::endl;
	//}
}

CGALMesh CGAL_model_STL::trans_model(CRobotMatrix _m)
{
	CGALMesh res_model = mesh;
	
	Affine_transformation_3 trans(_m.get_element(0), _m.get_element(1), _m.get_element(2), _m.get_element(3),
		_m.get_element(4), _m.get_element(5), _m.get_element(6), _m.get_element(7),
		_m.get_element(8), _m.get_element(9), _m.get_element(10), _m.get_element(11));
	PMP::transform(trans, res_model);

	return res_model;
}

CGALMesh CGAL_model_STL::trans_model(CGALMesh input_mesh, CRobotMatrix _m)
{
	CGALMesh res_model = input_mesh;

	Affine_transformation_3 trans(_m.get_element(0), _m.get_element(1), _m.get_element(2), _m.get_element(3),
		_m.get_element(4), _m.get_element(5), _m.get_element(6), _m.get_element(7),
		_m.get_element(8), _m.get_element(9), _m.get_element(10), _m.get_element(11));
	PMP::transform(trans, res_model);

	return res_model;
}

CGALMesh CGAL_model_STL::trans_model(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input)
{
	CGeoVector3D v_z(_M_input.info[3], _M_input.info[4], _M_input.info[5]);
	CGeoVector3D v_x(1, 0, 0);
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_M_input.info[0], _M_input.info[1], _M_input.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	CRobotMatrix _add_matrix;
	_add_matrix.SetRobotMatrixPos(0, 0, _dis_clp_to_toolCooerd);
	_M = _M * _add_matrix;

	return trans_model(_M);
}

CGALMesh CGAL_model_STL::trans_model(CGALMesh input_mesh, double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input)
{
	CGeoVector3D v_z(_M_input.info[3], _M_input.info[4], _M_input.info[5]);
	CGeoVector3D v_x(1, 0, 0);
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_M_input.info[0], _M_input.info[1], _M_input.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	CRobotMatrix _add_matrix;
	_add_matrix.SetRobotMatrixPos(0, 0, _dis_clp_to_toolCooerd);
	_M = _M * _add_matrix;

	return trans_model(input_mesh, _M);
}

CGeoVector3D CGAL_model_STL::get_move_dir(InfoPosMachineTool& _firPt, InfoPosMachineTool& _secPt)
{
	CGeoPoint3D p_first(_firPt.info[0], _firPt.info[1], _firPt.info[2]);
	CGeoPoint3D p_second(_secPt.info[0], _secPt.info[1], _secPt.info[2]);
	CGeoVector3D res_v = p_second - p_first;
	res_v.Normalize();
	return res_v;
}