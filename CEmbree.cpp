#include "stdafx.h"
#include "CEmbree.h"
#include <omp.h>

// 添加这两个头文件，用于弹窗和异常处理
#include <QMessageBox>
#include <stdexcept>


/*CEmbree::CEmbree()
{

	// 初始化 Embree 设备
	device = rtcNewDevice(nullptr);
	if (!device) {
		std::cerr << "Error: Unable to create Embree device." << std::endl;
	}

	// 创建场景
	scene = rtcNewScene(device);

	// 创建几何体
	geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);

	//rayHit.ray.org_x = 0.0f;
	//rayHit.ray.org_y = 0.0f;
	//rayHit.ray.org_z = 0.0f;

	//rayHit.ray.dir_x = 0.0f;
	//rayHit.ray.dir_y = 0.0f;
	//rayHit.ray.dir_z = 1.0f;

	//rayHit.ray.tnear = 0.0f;
	//rayHit.ray.tfar = FLT_MAX;
	//rayHit.ray.mask = -1;
	//rayHit.ray.flags = 0;
	//rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
	//rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;
}*//////////////////////2026


CEmbree::CEmbree()
{
	try
	{
		device = rtcNewDevice("verbose=1");
		if (!device) {
			throw std::runtime_error("Embree Device 创建失败(返回空)！\n可能原因：\n1. 缺少 tbbmalloc.dll 或 tbb12.dll\n2. DLL 版本不匹配");
		}

		scene = rtcNewScene(device);
		if (!scene) {
			throw std::runtime_error("Embree Scene 创建失败！");
		}

		geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);
	}
	catch (const std::exception& e)
	{
		QString errorMsg = QString::fromLocal8Bit(e.what());
		QMessageBox::critical(nullptr, "Embree 初始化崩溃", errorMsg);
		device = nullptr;
		scene = nullptr;
		geom = nullptr;
		return;
	}
	catch (...)
	{
		QMessageBox::critical(nullptr, "致命错误", "Embree 初始化发生未知异常！");
		device = nullptr;
		scene = nullptr;
		return;
	}

} //2026修改解决闪退

CEmbree::~CEmbree()
{
	// 清理资源
	rtcReleaseScene(scene);
	rtcReleaseDevice(device);
}

void CEmbree::GPU_construct_dexel_2D(int _id, CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
	switch (_id)
	{
	case 0:
		GPU_construct_dexel_yz(origin_mesh, _minPt, _dex2D);
		break;
	case 1:
		GPU_construct_dexel_zx(origin_mesh, _minPt, _dex2D);
		break;
	case 2:
		GPU_construct_dexel_xy(origin_mesh, _minPt, _dex2D);
		break;
	default:
		break;
	}
}

void CEmbree::GPU_construct_dexel_xy(CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{

}

void CEmbree::GPU_construct_dexel_yz(CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{

}

void CEmbree::GPU_construct_dexel_zx(CGeoMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{

}

void CEmbree::set_mesh(Mesh& origin_mesh)
{
	// 定义顶点数据
	int num_v = origin_mesh.vertices.size();
	vertices = new Vertex3d[num_v];
	for (int i = 0; i < num_v; i++)
	{
		vertices[i].x = origin_mesh.vertices.at(i).x();
		vertices[i].y = origin_mesh.vertices.at(i).y();
		vertices[i].z = origin_mesh.vertices.at(i).z();
	}

	// 设置顶点缓冲区
	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
	vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
	memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));

	// 定义三角形索引数据
	int num_t = origin_mesh.indices.size();
	triangles = new Triangle[num_t];
	for (int i = 0; i < num_t; i++)
	{
		triangles[i].v0 = origin_mesh.indices.at(i)[0];
		triangles[i].v1 = origin_mesh.indices.at(i)[1];
		triangles[i].v2 = origin_mesh.indices.at(i)[2];
	}

	// 设置索引缓冲区
	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
	indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
	memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));

	// 提交几何体
	rtcCommitGeometry(geom);

	// 将几何体添加到场景中
	rtcAttachGeometry(scene, geom);
	rtcReleaseGeometry(geom);

	// 提交场景
	rtcCommitScene(scene);

	// 初始化交点上下文
	rtcInitIntersectArguments(&context);
}

void CEmbree::set_mesh(CDelaunayMesh& origin_mesh)
{
	// 定义顶点数据
	int num_v = origin_mesh.get_all_vertexes().size();
	vertices = new Vertex3d[num_v];
	for (int i = 0; i < num_v; i++)
	{
		vertices[i].x = origin_mesh.get_all_vertexes().at(i).x;
		vertices[i].y = origin_mesh.get_all_vertexes().at(i).y;
		vertices[i].z = origin_mesh.get_all_vertexes().at(i).z;
	}

	// 设置顶点缓冲区
	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
	vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
	memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));

	// 定义三角形索引数据
	int num_t = origin_mesh.get_all_indexes().size();
	triangles = new Triangle[num_t];
	for (int i = 0; i < num_t; i++)
	{
		triangles[i].v0 = origin_mesh.get_all_indexes().at(i).p1;
		triangles[i].v1 = origin_mesh.get_all_indexes().at(i).p2;
		triangles[i].v2 = origin_mesh.get_all_indexes().at(i).p3;
	}

	// 设置索引缓冲区
	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
	indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
	memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));

	// 提交几何体
	rtcCommitGeometry(geom);

	// 将几何体添加到场景中
	rtcAttachGeometry(scene, geom);
	rtcReleaseGeometry(geom);

	// 提交场景
	rtcCommitScene(scene);

	// 初始化交点上下文
	rtcInitIntersectArguments(&context);
}

void CEmbree::construct_2D_dexel(int _id, Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
	switch (_id)
	{
	case 0:
		construct_2D_dexel_yz(origin_mesh,  _minPt,  _dex2D);
		break;
	case 1:
		construct_2D_dexel_zx(origin_mesh,  _minPt, _dex2D);
		break;
	case 2:
		construct_2D_dexel_xy(origin_mesh,  _minPt, _dex2D);
		break;
	default:
		break;
	}
}

void CEmbree::construct_2D_dexel(int _id, CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
	switch (_id)
	{
	case 0:
		construct_2D_dexel_yz(origin_mesh, _minPt, _dex2D);
		break;
	case 1:
		construct_2D_dexel_zx(origin_mesh, _minPt, _dex2D);
		break;
	case 2:
		construct_2D_dexel_xy(origin_mesh, _minPt, _dex2D);
		break;
	default:
		break;
	}
}

void CEmbree::shot_mesh_xy(double _x, double _y, double _z, std::vector<double>& output_z)
{
	static int counter = 0;
	static float center_x = _x;
	static float center_y = _y;

	struct RTCRayHit rayHit;
	rayHit.ray.dir_x = 0.0f;
	rayHit.ray.dir_y = 0.0f;
	rayHit.ray.dir_z = 1.0f;
	rayHit.ray.org_x = (float)(_x);
	rayHit.ray.org_y = (float)(_y);
	rayHit.ray.org_z = (float)(_z);

	rayHit.ray.tnear = 0.0f;
	rayHit.ray.tfar = FLT_MAX;
	rayHit.ray.mask = -1;
	rayHit.ray.flags = 0;

	rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
	rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;

	//rtcIntersect1(scene, &rayHit, &context);
	rtcIntersect1(scene, &rayHit, &context);

	float this_x = 0;

	float this_y = 0;

	static float this_z = 0;

	if (rayHit.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
		//std::cout << "发生碰撞: 几何体ID = " << rayHit.hit.geomID << ", primID = " << rayHit.hit.primID << std::endl;
		//std::cout << "碰撞位置：";
		float t = rayHit.ray.tfar;
		counter = 0;

		if (t > ERR_ACCURATE)
		{
			this_x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
			this_y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
			this_z = rayHit.ray.org_z + t * rayHit.ray.dir_z;
			output_z.push_back((double)this_z);

			shot_mesh_xy(this_x, this_y, this_z, output_z);
		}
		else
		{
			t = ERR_ACCURATE;
			this_x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
			this_y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
			this_z = rayHit.ray.org_z + t * rayHit.ray.dir_z;

			shot_mesh_xy(this_x, this_y, this_z, output_z);
		}
	}
	//else
	//{
	//	counter++;

	//	while (counter < 36) 
	//	{
	//		ArchimedeanSpiral(counter, center_x, center_y, this_x, this_y);
	//		shot_mesh_xy(this_x, this_y, this_z, output_z);
	//	}
	//}
}

void CEmbree::shot_mesh_yz(double _x, double _y, double _z, std::vector<double>& output_x)
{
	static int counter = 0;
	static float center_z = _z;
	static float center_y = _y;

	struct RTCRayHit rayHit;
	rayHit.ray.dir_x = 1.0f;
	rayHit.ray.dir_y = 0.0f;
	rayHit.ray.dir_z = 0.0f;
	rayHit.ray.org_x = (float)(_x);
	rayHit.ray.org_y = (float)(_y);
	rayHit.ray.org_z = (float)(_z);

	rayHit.ray.tnear = 0.0f;
	rayHit.ray.tfar = FLT_MAX;
	rayHit.ray.mask = -1;
	rayHit.ray.flags = 0;

	rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
	rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;

	//rtcIntersect1(scene, &rayHit, &context);
	rtcIntersect1(scene, &rayHit, &context);

	static float this_x = 0;
	int a = 0;
	float this_y = 0;
	int b = 0;
	float this_z = 0;
	int c = 0;

	if (rayHit.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
		//std::cout << "发生碰撞: 几何体ID = " << rayHit.hit.geomID << ", primID = " << rayHit.hit.primID << std::endl;
		//std::cout << "碰撞位置：";
		float t = rayHit.ray.tfar;
		counter = 0;

		if (t > ERR_ACCURATE)
		{
			this_x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
			this_y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
			this_z = rayHit.ray.org_z + t * rayHit.ray.dir_z;
			output_x.push_back((double)this_x);

			shot_mesh_yz(this_x, this_y, this_z, output_x);
		}
		else
		{
			t = ERR_ACCURATE;
			this_x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
			this_y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
			this_z = rayHit.ray.org_z + t * rayHit.ray.dir_z;

			shot_mesh_yz(this_x, this_y, this_z, output_x);
		}
	}
	//else
	//{
	//	counter++;

	//	while (counter < 36)
	//	{
	//		ArchimedeanSpiral(counter, center_y, center_z, this_y, this_z);
	//		shot_mesh_yz(this_x, this_y, this_z, output_x);
	//	}
	//}
}

void CEmbree::shot_mesh_zx(double _x, double _y, double _z, std::vector<double>& output_y)
{
	//if (output_y.size() > 10)
	//{
	//	int a = 0;
	//}

	static int counter = 0;
	static float center_z = _z;
	static float center_x = _x;

	struct RTCRayHit rayHit;
	rayHit.ray.dir_x = 0.0f;
	rayHit.ray.dir_y = 1.0f;
	rayHit.ray.dir_z = 0.0f;
	rayHit.ray.org_x = (float)(_x);
	rayHit.ray.org_y = (float)(_y);
	rayHit.ray.org_z = (float)(_z);

	rayHit.ray.tnear = 0.0f;
	rayHit.ray.tfar = FLT_MAX;
	rayHit.ray.mask = -1;
	rayHit.ray.flags = 0;

	rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
	rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;

	//rtcIntersect1(scene, &rayHit, &context);
	rtcIntersect1(scene, &rayHit, & context);

	float this_x = 0;

	float this_y = 0;

	float this_z = 0;

	if (rayHit.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
		//std::cout << "发生碰撞: 几何体ID = " << rayHit.hit.geomID << ", primID = " << rayHit.hit.primID << std::endl;
		//std::cout << "碰撞位置：";
		float t = rayHit.ray.tfar;
		counter++;

		if (t > ERR_ACCURATE)
		{
			this_x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
			this_y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
			this_z = rayHit.ray.org_z + t * rayHit.ray.dir_z;
			output_y.push_back((double)this_y);

			shot_mesh_zx(this_x, this_y, this_z, output_y);
		}
		else
		{
			t = ERR_ACCURATE;
			this_x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
			this_y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
			this_z = rayHit.ray.org_z + t * rayHit.ray.dir_z;

			shot_mesh_zx(this_x, this_y, this_z, output_y);
		}
	}
	//else
	//{
	//	output_y.clear();
	//}
	//else
	//{
	//	counter++;

	//	while (counter < 36)
	//	{
	//		ArchimedeanSpiral(counter, center_z, center_x, this_z, this_x);
	//		shot_mesh_zx(this_x, this_y, this_z, output_y);
	//	}
	//}
}

void CEmbree::ArchimedeanSpiral(int _counter, float in_center1, float in_center2, float& out_axis1, float& out_axis2)
{
	radiusSpeed = 0.0001;
	rotSpeed = 30;

	float angle  = (float)_counter * rotSpeed;
	float angle2 = angle * PI / 180.0;
	float radius = radiusSpeed* angle;
	out_axis1 = in_center1 + radius * cos(angle2);
	out_axis2 = in_center2 + radius * sin(angle2);
}

void CEmbree::construct_2D_dexel_xy(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
	//RTCGeometry geom;

	//// 创建几何体
	//geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);

	//Vertex3d* vertices;
	//Vertex3d* vertexBuffer;
	//Triangle* triangles;
	//Triangle* indexBuffer;
	//struct RTCIntersectArguments context_xy;


	//// 定义顶点数据
	//int num_v = origin_mesh.vertices.size();
	//vertices = new Vertex3d[num_v];
	//for (int i = 0; i < num_v; i++)
	//{
	//	vertices[i].x = origin_mesh.vertices.at(i).x();
	//	vertices[i].y = origin_mesh.vertices.at(i).y();
	//	vertices[i].z = origin_mesh.vertices.at(i).z();
	//}

	//// 设置顶点缓冲区
	//rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
	//vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
	//memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));

	//// 定义三角形索引数据
	//int num_t = origin_mesh.indices.size();
	//triangles = new Triangle[num_t];
	//for (int i = 0; i < num_t; i++)
	//{
	//	triangles[i].v0 = origin_mesh.indices.at(i)[0];
	//	triangles[i].v1 = origin_mesh.indices.at(i)[1];
	//	triangles[i].v2 = origin_mesh.indices.at(i)[2];
	//}

	//// 设置索引缓冲区
	//rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
	//indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
	//memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));

	//// 提交几何体
	//rtcCommitGeometry(geom);

	//// 将几何体添加到场景中
	//rtcAttachGeometry(scene, geom);
	//rtcReleaseGeometry(geom);

	//// 提交场景
	//rtcCommitScene(scene);

	//// 初始化交点上下文
	//rtcInitIntersectArguments(&context_xy);

	//delete[] vertices;
	//free(vertexBuffer);
	//delete[] triangles;
	//free(indexBuffer);

#pragma omp parallel for
	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
	{
		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
		{
			CDexel one_dex;
			one_dex.init_dexel_value(i, j);

			double _x = (float)(_dex2D.get_interval() * (double)i);
			double _y = (float)(_dex2D.get_interval() * (double)j);
			double _z = (float)(_minPt.zCoord() - 0.1);

			std::vector<double> z_buffer;

			shot_mesh_xy(_x, _y, _z, z_buffer);

			int num_z_buffer = z_buffer.size();
			if (num_z_buffer != 0 && num_z_buffer % 2 == 0)
			{
				int num_time = num_z_buffer / 2;
				for (int k = 0; k < num_time; k++)
				{
					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
				}

				_dex2D.set_dexel(i, j, one_dex);
			}
			else if (num_z_buffer % 2 != 0)
			{
				int aaa = 0;
			}
		}
	}
}

void CEmbree::construct_2D_dexel_yz(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
	//RTCGeometry geom;

	//// 创建几何体
	//geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);

	//Vertex3d* vertices;
	//Vertex3d* vertexBuffer;
	//Triangle* triangles;
	//Triangle* indexBuffer;
	//struct RTCIntersectArguments context_yz;

	//// 定义顶点数据
	//int num_v = origin_mesh.vertices.size();
	//vertices = new Vertex3d[num_v];
	////#pragma omp parallel for
	//for (int i = 0; i < num_v; i++)
	//{
	//	vertices[i].x = origin_mesh.vertices.at(i).x();
	//	vertices[i].y = origin_mesh.vertices.at(i).y();
	//	vertices[i].z = origin_mesh.vertices.at(i).z();
	//}

	//// 设置顶点缓冲区
	//rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
	//vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
	//memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));

	//// 定义三角形索引数据
	//int num_t = origin_mesh.indices.size();
	//triangles = new Triangle[num_t];
	////#pragma omp parallel for
	//for (int i = 0; i < num_t; i++)
	//{
	//	triangles[i].v0 = origin_mesh.indices.at(i)[0];
	//	triangles[i].v1 = origin_mesh.indices.at(i)[1];
	//	triangles[i].v2 = origin_mesh.indices.at(i)[2];
	//}

	//// 设置索引缓冲区
	//rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
	//indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
	//memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));

	//// 提交几何体
	//rtcCommitGeometry(geom);

	//// 将几何体添加到场景中
	//rtcAttachGeometry(scene, geom);
	//rtcReleaseGeometry(geom);

	//// 提交场景
	//rtcCommitScene(scene);

	//// 初始化交点上下文
	//rtcInitIntersectArguments(&context_yz);

	//delete[] vertices;
	//free(vertexBuffer);
	////delete[] triangles;
	//free(indexBuffer);

#pragma omp parallel for
	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
	{
		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
		{
			CDexel one_dex;
			one_dex.init_dexel_value(i, j);

			double _x = (float)(_minPt.xCoord() - 0.1);
			double _y = (float)(_dex2D.get_interval() * (double)i);
			double _z = (float)(_dex2D.get_interval() * (double)j);

			std::vector<double> z_buffer;

			shot_mesh_yz( _x, _y, _z, z_buffer);

			int num_z_buffer = z_buffer.size();
			if (num_z_buffer != 0 && num_z_buffer % 2 == 0)
			{
				int num_time = num_z_buffer / 2;
				for (int k = 0; k < num_time; k++)
				{
					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
				}

				_dex2D.set_dexel(i, j, one_dex);
			}
			else if (num_z_buffer % 2 != 0)
			{
				int aaa = 0;
			}
		}
	}
}

void CEmbree::construct_2D_dexel_zx(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
	//RTCGeometry geom;

	//// 创建几何体
	//geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);

	//Vertex3d* vertices;
	//Vertex3d* vertexBuffer;
	//Triangle* triangles;
	//Triangle* indexBuffer;
	////struct RTCIntersectArguments context_zx;

	//// 定义顶点数据
	//int num_v = origin_mesh.vertices.size();
	//vertices = new Vertex3d[num_v];
	////#pragma omp parallel for
	//for (int i = 0; i < num_v; i++)
	//{
	//	vertices[i].x = origin_mesh.vertices.at(i).x();
	//	vertices[i].y = origin_mesh.vertices.at(i).y();
	//	vertices[i].z = origin_mesh.vertices.at(i).z();
	//}

	//// 设置顶点缓冲区
	//rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
	//vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
	//memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));

	//// 定义三角形索引数据
	//int num_t = origin_mesh.indices.size();
	//triangles = new Triangle[num_t];
	////#pragma omp parallel for
	//for (int i = 0; i < num_t; i++)
	//{
	//	triangles[i].v0 = origin_mesh.indices.at(i)[0];
	//	triangles[i].v1 = origin_mesh.indices.at(i)[1];
	//	triangles[i].v2 = origin_mesh.indices.at(i)[2];
	//}

	//// 设置索引缓冲区
	//rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
	//indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
	//memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));

	//// 提交几何体
	//rtcCommitGeometry(geom);

	//// 将几何体添加到场景中
	//rtcAttachGeometry(scene, geom);
	//rtcReleaseGeometry(geom);

	//// 提交场景
	//rtcCommitScene(scene);

	//// 初始化交点上下文
	//rtcInitIntersectArguments(&context_zx);

	//delete[] vertices;
	//free(vertexBuffer);
	////delete[] triangles;
	//free(indexBuffer);

#pragma omp parallel for
	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
	{
		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
		{
			CDexel one_dex;
			one_dex.init_dexel_value(i, j);

			double _x = (float)(_dex2D.get_interval() * (double)j);
			double _y = (float)(_minPt.yCoord() - 0.1);
			double _z = (float)(_dex2D.get_interval() * (double)i);

			std::vector<double> z_buffer;

			shot_mesh_zx( _x, _y, _z, z_buffer);

			int num_z_buffer = z_buffer.size();
			if (num_z_buffer != 0 && num_z_buffer % 2 == 0)
			{
				int num_time = num_z_buffer / 2;
				for (int k = 0; k < num_time; k++)
				{
					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
				}

				_dex2D.set_dexel(i, j, one_dex);
			}
			else if (num_z_buffer % 2 != 0)
			{
				int aaa = 0;
			}
		}
	}
}

void CEmbree::construct_2D_dexel_xy(CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
#pragma omp parallel for
	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
	{
#pragma omp parallel for
		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
		{
			CDexel one_dex;
			one_dex.init_dexel_value(i, j);

			double _x = (float)(_dex2D.get_interval() * (double)i);
			double _y = (float)(_dex2D.get_interval() * (double)j);
			double _z = (float)(_minPt.zCoord() - 0.1);

			std::vector<double> z_buffer;

			shot_mesh_xy(_x, _y, _z, z_buffer);

			int num_z_buffer = z_buffer.size();
			if (num_z_buffer != 0 && num_z_buffer % 2 == 0)
			{
				int num_time = num_z_buffer / 2;
				for (int k = 0; k < num_time; k++)
				{
					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
				}

				_dex2D.set_dexel(i, j, one_dex);
			}
			else if (num_z_buffer % 2 != 0)
			{
				int aaa = 0;
			}
		}
	}
}

void CEmbree::construct_2D_dexel_yz(CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
#pragma omp parallel for
	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
	{
#pragma omp parallel for
		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
		{
			CDexel one_dex;
			one_dex.init_dexel_value(i, j);

			double _x = (float)(_minPt.xCoord() - 0.1);
			double _y = (float)(_dex2D.get_interval() * (double)i);
			double _z = (float)(_dex2D.get_interval() * (double)j);

			std::vector<double> z_buffer;

			shot_mesh_yz(_x, _y, _z, z_buffer);

			int num_z_buffer = z_buffer.size();
			if (num_z_buffer != 0 && num_z_buffer % 2 == 0)
			{
				int num_time = num_z_buffer / 2;
				for (int k = 0; k < num_time; k++)
				{
					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
				}

				_dex2D.set_dexel(i, j, one_dex);
			}
			else if (num_z_buffer % 2 != 0)
			{
				int aaa = 0;
			}
		}
	}
}

void CEmbree::construct_2D_dexel_zx(CDelaunayMesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
{
#pragma omp parallel for
	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
	{
#pragma omp parallel for
		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
		{
			CDexel one_dex;
			one_dex.init_dexel_value(i, j);

			double _x = (float)(_dex2D.get_interval() * (double)j);
			double _y = (float)(_minPt.yCoord() - 0.1);
			double _z = (float)(_dex2D.get_interval() * (double)i);

			std::vector<double> z_buffer;

			shot_mesh_zx(_x, _y, _z, z_buffer);

			int num_z_buffer = z_buffer.size();
			if (num_z_buffer != 0 && num_z_buffer % 2 == 0)
			{
				int num_time = num_z_buffer / 2;
				for (int k = 0; k < num_time; k++)
				{
					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
				}

				_dex2D.set_dexel(i, j, one_dex);
			}
			else if (num_z_buffer % 2 != 0)
			{
				int aaa = 0;
			}
		}
	}
}

//void CEmbree::construct_2D_dexel_xy(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
//{
//	// 定义顶点数据
//	int num_v = origin_mesh.vertices.size();
//	Vertex3d* vertices = new Vertex3d[num_v];
//	for (int i = 0; i < num_v; i++)
//	{
//		vertices[i].x = origin_mesh.vertices.at(i).x();
//		vertices[i].y = origin_mesh.vertices.at(i).y();
//		vertices[i].z = origin_mesh.vertices.at(i).z();
//	}
//
//	// 设置顶点缓冲区
//	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
//	Vertex3d* vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
//	memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));
//
//	// 定义三角形索引数据
//	int num_t = origin_mesh.indices.size();
//	Triangle* triangles = new Triangle[num_t];
//	for (int i = 0; i < num_t; i++)
//	{
//		triangles[i].v0 = origin_mesh.indices.at(i)[0];
//		triangles[i].v1 = origin_mesh.indices.at(i)[1];
//		triangles[i].v2 = origin_mesh.indices.at(i)[2];
//	}
//
//	// 设置索引缓冲区
//	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
//	Triangle* indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
//	memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));
//
//	// 提交几何体
//	rtcCommitGeometry(geom);
//
//	// 将几何体添加到场景中
//	rtcAttachGeometry(scene, geom);
//	rtcReleaseGeometry(geom);
//
//	// 提交场景
//	rtcCommitScene(scene);
//
//	// 初始化交点上下文
//	struct RTCIntersectArguments context;
//	rtcInitIntersectArguments(&context);
//
//	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
//	{
//		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
//		{
//			bool if_sect = true;
//
//			CDexel one_dex;
//			one_dex.init_dexel_value(i, j);
//
//			std::vector<double> z_buffer;
//
//			rayHit.ray.dir_x = 0.0f;
//			rayHit.ray.dir_y = 0.0f;
//			rayHit.ray.dir_z = 1.0f;
//			//rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + 0.001;
//			//rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + 0.001;
//			rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i);
//			rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j);
//			rayHit.ray.org_z = (float)(_minPt.zCoord() - 0.1);
//
//			rayHit.ray.tnear = 0.0f;
//			rayHit.ray.tfar = FLT_MAX;
//			rayHit.ray.mask = -1;
//			rayHit.ray.flags = 0;
//
//			int while_counter = 0;
//			bool if_have_offset_up = false;
//			bool if_have_offset_down = false;
//			bool if_have_offset_left = false;
//			bool if_have_offset_right = false;
//			bool if_have_offset_up_left = false;
//			bool if_have_offset_up_right = false;
//			bool if_have_offset_down_left = false;
//			bool if_have_offset_down_right = false;
//			bool if_have_offset_up1 = false;
//			bool if_have_offset_down1 = false;
//			bool if_have_offset_left1 = false;
//			bool if_have_offset_right1 = false;
//			bool if_have_offset_up_left1 = false;
//			bool if_have_offset_up_right1 = false;
//			bool if_have_offset_down_left1 = false;
//			bool if_have_offset_down_right1 = false;
//
//			while (if_sect && while_counter < CIRCLE_COU /*&& (if_have_offset_up == false || if_have_offset_down == false || if_have_offset_left == false || if_have_offset_right == false || if_have_offset_up_left == false || if_have_offset_up_right == false || if_have_offset_down_left == false || if_have_offset_down_right == false)*/)
//			{
//				rayHit.ray.tnear = 0.0f;
//				rayHit.ray.tfar = FLT_MAX;
//				rayHit.ray.mask = -1;
//				rayHit.ray.flags = 0;
//				rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
//				rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;
//				// 执行光线与场景相交测试
//				rtcIntersect1(scene, &rayHit, &context);
//
//				if (if_have_offset_up1 && if_have_offset_down1 && if_have_offset_left1 && if_have_offset_right1 && if_have_offset_up_left1 && if_have_offset_up_right1 && if_have_offset_down_left1 && if_have_offset_down_right1)
//				{
//					while_counter++;
//					if_have_offset_up1 = false;
//					if_have_offset_down1 = false;
//					if_have_offset_left1 = false;
//					if_have_offset_right1 = false;
//					if_have_offset_up_left1 = false;
//					if_have_offset_up_right1 = false;
//					if_have_offset_down_left1 = false;
//					if_have_offset_down_right1 = false;
//				}
//
//				// 输出结果
//				if (rayHit.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
//					//std::cout << "发生碰撞: 几何体ID = " << rayHit.hit.geomID << ", primID = " << rayHit.hit.primID << std::endl;
//					//std::cout << "碰撞位置：";
//					float t = rayHit.ray.tfar;
//
//					if (t > 0.01)
//					{
//						float x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
//						float y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
//						float z = rayHit.ray.org_z + t * rayHit.ray.dir_z;
//						//std::cout << x << " " << y << " " << z << std::endl;
//						z_buffer.push_back((double)z);
//
//						if_sect = true;
//						rayHit.ray.org_x = x;
//						rayHit.ray.org_y = y;
//						rayHit.ray.org_z = z;
//
//						while_counter = 0;
//						if_have_offset_up1 = false;
//						if_have_offset_down1 = false;
//						if_have_offset_left1 = false;
//						if_have_offset_right1 = false;
//						if_have_offset_up_left1 = false;
//						if_have_offset_up_right1 = false;
//						if_have_offset_down_left1 = false;
//						if_have_offset_down_right1 = false;
//					}
//					else
//					{
//						if (if_have_offset_up1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + while_counter * OFFSET_DIS;
//							if_have_offset_up1 = true;
//							continue;
//						}
//						else if (if_have_offset_down1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - while_counter * OFFSET_DIS;
//							if_have_offset_down1 = true;
//							continue;
//						}
//						else if (if_have_offset_left1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + while_counter * OFFSET_DIS;
//							if_have_offset_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_right1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - while_counter * OFFSET_DIS;
//							if_have_offset_right1 = true;
//							continue;
//						}
//						else if (if_have_offset_up_left1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_up_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_up_right1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_up_right1 = true;
//							continue;
//						}
//						else if (if_have_offset_down_left1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_down_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_down_right1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_down_right1 = true;
//							continue;
//						}
//						//if (if_have_offset_up == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + OFFSET_DIS;
//						//	if_have_offset_up = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - OFFSET_DIS;
//						//	if_have_offset_down = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_left == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + OFFSET_DIS;
//						//	if_have_offset_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_right == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - OFFSET_DIS;
//						//	if_have_offset_right = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_up_left == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + OFFSET_DIS;
//						//	if_have_offset_up_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_up_right == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - OFFSET_DIS;
//						//	if_have_offset_up_right = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down_left == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + OFFSET_DIS;
//						//	if_have_offset_down_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down_right == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - OFFSET_DIS;
//						//	if_have_offset_down_right = true;
//						//	continue;
//						//}
//						else
//						{
//							break;
//						}
//					}
//				}
//				else 
//				{
//
//					if (if_have_offset_up1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + while_counter * OFFSET_DIS;
//						if_have_offset_up1 = true;
//						continue;
//					}
//					else if (if_have_offset_down1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - while_counter * OFFSET_DIS;
//						if_have_offset_down1 = true;
//						continue;
//					}
//					else if (if_have_offset_left1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + while_counter * OFFSET_DIS;
//						if_have_offset_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_right1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - while_counter * OFFSET_DIS;
//						if_have_offset_right1 = true;
//						continue;
//					}
//					else if (if_have_offset_up_left1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_up_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_up_right1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_up_right1 = true;
//						continue;
//					}
//					else if (if_have_offset_down_left1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_down_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_down_right1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_down_right1 = true;
//						continue;
//					}
//					else
//					{
//						if_sect = false;
//					}
//					//std::cout << "No hit." << std::endl;
//				}
//			}
//
//			int num_z_buffer = z_buffer.size();
//			if (num_z_buffer != 0 && num_z_buffer%2 == 0 && num_z_buffer < 20)
//			{
//				int num_time = num_z_buffer / 2;
//				for (int k = 0; k < num_time; k++)
//				{
//					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
//				}
//
//				_dex2D.set_dexel(i, j, one_dex);
//			}
//			else if (num_z_buffer % 2 != 0)
//			{
//				int aaa = 0;
//			}
//
//			
//		}
//	}
//}
//
//void CEmbree::construct_2D_dexel_yz(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
//{
//	// 定义顶点数据
//	int num_v = origin_mesh.vertices.size();
//	Vertex3d* vertices = new Vertex3d[num_v];
//	for (int i = 0; i < num_v; i++)
//	{
//		vertices[i].x = origin_mesh.vertices.at(i).x();
//		vertices[i].y = origin_mesh.vertices.at(i).y();
//		vertices[i].z = origin_mesh.vertices.at(i).z();
//	}
//
//	// 设置顶点缓冲区
//	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
//	Vertex3d* vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
//	memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));
//
//	// 定义三角形索引数据
//	int num_t = origin_mesh.indices.size();
//	Triangle* triangles = new Triangle[num_t];
//	for (int i = 0; i < num_t; i++)
//	{
//		triangles[i].v0 = origin_mesh.indices.at(i)[0];
//		triangles[i].v1 = origin_mesh.indices.at(i)[1];
//		triangles[i].v2 = origin_mesh.indices.at(i)[2];
//	}
//
//	// 设置索引缓冲区
//	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
//	Triangle* indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
//	memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));
//
//	// 提交几何体
//	rtcCommitGeometry(geom);
//
//	// 将几何体添加到场景中
//	rtcAttachGeometry(scene, geom);
//	rtcReleaseGeometry(geom);
//
//	// 提交场景
//	rtcCommitScene(scene);
//
//	// 初始化交点上下文
//	struct RTCIntersectArguments context;
//	rtcInitIntersectArguments(&context);
//
//	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
//	{
//		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
//		{
//			bool if_sect = true;
//
//			CDexel one_dex;
//			one_dex.init_dexel_value(i, j);
//
//			std::vector<double> z_buffer;
//
//			rayHit.ray.dir_x = 1.0f;
//			rayHit.ray.dir_y = 0.0f;
//			rayHit.ray.dir_z = 0.0f;
//			rayHit.ray.org_x = (float)(_minPt.xCoord() - 0.1);
//			rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i);
//			rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j);
//			//rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + 0.001;
//			//rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + 0.001;
//
//			rayHit.ray.tnear = 0.0f;
//			rayHit.ray.tfar = FLT_MAX;
//			rayHit.ray.mask = -1;
//			rayHit.ray.flags = 0;
//
//			int while_counter = 0;
//			bool if_have_offset_up = false;
//			bool if_have_offset_down = false;
//			bool if_have_offset_left = false;
//			bool if_have_offset_right = false;
//			bool if_have_offset_up_left = false;
//			bool if_have_offset_up_right = false;
//			bool if_have_offset_down_left = false;
//			bool if_have_offset_down_right = false;
//			bool if_have_offset_up1 = false;
//			bool if_have_offset_down1 = false;
//			bool if_have_offset_left1 = false;
//			bool if_have_offset_right1 = false;
//			bool if_have_offset_up_left1 = false;
//			bool if_have_offset_up_right1 = false;
//			bool if_have_offset_down_left1 = false;
//			bool if_have_offset_down_right1 = false;
//
//			while (if_sect && while_counter < CIRCLE_COU /*&& (if_have_offset_up == false || if_have_offset_down == false || if_have_offset_left == false || if_have_offset_right == false || if_have_offset_up_left == false || if_have_offset_up_right == false || if_have_offset_down_left == false || if_have_offset_down_right == false)*/)
//			{
//				rayHit.ray.tnear = 0.0f;
//				rayHit.ray.tfar = FLT_MAX;
//				rayHit.ray.mask = -1;
//				rayHit.ray.flags = 0;
//				rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
//				rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;
//
//				// 执行光线与场景相交测试
//				rtcIntersect1(scene, &rayHit, &context);
//
//				if (if_have_offset_up1 && if_have_offset_down1 && if_have_offset_left1 && if_have_offset_right1 && if_have_offset_up_left1 && if_have_offset_up_right1 && if_have_offset_down_left1 && if_have_offset_down_right1)
//				{
//					while_counter++;
//					if_have_offset_up1 = false;
//					if_have_offset_down1 = false;
//					if_have_offset_left1 = false;
//					if_have_offset_right1 = false;
//					if_have_offset_up_left1 = false;
//					if_have_offset_up_right1 = false;
//					if_have_offset_down_left1 = false;
//					if_have_offset_down_right1 = false;
//				}
//
//				// 输出结果
//				if (rayHit.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
//					//std::cout << "发生碰撞: 几何体ID = " << rayHit.hit.geomID << ", primID = " << rayHit.hit.primID << std::endl;
//					//std::cout << "碰撞位置：";
//					float t = rayHit.ray.tfar;
//
//					if (t > 0.01)
//					{
//						float x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
//						float y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
//						float z = rayHit.ray.org_z + t * rayHit.ray.dir_z;
//						//std::cout << x << " " << y << " " << z << std::endl;
//						z_buffer.push_back((double)x);
//
//						if_sect = true;
//						rayHit.ray.org_x = x;
//						rayHit.ray.org_y = y;
//						rayHit.ray.org_z = z;
//
//						while_counter = 0;
//						if_have_offset_up1 = false;
//						if_have_offset_down1 = false;
//						if_have_offset_left1 = false;
//						if_have_offset_right1 = false;
//						if_have_offset_up_left1 = false;
//						if_have_offset_up_right1 = false;
//						if_have_offset_down_left1 = false;
//						if_have_offset_down_right1 = false;
//					}
//					else
//					{
//						if (if_have_offset_up1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + while_counter * OFFSET_DIS;
//							if_have_offset_up1 = true;
//							continue;
//						}
//						else if (if_have_offset_down1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - while_counter * OFFSET_DIS;
//							if_have_offset_down1 = true;
//							continue;
//						}
//						else if (if_have_offset_left1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + while_counter * OFFSET_DIS;
//							if_have_offset_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_right1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - while_counter * OFFSET_DIS;
//							if_have_offset_right1 = true;
//							continue;
//						}
//						else if (if_have_offset_up_left1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_up_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_up_right1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_up_right1 = true;
//							continue;
//						}
//						else if (if_have_offset_down_left1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_down_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_down_right1 == false)
//						{
//							rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_down_right1 = true;
//							continue;
//						}
//						//if (if_have_offset_up == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + OFFSET_DIS;
//						//	if_have_offset_up = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - OFFSET_DIS;
//						//	if_have_offset_down = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_left == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + OFFSET_DIS;
//						//	if_have_offset_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_right == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - OFFSET_DIS;
//						//	if_have_offset_right = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_up_left == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + OFFSET_DIS;
//						//	if_have_offset_up_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_up_right == false)
//						//{
//						//	rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - OFFSET_DIS;
//						//	if_have_offset_up_right = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down_left == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + OFFSET_DIS;
//						//	if_have_offset_down_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down_right == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - OFFSET_DIS;
//						//	if_have_offset_down_right = true;
//						//	continue;
//						//}
//						else
//						{
//							break;
//						}
//					}
//				}
//				else
//				{
//					if (if_have_offset_up1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + while_counter * OFFSET_DIS;
//						if_have_offset_up1 = true;
//						continue;
//					}
//					else if (if_have_offset_down1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - while_counter * OFFSET_DIS;
//						if_have_offset_down1 = true;
//						continue;
//					}
//					else if (if_have_offset_left1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + while_counter * OFFSET_DIS;
//						if_have_offset_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_right1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - while_counter * OFFSET_DIS;
//						if_have_offset_right1 = true;
//						continue;
//					}
//					else if (if_have_offset_up_left1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_up_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_up_right1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_up_right1 = true;
//						continue;
//					}
//					else if (if_have_offset_down_left1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_down_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_down_right1 == false)
//					{
//						rayHit.ray.org_y = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_down_right1 = true;
//						continue;
//					}
//					else
//					{
//						if_sect = false;
//					}
//					//std::cout << "No hit." << std::endl;
//				}
//			}
//
//			int num_z_buffer = z_buffer.size();
//			if (num_z_buffer != 0 && num_z_buffer % 2 == 0 && num_z_buffer < 20)
//			{
//				int num_time = num_z_buffer / 2;
//				for (int k = 0; k < num_time; k++)
//				{
//					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
//				}
//
//				_dex2D.set_dexel(i, j, one_dex);
//			}
//			else if (num_z_buffer % 2 != 0)
//			{
//				int aaa = 0;
//			}
//		}
//	}
//}
//
//void CEmbree::construct_2D_dexel_zx(Mesh& origin_mesh, CGeoPoint3D _minPt, CDexel_2D& _dex2D)
//{
//	// 定义顶点数据
//	int num_v = origin_mesh.vertices.size();
//	Vertex3d* vertices = new Vertex3d[num_v];
//	for (int i = 0; i < num_v; i++)
//	{
//		vertices[i].x = origin_mesh.vertices.at(i).x();
//		vertices[i].y = origin_mesh.vertices.at(i).y();
//		vertices[i].z = origin_mesh.vertices.at(i).z();
//	}
//
//	// 设置顶点缓冲区
//	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, sizeof(Vertex3d), num_v);
//	Vertex3d* vertexBuffer = (Vertex3d*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_VERTEX, 0);
//	memcpy(vertexBuffer, vertices, num_v * sizeof(Vertex3d));
//
//	// 定义三角形索引数据
//	int num_t = origin_mesh.indices.size();
//	Triangle* triangles = new Triangle[num_t];
//	for (int i = 0; i < num_t; i++)
//	{
//		triangles[i].v0 = origin_mesh.indices.at(i)[0];
//		triangles[i].v1 = origin_mesh.indices.at(i)[1];
//		triangles[i].v2 = origin_mesh.indices.at(i)[2];
//	}
//
//	// 设置索引缓冲区
//	rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3, sizeof(Triangle), num_t);
//	Triangle* indexBuffer = (Triangle*)rtcGetGeometryBufferData(geom, RTC_BUFFER_TYPE_INDEX, 0);
//	memcpy(indexBuffer, triangles, num_t * sizeof(Triangle));
//
//	// 提交几何体
//	rtcCommitGeometry(geom);
//
//	// 将几何体添加到场景中
//	rtcAttachGeometry(scene, geom);
//	rtcReleaseGeometry(geom);
//
//	// 提交场景
//	rtcCommitScene(scene);
//
//	// 初始化交点上下文
//	struct RTCIntersectArguments context;
//	rtcInitIntersectArguments(&context);
//
//	for (int i = _dex2D.get_min_h(); i < _dex2D.get_max_h() + 1; i++)
//	{
//		for (int j = _dex2D.get_min_v(); j < _dex2D.get_max_v() + 1; j++)
//		{
//			bool if_sect = true;
//
//			CDexel one_dex;
//			one_dex.init_dexel_value(i, j);
//
//			std::vector<double> z_buffer;
//
//			rayHit.ray.dir_x = 0.0f;
//			rayHit.ray.dir_y = 1.0f;
//			rayHit.ray.dir_z = 0.0f;
//			//rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + 0.001;
//			rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j);
//			rayHit.ray.org_y = (float)(_minPt.yCoord() - 0.1);
//			//rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + 0.001;
//			rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i);
//
//			rayHit.ray.tnear = 0.0f;
//			rayHit.ray.tfar = FLT_MAX;
//			rayHit.ray.mask = -1;
//			rayHit.ray.flags = 0;
//
//			int while_counter = 0;
//			bool if_have_offset_up = false;
//			bool if_have_offset_down = false;
//			bool if_have_offset_left = false;
//			bool if_have_offset_right = false;
//			bool if_have_offset_up_left = false;
//			bool if_have_offset_up_right = false;
//			bool if_have_offset_down_left = false;
//			bool if_have_offset_down_right = false;
//			bool if_have_offset_up1 = false;
//			bool if_have_offset_down1 = false;
//			bool if_have_offset_left1 = false;
//			bool if_have_offset_right1 = false;
//			bool if_have_offset_up_left1 = false;
//			bool if_have_offset_up_right1 = false;
//			bool if_have_offset_down_left1 = false;
//			bool if_have_offset_down_right1 = false;
//
//
//			while (if_sect && while_counter < CIRCLE_COU )
//			{
//				rayHit.ray.tnear = 0.0f;
//				rayHit.ray.tfar = FLT_MAX;
//				rayHit.ray.mask = -1;
//				rayHit.ray.flags = 0;
//				rayHit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
//				rayHit.hit.primID = RTC_INVALID_GEOMETRY_ID;
//				// 执行光线与场景相交测试
//				rtcIntersect1(scene, &rayHit, &context);
//
//				if (if_have_offset_up1 && if_have_offset_down1 && if_have_offset_left1 && if_have_offset_right1 && if_have_offset_up_left1 && if_have_offset_up_right1 && if_have_offset_down_left1 && if_have_offset_down_right1)
//				{
//					while_counter++;
//					if_have_offset_up1 = false;
//					if_have_offset_down1 = false;
//					if_have_offset_left1 = false;
//					if_have_offset_right1 = false;
//					if_have_offset_up_left1 = false;
//					if_have_offset_up_right1 = false;
//					if_have_offset_down_left1 = false;
//					if_have_offset_down_right1 = false;
//				}
//
//				// 输出结果
//				if (rayHit.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
//					//std::cout << "发生碰撞: 几何体ID = " << rayHit.hit.geomID << ", primID = " << rayHit.hit.primID << std::endl;
//					//std::cout << "碰撞位置：";
//					float t = rayHit.ray.tfar;
//
//					if (t > 0.01)
//					{
//						float x = rayHit.ray.org_x + t * rayHit.ray.dir_x;
//						float y = rayHit.ray.org_y + t * rayHit.ray.dir_y;
//						float z = rayHit.ray.org_z + t * rayHit.ray.dir_z;
//						//std::cout << x << " " << y << " " << z << std::endl;
//						z_buffer.push_back((double)y);
//
//						if_sect = true;
//						rayHit.ray.org_x = x;
//						rayHit.ray.org_y = y;
//						rayHit.ray.org_z = z;
//
//						while_counter = 0;
//						if_have_offset_up1 = false;
//						if_have_offset_down1 = false;
//						if_have_offset_left1 = false;
//						if_have_offset_right1 = false;
//						if_have_offset_up_left1 = false;
//						if_have_offset_up_right1 = false;
//						if_have_offset_down_left1 = false;
//						if_have_offset_down_right1 = false;
//					}
//					else
//					{
//						if (if_have_offset_up1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + while_counter * OFFSET_DIS;
//							if_have_offset_up1 = true;
//							continue;
//						}
//						else if (if_have_offset_down1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - while_counter * OFFSET_DIS;
//							if_have_offset_down1 = true;
//							continue;
//						}
//						else if (if_have_offset_left1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + while_counter * OFFSET_DIS;
//							if_have_offset_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_right1 == false)
//						{
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - while_counter * OFFSET_DIS;
//							if_have_offset_right1 = true;
//							continue;
//						}
//						else if (if_have_offset_up_left1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_up_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_up_right1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_up_right1 = true;
//							continue;
//						}
//						else if (if_have_offset_down_left1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_down_left1 = true;
//							continue;
//						}
//						else if (if_have_offset_down_right1 == false)
//						{
//							rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//							rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//							if_have_offset_down_right1 = true;
//							continue;
//						}
//						//if (if_have_offset_up == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + OFFSET_DIS;
//						//	if_have_offset_up = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - OFFSET_DIS;
//						//	if_have_offset_down = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_left == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + OFFSET_DIS;
//						//	if_have_offset_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_right == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - OFFSET_DIS;
//						//	if_have_offset_right = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_up_left == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + OFFSET_DIS;
//						//	if_have_offset_up_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_up_right == false)
//						//{
//						//	rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - OFFSET_DIS;
//						//	if_have_offset_up_right = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down_left == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + OFFSET_DIS;
//						//	if_have_offset_down_left = true;
//						//	continue;
//						//}
//						//else if (if_have_offset_down_right == false)
//						//{
//						//	rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - OFFSET_DIS;
//						//	if_have_offset_down_right = true;
//						//	continue;
//						//}
//						else
//						{
//							break;
//						}
//					}
//				}
//				else
//				{
//					if (if_have_offset_up1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + while_counter * OFFSET_DIS;
//						if_have_offset_up1 = true;
//						continue;
//					}
//					else if (if_have_offset_down1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - while_counter * OFFSET_DIS;
//						if_have_offset_down1 = true;
//						continue;
//					}
//					else if (if_have_offset_left1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + while_counter * OFFSET_DIS;
//						if_have_offset_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_right1 == false)
//					{
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - while_counter * OFFSET_DIS;
//						if_have_offset_right1 = true;
//						continue;
//					}
//					else if (if_have_offset_up_left1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_up_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_up_right1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) + while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_up_right1 = true;
//						continue;
//					}
//					else if (if_have_offset_down_left1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) + while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_down_left1 = true;
//						continue;
//					}
//					else if (if_have_offset_down_right1 == false)
//					{
//						rayHit.ray.org_z = (float)(_dex2D.get_interval() * (double)i) - while_counter * 0.707 * OFFSET_DIS;
//						rayHit.ray.org_x = (float)(_dex2D.get_interval() * (double)j) - while_counter * 0.707 * OFFSET_DIS;
//						if_have_offset_down_right1 = true;
//						continue;
//					}
//					else
//					{
//						if_sect = false;
//					}
//					//std::cout << "No hit." << std::endl;
//				}
//			}
//
//			int num_z_buffer = z_buffer.size();
//			if (num_z_buffer != 0 && num_z_buffer % 2 == 0 && num_z_buffer < 20)
//			{
//				int num_time = num_z_buffer / 2;
//				for (int k = 0; k < num_time; k++)
//				{
//					one_dex.add_dexel_value(z_buffer[k * 2], z_buffer[k * 2 + 1]);
//				}
//
//				_dex2D.set_dexel(i, j, one_dex);
//			}
//			else if (num_z_buffer % 2 != 0)
//			{
//				int aaa = 0;
//			}
//		}
//	}
//}