#pragma once

#include<iostream>
#include<embree4/rtcore.h>
#include<limits>

#include "CDexel_2D.h"
#include "CGeoPoint3D.h"
#include "CFCLObject.h"
#include "CDelaunayMesh.h"
#include "CGeoMesh.h"

const double OFFSET_DIS = 0.0005;
const int    CIRCLE_COU = 100;

class CEmbree
{
public:
	CEmbree();
	~CEmbree();

	// GPU并行方法
	void GPU_construct_dexel_2D(int _id, CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void GPU_construct_dexel_xy(CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void GPU_construct_dexel_yz(CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void GPU_construct_dexel_zx(CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);

	// CPU方法
	void set_mesh(Mesh& origin_mesh);
	void set_mesh(CDelaunayMesh& origin_mesh);
	void construct_2D_dexel(int _id, Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void construct_2D_dexel(int _id, CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);

	void construct_2D_dexel_xy(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void construct_2D_dexel_yz(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void construct_2D_dexel_zx(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);

	void construct_2D_dexel_xy(CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void construct_2D_dexel_yz(CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);
	void construct_2D_dexel_zx(CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D);

	void shot_mesh_xy(double _x, double _y, double _z, std::vector<double>& output_z);
	void shot_mesh_yz(double _x, double _y, double _z, std::vector<double>& output_x);
	void shot_mesh_zx(double _x, double _y, double _z, std::vector<double>& output_y);

protected:
	double err_dexel_length = 0.001; // 求得线素长度小于这个值不被认可

protected:
	void ArchimedeanSpiral(int _counter, float in_center1, float in_center2, float& out_axis1, float& out_axis2);
	float radiusSpeed = 0.001;
	float rotSpeed    = 30;
	CGeoVector3D  shot_direction;

	//int	counter     = 0;
	//float center_x    = 0;
	//float center_y    = 0;
	//float center_z    = 0;
	//float shot_x	  = 0;
	//float shot_y	  = 0;
	//float shot_z	  = 0;

private:
	Vertex3d* vertices;
	Vertex3d* vertexBuffer;
	Triangle* triangles;
	Triangle* indexBuffer;
	struct RTCIntersectArguments context;

	//struct RTCIntersectArguments context_xy;
	//struct RTCIntersectArguments context_yz;
	//struct RTCIntersectArguments context_zx;

	struct RTCRayHit rayHit;
	RTCDevice device;
	RTCScene scene;
	RTCGeometry geom;
};

