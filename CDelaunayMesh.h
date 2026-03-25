#pragma once

#include "CRobotMatrix.h"

#include "..\CAMToolsCuda\CAMToolsCuda.h"

class CGeoPoint3D;

class CDelaunayMesh
{
public:
	CDelaunayMesh();
	CDelaunayMesh(std::vector<GVec>& vertices, std::vector<cuda::GTri>& indices);
	~CDelaunayMesh(){}

public:
	std::shared_ptr<cuda::GMesh>    get_mesh_GPU();

public:
	void							clearAll();
	void							pushBack_point(CGeoPoint3D& point);
	void							pushBack_point(double a, double b, double c);
	void							pushBack_index(int a, int b, int c);
	void							pushBack_point(std::vector<GVec>& _vertexes);
	void							pushBack_index(std::vector<cuda::GTri>& _indexes);
	void							addMesh(CDelaunayMesh& _aNewMesh);
	int								number_vertex();
	int								number_triangle();
	bool							if_null();

	CDelaunayMesh					transform(CRobotMatrix _m);
	CDelaunayMesh					mirror(double A, double B, double C, double D);

	void							reset_MinMax_points();
	void							set_MinMax_point(double _x, double _y, double _z);
	void							set_MinMax_points();
	CGeoPoint3D						get_min_point() { return AABB_min_pt; }
	CGeoPoint3D						get_max_point() { return AABB_max_pt; }

	std::vector<GVec>&              get_all_vertexes();
	std::vector<cuda::GTri>&        get_all_indexes();
	GVec*						    get_first_vertex_pointer();
	cuda::GTri*						get_first_index_pointer();

	void							output_stl_file();
	void							output_stl_file(QString _fileName);
	void							input_stl_file();

private:

	std::vector<GVec>		    vertices;
	std::vector<cuda::GTri>         indices;

	CGeoPoint3D						AABB_min_pt;
	CGeoPoint3D						AABB_max_pt;

};

typedef std::shared_ptr<CDelaunayMesh> PTR_DelaunayMesh;


