#pragma once

#define FCL_EXPORT
#include <fcl/fcl.h>
#include "defines_vtk.h"
#include "CGeoPoint3D.h"
#include "CBVHNode.h"
#include "CGeoTriangle.h"
//#include "CAMToolsCuda.h"

class faceIndex
{
public:
	faceIndex() {}
	faceIndex(int _a, int _b, int _c);
	~faceIndex() {}

	int index[3] = {0};
};

class CGeoMesh
{
public:
	CGeoMesh();
	//CGeoMesh(GVec* _vertices, int num_pt, cuda::GTri* _indices, int num_tri);
	CGeoMesh(std::vector<fcl::Vector3d>& _vertices, std::vector<fcl::Triangle>& _indices);
	CGeoMesh(std::vector<K::Point_3>& _vertices, std::vector<Facet>& _indices);
	CGeoMesh(CGAL::Surface_mesh<Point>& _cgal_mesh);
	~CGeoMesh(){}

	// 方法
	int							 size_triangles() { return m_indices.size(); }
	int							 size_points()	  { return m_vertices.size(); }
	std::vector<CGeoPoint3D>	 get_points()	  { return m_vertices; }
	std::vector<faceIndex>		 get_triangles()  { return m_indices; }
	void						 push_back(std::vector<fcl::Vector3d>& _vertices, std::vector<fcl::Triangle>& _indices);
	CGeoPoint3D					 get_min_point()  { return AABB_min_pt; }
	CGeoPoint3D					 get_max_point()  { return AABB_max_pt; }
	CGeoTriangle				 get_triangle(faceIndex _face_index);
	CGeoPoint3D					 get_triangle_center(faceIndex _face_index);

	std::shared_ptr<CBVHNode>	 buildBVH(int _left_index, int _right_index, int max_num);  //std::vector<faceIndex> m_indices面的索引从_left_index到_right_index，max_num一个BVH中的最大值
	std::shared_ptr<CBVHNode>	 buildBVH_SAH(int _left_index, int _right_index, int max_num);

	// 按照三角形中心排序 -- 比较函数
	bool						 cmpx(const faceIndex& t1, const faceIndex& t2);
	bool						 cmpy(const faceIndex& t1, const faceIndex& t2);
	bool						 cmpz(const faceIndex& t1, const faceIndex& t2);

	// 显示
	vtkSmartPointer<vtkActor>	 render(vtkRBG _rgb);                  // 单色面
	vtkSmartPointer<vtkActor>	 render(std::vector<vtkRBG>& _rgb);    // 彩色面-有多少个点就有多少个rgb颜色
	void						 update_byPolydate();

	//输出
	void                         output_stl_file();

private:
	std::vector<CGeoPoint3D>	 m_vertices; 
	std::vector<faceIndex>		 m_indices;
	CGeoPoint3D					 AABB_min_pt;
	CGeoPoint3D					 AABB_max_pt;

	vtkSmartPointer<vtkPolyData> m_polydata;
	vtkSmartPointer<vtkActor>    m_actor_Mesh = nullptr;
};

