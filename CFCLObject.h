#pragma once

#define FCL_EXPORT
#include <fcl/fcl.h>
#include <fcl/math/bv/AABB.h>
#include <fcl/narrowphase/collision.h>
#include <Eigen/Core>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "CRobotMatrix.h"
#include "CInfoCollision.h"
#include "CGeoMesh.h"

// 读Qjson文件专用
#include "defines_qt.h"
//#include "defines_cgal.h"
#include "..\CAMToolsCuda\CAMToolsCuda.h"

class Mesh {
public:
	Mesh(){}
	Mesh(std::vector<fcl::Vector3d> vertices, std::vector<fcl::Triangle> indices);
	//Mesh(std::vector<CGeoPoint3D>& _vertices, std::vector<Facet>& _indices);
	Mesh(std::vector<K::Point_3>& _vertices, std::vector<Facet>& _indices);

	~Mesh(){}

public:
	std::vector<fcl::Vector3d> vertices;
	std::vector<fcl::Triangle> indices;

	CGeoPoint3D get_min_point() { return AABB_min_pt; }
	CGeoPoint3D get_max_point() { return AABB_max_pt; }
	CGeoPoint3D AABB_min_pt;
	CGeoPoint3D AABB_max_pt;
};

class CFCLObject
{
public:
	CFCLObject();
	~CFCLObject();

	// 读QJson文件专用
	void loadModel(QJsonArray& _meshArray); // QJsonArray放了多个实际为Mesh的QJsonObject
	void creatBVHModel_obj(QJsonArray _meshArray);
	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> creatBVHModel_mesh();
	
	// 读stl文件专用
	void loadModel(const std::string& filename);
	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);

	void creatBVHModel_obj(const std::string& filename);
	void transBVHModel_obj(CRobotMatrix& _trans);
	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> creatBVHModel_mesh(const std::string& filename);

	std::shared_ptr<fcl::CollisionObjectd> getObject() { return p_object; };

	CInfoCollision distanceWithObjet(std::shared_ptr<CFCLObject> _anotherObject);
	CInfoCollision collideWithObjet(std::shared_ptr<CFCLObject> _anotherObject);

	vtkSmartPointer<vtkActor> getVtkRender(vtkRBG _rgb);

	CGeoPoint3D get_min_point();
	CGeoPoint3D get_max_point();

	int  number() { return meshes.size(); }
	Mesh get_mesh(int _id);
	Mesh get_all_mesh();
	CGeoMesh get_all_mesh2();
	cuda::GMesh get_all_mesh_GPU();
	Mesh get_mesh_initial(int _id);

private:
	std::vector<Mesh>     meshes;
	std::shared_ptr<fcl::CollisionObjectd> p_object;
	vtkSmartPointer<vtkActor> actor_stlMesh;
	fcl::Transform3d      trans_realtime;  //实时的变换，meshes中的位置不变，是输入的起始位置，否则在连续的变换中Mesh值存在错误

	CGeoPoint3D AABB_min_pt;
	CGeoPoint3D AABB_max_pt;
};

