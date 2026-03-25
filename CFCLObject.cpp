#include "stdafx.h"
#include "CFCLObject.h"
#include "defines_vtk.h"
#include "defines_cgal.h"

#define FCL_EXPORT
#include <fcl/fcl.h>
#include <fcl/narrowphase/collision.h>
#include <fcl/narrowphase/distance.h>


Mesh::Mesh(std::vector<fcl::Vector3d> vertices, std::vector<fcl::Triangle> indices) {
	this->vertices = vertices;
	this->indices = indices;

	//遍历顶点,只存位置
	int num_pts = vertices.size();
	for (unsigned int i = 0; i < num_pts; i++) {

		fcl::Vector3d vector;
		vector << vertices.at(i).x(), vertices.at(i).y(), vertices.at(i).z();

		if (i == 0)
		{
			AABB_min_pt.SetCoord(vector.x(), vector.y(), vector.z());
			AABB_max_pt.SetCoord(vector.x(), vector.y(), vector.z());
		}
		else
		{
			if (vector.x() > AABB_max_pt.xCoord())
			{
				AABB_max_pt.SetX(vector.x());
			}
			if (vector.y() > AABB_max_pt.yCoord())
			{
				AABB_max_pt.SetY(vector.y());
			}
			if (vector.z() > AABB_max_pt.zCoord())
			{
				AABB_max_pt.SetZ(vector.z());
			}
			if (vector.x() < AABB_min_pt.xCoord())
			{
				AABB_min_pt.SetX(vector.x());
			}
			if (vector.y() < AABB_min_pt.yCoord())
			{
				AABB_min_pt.SetY(vector.y());
			}
			if (vector.z() < AABB_min_pt.zCoord())
			{
				AABB_min_pt.SetZ(vector.z());
			}
		}

	}
}

Mesh::Mesh(std::vector<K::Point_3>& _vertices, std::vector<Facet>& _indices) {

	int num_vtx = _vertices.size();
	for (int i = 0; i < num_vtx; i++)
	{
		K::Point_3 one_pt = _vertices.at(i);
		fcl::Vector3d fcl_pt;
		fcl_pt[0] = one_pt.x();
		fcl_pt[1] = one_pt.y();
		fcl_pt[2] = one_pt.z();
		vertices.push_back(fcl_pt);

		if (i == 0)
		{
			AABB_min_pt.SetCoord(one_pt.x(), one_pt.y(), one_pt.z());
			AABB_max_pt.SetCoord(one_pt.x(), one_pt.y(), one_pt.z());
		}
		else
		{
			if (one_pt.x() > AABB_max_pt.xCoord())
			{
				AABB_max_pt.SetX(one_pt.x());
			}
			if (one_pt.y() > AABB_max_pt.yCoord())
			{
				AABB_max_pt.SetY(one_pt.y());
			}
			if (one_pt.z() > AABB_max_pt.zCoord())
			{
				AABB_max_pt.SetZ(one_pt.z());
			}
			if (one_pt.x() < AABB_min_pt.xCoord())
			{
				AABB_min_pt.SetX(one_pt.x());
			}
			if (one_pt.y() < AABB_min_pt.yCoord())
			{
				AABB_min_pt.SetY(one_pt.y());
			}
			if (one_pt.z() < AABB_min_pt.zCoord())
			{
				AABB_min_pt.SetZ(one_pt.z());
			}
		}
	}

	int num_fac = _indices.size();
	for (int i = 0; i < num_fac; i++)
	{
		Facet one_fs = _indices.at(i);
		fcl::Triangle fcl_fs;
		fcl_fs[0] = one_fs[0];
		fcl_fs[1] = one_fs[1];
		fcl_fs[2] = one_fs[2];
		indices.push_back(fcl_fs);
	}

	////遍历顶点,只存位置
	//int num_pts = vertices.size();
	//for (unsigned int i = 0; i < num_pts; i++) {

	//	fcl::Vector3d vector;
	//	vector << vertices.at(i).x(), vertices.at(i).y(), vertices.at(i).z();

	//	if (i == 0)
	//	{
	//		AABB_min_pt.SetCoord(vector.x(), vector.y(), vector.z());
	//		AABB_max_pt.SetCoord(vector.x(), vector.y(), vector.z());
	//	}
	//	else
	//	{
	//		if (vector.x() > AABB_max_pt.xCoord())
	//		{
	//			AABB_max_pt.SetX(vector.x());
	//		}
	//		if (vector.y() > AABB_max_pt.yCoord())
	//		{
	//			AABB_max_pt.SetY(vector.y());
	//		}
	//		if (vector.z() > AABB_max_pt.zCoord())
	//		{
	//			AABB_max_pt.SetZ(vector.z());
	//		}
	//		if (vector.x() < AABB_min_pt.xCoord())
	//		{
	//			AABB_min_pt.SetX(vector.x());
	//		}
	//		if (vector.y() < AABB_min_pt.yCoord())
	//		{
	//			AABB_min_pt.SetY(vector.y());
	//		}
	//		if (vector.z() < AABB_min_pt.zCoord())
	//		{
	//			AABB_min_pt.SetZ(vector.z());
	//		}
	//	}

	//}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////

CFCLObject::CFCLObject()
{

}

CFCLObject::~CFCLObject()
{

}

void CFCLObject::loadModel(QJsonArray& _meshArray) // QJsonArray放了多个实际为Mesh的QJsonObject
{
	meshes.clear();

	for (int i = 0; i < _meshArray.count(); i++)
	{
		std::vector<fcl::Vector3d> vertices;   vertices.clear();   ///一个mesh中有许多顶点和同样数量的索引、纹理
		std::vector<fcl::Triangle> triangles;  triangles.clear();  //索引

		QJsonValue meshValueChild = _meshArray.at(i);
		// 判断是不是对象类型
		if (meshValueChild.type() == QJsonValue::Object) {
			// 转换成对象类型
			QJsonObject meshObj = meshValueChild.toObject();
			// 得到当前mesh的所有点集合值
			QJsonValue ptsValue = meshObj.value("points");
			if (ptsValue.type() == QJsonValue::Array)
			{
				// 处理点的序列：将值编程array
				QJsonArray ptsArray = ptsValue.toArray();
				for (int j = 0; j < ptsArray.count(); j++)
				{
					// 处理一个点
					QJsonValue oneptVal = ptsArray.at(j);
					if (oneptVal.type() == QJsonValue::Array)
					{
						fcl::Vector3d vector;
						QJsonArray onept = oneptVal.toArray();
						vector << (onept.at(0).toDouble()), (onept.at(1).toDouble()), (onept.at(2).toDouble());
						vertices.push_back(vector); ///把顶点存放的vector

						if (i == 0 && j == 0)
						{
							AABB_min_pt.SetCoord(vector.x(), vector.y(), vector.z());
							AABB_max_pt.SetCoord(vector.x(), vector.y(), vector.z());
						}
						else
						{
							if (vector.x() > AABB_max_pt.xCoord())
							{
								AABB_max_pt.SetX(vector.x());
							}
							if (vector.y() > AABB_max_pt.yCoord())
							{
								AABB_max_pt.SetY(vector.y());
							}
							if (vector.z() > AABB_max_pt.zCoord())
							{
								AABB_max_pt.SetZ(vector.z());
							}
							if (vector.x() < AABB_min_pt.xCoord())
							{
								AABB_min_pt.SetX(vector.x());
							}
							if (vector.y() < AABB_min_pt.yCoord())
							{
								AABB_min_pt.SetY(vector.y());
							}
							if (vector.z() < AABB_min_pt.zCoord())
							{
								AABB_min_pt.SetZ(vector.z());
							}
						}
					}
				}
			}
			QJsonValue triValue = meshObj.value("triangles");
			if (triValue.type() == QJsonValue::Array)
			{
				QJsonArray triArray = triValue.toArray();
				for (int j = 0; j < triArray.count(); j++)
				{
					// 处理一个三角
					QJsonValue onetriVal = triArray.at(j);
					if (onetriVal.type() == QJsonValue::Array)
					{
						QJsonArray onetri = onetriVal.toArray();
						fcl::Triangle triangle(onetri.at(0).toInt(), onetri.at(1).toInt(), onetri.at(2).toInt());
						triangles.push_back(triangle);
					}
				}
			}
		}

		meshes.push_back(Mesh(vertices, triangles));
	}
}


std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> CFCLObject::creatBVHModel_mesh()
{
	//processNode(_meshArray);
	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model(new fcl::BVHModel<fcl::OBBRSSd>());
	mesh_model->beginModel();
	for (unsigned int i = 0; i < meshes.size(); i++) {
		std::vector<fcl::Vector3d> vertices = meshes[i].vertices;
		std::vector<fcl::Triangle> triangles = meshes[i].indices;
		cout << "vertices.size=" << vertices.size() << endl;
		cout << "triangles.size=" << triangles.size() << endl;
		mesh_model->addSubModel(vertices, triangles);
	}
	mesh_model->endModel();
	return mesh_model;
}

void CFCLObject::creatBVHModel_obj(QJsonArray _meshArray)
{
	loadModel(_meshArray);

	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model = this->creatBVHModel_mesh();

	p_object = std::make_shared<fcl::CollisionObjectd>(mesh_model);
}

void CFCLObject::loadModel(const std::string& filename)
{
	Assimp::Importer import;
	const aiScene * scene = import.ReadFile(filename, aiProcess_Triangulate | aiProcess_FlipUVs);
	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
		std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
		return;
	}
	processNode(scene->mRootNode, scene);///开始遍历scene
}

void CFCLObject::processNode(aiNode* node, const aiScene* scene)
{
	// 处理节点所有的网格（如果有的话）
	for (unsigned int i = 0; i < node->mNumMeshes; i++) {
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];    ///一个节点有多个mesh
		meshes.push_back(processMesh(mesh, scene));
	}
	// 接下来对它的子节点重复这一过程
	for (unsigned int i = 0; i < node->mNumChildren; i++) {    ///一个节点有多个子节点
		processNode(node->mChildren[i], scene);
	}
}

Mesh CFCLObject::processMesh(aiMesh* mesh, const aiScene* scene)
{
	std::vector<fcl::Vector3d> vertices;    ///一个mesh中有许多顶点和同样数量的索引、纹理
	std::vector<fcl::Triangle> triangles;   //索引

	//遍历顶点,只存位置
	for (unsigned int i = 0; i < mesh->mNumVertices; i++) {

		fcl::Vector3d vector;
		vector << (mesh->mVertices[i].x),
			(mesh->mVertices[i].y),
			(mesh->mVertices[i].z);
		cout << "Point:" << vector << endl;
		vertices.push_back(vector); ///把顶点存放的vector

		if (i == 0)
		{
			AABB_min_pt.SetCoord(vector.x(), vector.y(), vector.z());
			AABB_max_pt.SetCoord(vector.x(), vector.y(), vector.z());
		}
		else
		{
			if (vector.x() > AABB_max_pt.xCoord())
			{
				AABB_max_pt.SetX(vector.x());
			}
			if (vector.y() > AABB_max_pt.yCoord())
			{
				AABB_max_pt.SetY(vector.y());
			}
			if (vector.z() > AABB_max_pt.zCoord())
			{
				AABB_max_pt.SetZ(vector.z());
			}
			if (vector.x() < AABB_min_pt.xCoord())
			{
				AABB_min_pt.SetX(vector.x());
			}
			if (vector.y() < AABB_min_pt.yCoord())
			{
				AABB_min_pt.SetY(vector.y());
			}
			if (vector.z() < AABB_min_pt.zCoord())
			{
				AABB_min_pt.SetZ(vector.z());
			}
		}

	}
	// 处理索引
	for (unsigned int i = 0; i < mesh->mNumFaces; i++) {  ///索引数量mNumFaces
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j += 3) {
			fcl::Triangle triangle(face.mIndices[j],   face.mIndices[j + 1],   face.mIndices[j + 2]);
			cout << "triangle:" << face.mIndices[j] << face.mIndices[j + 1] << face.mIndices[j + 2] << endl;
			triangles.push_back(triangle);
		}
	}

	//fcl::BVHModel<fcl::OBBRSSd> aaa;
	//std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model(&aaa);
	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model(new fcl::BVHModel<fcl::OBBRSSd>());
	mesh_model->beginModel();
	mesh_model->addSubModel(vertices, triangles);
	mesh_model->endModel();
	p_object = std::make_shared<fcl::CollisionObjectd>(mesh_model);

	//构建mesh并作为返回值
	return Mesh(vertices, triangles);
}

std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> CFCLObject::creatBVHModel_mesh(const std::string& filename)
{
	//loadModel(filename);
	//fcl::BVHModel<fcl::OBBRSSd> aaa;
	//std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model(&aaa);
	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model(new fcl::BVHModel<fcl::OBBRSSd>());
	mesh_model->beginModel();
	for (unsigned int i = 0; i < meshes.size(); i++) {
		std::vector<fcl::Vector3d> vertices = meshes[i].vertices;
		std::vector<fcl::Triangle> triangles = meshes[i].indices;
		cout << "vertices.size=" << vertices.size() << endl;
		cout << "triangles.size=" << triangles.size() << endl;
		mesh_model->addSubModel(vertices, triangles);
	}
	mesh_model->endModel();
	return mesh_model;
}

void CFCLObject::creatBVHModel_obj(const std::string& filename)
{
	loadModel(filename);

	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model = this->creatBVHModel_mesh(filename);
	
	p_object = std::make_shared<fcl::CollisionObjectd>(mesh_model);

	//CGeoPoint3D aa = get_min_point();
}

void CFCLObject::transBVHModel_obj(CRobotMatrix& _trans)
{
	fcl::Matrix3d rotation{
		{_trans.GetRobotMatrixVecX().x(), _trans.GetRobotMatrixVecY().x(), _trans.GetRobotMatrixVecZ().x()},
		{_trans.GetRobotMatrixVecX().y(), _trans.GetRobotMatrixVecY().y(), _trans.GetRobotMatrixVecZ().y()},
		{_trans.GetRobotMatrixVecX().z(), _trans.GetRobotMatrixVecY().z(), _trans.GetRobotMatrixVecZ().z()},
	};

	// 旋转矩阵（单位矩阵）
	fcl::Vector3d translation(_trans.GetRobotMatrixPos().xCoord(), _trans.GetRobotMatrixPos().yCoord(), _trans.GetRobotMatrixPos().zCoord());// 平移向量
	
	// 设置变换
	//fcl::Transform3d t3;
	//t3.linear() = rotation;
	//t3.translation() = translation;
	//p_object->setTransform(t3);

	//for (int i = 0;i < meshes.size(); i++)
	//{
	//	for (int j = 0; j < meshes[i].vertices.size(); j++)
	//	{
	//		meshes[i].vertices[j] = t3 *meshes[i].vertices[j];
	//	}
	//}

	trans_realtime.linear() = rotation;
	trans_realtime.translation() = translation;
	p_object->setTransform(trans_realtime);
}

CInfoCollision CFCLObject::distanceWithObjet(std::shared_ptr<CFCLObject> _anotherObject)
{
	CInfoCollision res_info;

	/// 进行碰撞检测
	fcl::CollisionRequestd request;
	fcl::CollisionResultd result;
	fcl::collide(&(*p_object), &(*_anotherObject->getObject()), request, result);

	/// 输出碰撞结果
	if (result.isCollision()) {
		cout << "Collision detected!" << endl;
	}
	else {
		cout << "No collision detected." << endl;
	}

	///距离检测
	fcl::DistanceRequestd requestd;
	requestd.enable_nearest_points = true;
	requestd.enable_signed_distance = true;

	fcl::DistanceResultd resultd;
	fcl::distance(&(*p_object), &(*_anotherObject->getObject()), requestd, resultd);

	res_info.m_distance  = resultd.min_distance;
	fcl::Vector3d p0 = resultd.nearest_points[0];
	fcl::Vector3d p1 = resultd.nearest_points[1];
	res_info.m_thisPoint.SetCoord(p0.x(), p0.y(), p0.z());
	res_info.m_thatPoint.SetCoord(p1.x(), p1.y(), p1.z());

	return res_info;
}

CInfoCollision CFCLObject::collideWithObjet(std::shared_ptr<CFCLObject> _anotherObject)
{
	CInfoCollision res_info;

	/// 进行碰撞检测
	fcl::CollisionRequestd request;
	fcl::CollisionResultd result;
	fcl::collide(&(*p_object), &(*_anotherObject->getObject()), request, result);

	/// 输出碰撞结果
	if (result.isCollision()) {
		res_info.m_state = 2;
		cout << "Collision detected!" << endl;
	}
	else {
		res_info.m_state = 0;
		cout << "No collision detected." << endl;
	}

	///距离检测
	//fcl::DistanceRequestd requestd;
	//fcl::DistanceResultd resultd;
	//fcl::distance(&(*p_object), &(*_anotherObject->getObject()), requestd, resultd);

	//res_info.m_distance = resultd.min_distance;
	//fcl::Vector3d p0 = resultd.nearest_points[0];
	//fcl::Vector3d p1 = resultd.nearest_points[1];
	//res_info.m_thisPoint.SetCoord(p0.x(), p0.y(), p0.z());
	//res_info.m_thatPoint.SetCoord(p1.x(), p1.y(), p1.z());

	return res_info;
}

vtkSmartPointer<vtkActor> CFCLObject::getVtkRender(vtkRBG _rgb)
{
	std::vector<fcl::Vector3d> all_vertices;
	std::vector<fcl::Triangle> all_triangles;
	int all_triangles_num = 0;

	for (unsigned int i = 0; i < meshes.size(); i++) 
	{
		std::vector<fcl::Vector3d> vertices  = meshes[i].vertices;
		std::vector<fcl::Triangle> triangles = meshes[i].indices;

		for (int j=0; j < vertices.size(); j++)
		{
			all_vertices.push_back(vertices[j]);
		}

		all_triangles_num += meshes[i].indices.size();

		for (int k = 0; k < triangles.size(); k++)
		{
			all_triangles.push_back(triangles[k]);
		}
	}

	actor_stlMesh = vtkActor::New();

	vtkSmartPointer<vtkPoints>			  all_points    = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  stl_cell  = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colors     = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colors->SetNumberOfComponents(3);
	//unsigned char red[3] = { 255, 255, 255 };

	//// step1:先把所有的放入点的集合中
	int num_vert = all_vertices.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_vert);
	for (int i = 0; i < num_vert; i++)
	{
		all_points->SetPoint(i, all_vertices[i].x(), all_vertices[i].y(), all_vertices[i].z()); // 将坐标存储进点类中
	}

	//// step2:再把line作为数据单元放到cell的集合中
	//for (int i = 0; i < all_triangles_num; i++)
	//{
	//	vtkSmartPointer<vtkTriangleStrip> triangleStrip = vtkSmartPointer<vtkTriangleStrip>::New();
	//	triangleStrip->GetPointIds()->SetNumberOfIds(3);
	//	triangleStrip->GetPointIds()->SetId(0, i * 3);
	//	triangleStrip->GetPointIds()->SetId(1, i * 3 + 1);
	//	triangleStrip->GetPointIds()->SetId(2, i * 3 + 2);
	//	stl_cell->InsertNextCell(triangleStrip);
	//}
	
	//// step2:再把line作为数据单元放到cell的集合中
	stl_cell->SetNumberOfCells(all_triangles.size());
	for (int i = 0; i < all_triangles.size(); i++)
	{
		int id1 = all_triangles[i][0];
		int id2 = all_triangles[i][1];
		int id3 = all_triangles[i][2];
		vtkSmartPointer<vtkTriangleStrip> triangleStrip = vtkSmartPointer<vtkTriangleStrip>::New();
		triangleStrip->GetPointIds()->SetNumberOfIds(3);
		triangleStrip->GetPointIds()->SetId(0, id1);
		triangleStrip->GetPointIds()->SetId(1, id2);
		triangleStrip->GetPointIds()->SetId(2, id3);
		stl_cell->InsertNextCell(triangleStrip);
	}

	//创建vtkPolyData
	vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
	polydata->SetPoints(all_points);//指定数据集的几何结构
	polydata->SetStrips(stl_cell);
	//colors->InsertNextTypedTuple(red);

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(polydata);

	actor_stlMesh->GetProperty()->SetColor(_rgb.R, _rgb.G, _rgb.B);
	actor_stlMesh->GetProperty()->SetPointSize(5);
	actor_stlMesh->SetMapper(mapper);

	return actor_stlMesh;
}

CGeoPoint3D CFCLObject::get_min_point()
{
	p_object->computeAABB();
	fcl::AABBd aabbBox = p_object->getAABB();
	fcl::Vector3d pv3 = aabbBox.min_;
	AABB_min_pt.SetCoord(pv3.x(), pv3.y(), pv3.z());
	return AABB_min_pt;
}

CGeoPoint3D CFCLObject::get_max_point()
{
	p_object->computeAABB();
	fcl::AABBd aabbBox = p_object->getAABB();
	fcl::Vector3d pv3 = aabbBox.max_;
	AABB_max_pt.SetCoord(pv3.x(), pv3.y(), pv3.z());
	return AABB_max_pt;
}

Mesh CFCLObject::get_mesh(int _id) 
{ 
	Mesh res_m = meshes[_id];

	for (int j = 0; j < res_m.vertices.size(); j++)
	{
		res_m.vertices[j] = trans_realtime * res_m.vertices[j];
	}

	return res_m;
}

Mesh CFCLObject::get_all_mesh()
{
	Mesh res_m;

	int num = meshes.size();
	for (int i = 0; i < num; i++)
	{
		Mesh res_i = meshes[i];

		for (int j = 0; j < res_i.vertices.size(); j++)
		{
			//res_m.vertices.push_back(trans_realtime* res_i.vertices[j]); 
			res_m.vertices.push_back(res_i.vertices[j]);
		}

		for (int j = 0; j < res_i.indices.size(); j++)
		{
			res_m.indices.push_back(res_i.indices[j]);
		}
	}

	return res_m;
}

CGeoMesh CFCLObject::get_all_mesh2()
{
	CGeoMesh res_m;

	int num = meshes.size();
	for (int i = 0; i < num; i++)
	{
		Mesh res_i = meshes[i];

		res_m.push_back(res_i.vertices, res_i.indices);
	}

	return res_m;
}

cuda::GMesh CFCLObject::get_all_mesh_GPU()
{
	CGeoMesh meshes = get_all_mesh2();
	int numP = meshes.size_points();
	int numT = meshes.size_triangles();

	cuda::GMesh res_mesh(numP, numT);
	res_mesh.box.AA.set(meshes.get_min_point().xCoord(), meshes.get_min_point().yCoord(), meshes.get_min_point().zCoord());
	res_mesh.box.BB.set(meshes.get_max_point().xCoord(), meshes.get_max_point().yCoord(), meshes.get_max_point().zCoord());

	std::vector<CGeoPoint3D> pts = meshes.get_points();
	std::vector<faceIndex>  tris = meshes.get_triangles();

	for (int i = 0; i < numP; i++)
	{
		res_mesh.p[i].x = pts.at(i).xCoord();
		res_mesh.p[i].y = pts.at(i).yCoord();
		res_mesh.p[i].z = pts.at(i).zCoord();
	}

	for (int i = 0; i < numT; i++)
	{
		res_mesh.t[i].p1 = tris.at(i).index[0];
		res_mesh.t[i].p2 = tris.at(i).index[1];
		res_mesh.t[i].p3 = tris.at(i).index[2];
	}

	return res_mesh;
}

Mesh CFCLObject::get_mesh_initial(int _id)
{
	return meshes[_id];
}

//fcl::CollisionObjectf* CFCLObject::createPointCloudCollisionObject(const pcl::PointCloud<pcl::PointXYZ>::Ptr pointcloud_ptr, const octomap::point3d& origin_3d)
//{
//	// octomap octree settings
//	const double resolution = 0.01;
//	const double prob_hit = 0.9;
//	const double prob_miss = 0.1;
//	const double clamping_thres_min = 0.12;
//	const double clamping_thres_max = 0.98;
//
//	std::shared_ptr<octomap::OcTree> octomap_octree = std::make_shared<octomap::OcTree>(resolution);
//	octomap_octree->setProbHit(prob_hit);
//	octomap_octree->setProbMiss(prob_miss);
//	octomap_octree->setClampingThresMin(clamping_thres_min);
//	octomap_octree->setClampingThresMax(clamping_thres_max);
//
//	octomap::KeySet free_cells;
//	octomap::KeySet occupied_cells;
//
//#if defined(_OPENMP)
//#pragma omp parallel
//#endif
//	{
//#if defined(_OPENMP)
//		auto thread_id = omp_get_thread_num();
//		auto thread_num = omp_get_num_threads();
//#else
//		int thread_id = 0;
//		int thread_num = 1;
//#endif
//		int start_idx = static_cast<int>(pointcloud_ptr->size() / thread_num) * thread_id;
//		int end_idx = static_cast<int>(pointcloud_ptr->size() / thread_num) * (thread_id + 1);
//		if (thread_id == thread_num - 1)
//		{
//			end_idx = pointcloud_ptr->size();
//		}
//
//		octomap::KeySet local_free_cells;
//		octomap::KeySet local_occupied_cells;
//
//		for (auto i = start_idx; i < end_idx; i++)
//		{
//			octomap::point3d point((*pointcloud_ptr)[i].x, (*pointcloud_ptr)[i].y, (*pointcloud_ptr)[i].z);
//			octomap::KeyRay key_ray;
//			if (octomap_octree->computeRayKeys(origin_3d, point, key_ray))
//			{
//				local_free_cells.insert(key_ray.begin(), key_ray.end());
//			}
//
//			octomap::OcTreeKey tree_key;
//			if (octomap_octree->coordToKeyChecked(point, tree_key))
//			{
//				local_occupied_cells.insert(tree_key);
//			}
//		}
//
//#if defined(_OPENMP)
//#pragma omp critical
//#endif
//		{
//			free_cells.insert(local_free_cells.begin(), local_free_cells.end());
//			occupied_cells.insert(local_occupied_cells.begin(), local_occupied_cells.end());
//		}
//	}
//
//	// free cells only if not occupied in this cloud
//	for (auto it = free_cells.begin(); it != free_cells.end(); ++it)
//	{
//		if (occupied_cells.find(*it) == occupied_cells.end())
//		{
//			octomap_octree->updateNode(*it, false);
//		}
//	}
//
//	// occupied cells
//	for (auto it = occupied_cells.begin(); it != occupied_cells.end(); ++it)
//	{
//		octomap_octree->updateNode(*it, true);
//	}
//
//	auto fcl_octree = std::make_shared<fcl::OcTree<float>>(octomap_octree);
//	std::shared_ptr<fcl::CollisionGeometryf> fcl_geometry = fcl_octree;
//	return new fcl::CollisionObjectf(fcl_geometry);
//}
