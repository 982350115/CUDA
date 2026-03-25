#include "stdafx.h"
#include "repository_meshDexel_simu.h"
#include "../CAMToolsCuda/CAMToolsCuda.h"

std::shared_ptr<repository_mesh_Buffer> repository_mesh_Buffer::uniqueInstance;
std::mutex mesh_Buffer_mutex;

repository_mesh_Buffer::repository_mesh_Buffer() {}
repository_mesh_Buffer::~repository_mesh_Buffer() {}

std::shared_ptr<repository_mesh_Buffer> repository_mesh_Buffer::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		mesh_Buffer_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<repository_mesh_Buffer> p(new repository_mesh_Buffer);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		mesh_Buffer_mutex.unlock();
	}

	return uniqueInstance;
}

void repository_mesh_Buffer::clearAll()
{
	int num = result_meshes.size();
	for (int i = 0; i < num; i++)
	{
		result_meshes.clear();
	}
}

void repository_mesh_Buffer::pushBack(std::shared_ptr<cuda::GMesh> _mesh)
{
	result_meshes.push_back(_mesh);
}

int repository_mesh_Buffer::number()
{
	int num = result_meshes.size();
	return num;
}

std::shared_ptr<cuda::GMesh> repository_mesh_Buffer::popFront()
{
	std::shared_ptr<cuda::GMesh> res = nullptr;
	if (result_meshes.size() > 0)
	{
		res = result_meshes.front();
		result_meshes.erase(result_meshes.begin());
	}
	return res;
}

//////////////////////////////////////////////////////////////////////////////

void repository_mesh_Buffer::pushBack_test(CDelaunayMesh _mesh)
{
	result_meshes_test.push(_mesh);
}

int repository_mesh_Buffer::number_test()
{
	int num = result_meshes_test.size();
	return num;
}

CDelaunayMesh repository_mesh_Buffer::popFront_test()
{
	CDelaunayMesh res;
	if (result_meshes_test.size() > 0)
	{
		res = result_meshes_test.front();
		result_meshes_test.pop();
	}
	return res;
}

/// <summary>
/// /////////////////////////////////////////////////////////////////////////////////////////////////////
/// </summary>

repository_meshDexel_simu::repository_meshDexel_simu(QObject *parent)
{}

repository_meshDexel_simu::~repository_meshDexel_simu()
{}

void repository_meshDexel_simu::run()
{
	cuda::openCUDAGPU();
	
	while (if_run)
	{
		int num = repository_mesh_Buffer::get_instance()->number();

		if (if_creatingMesh || num > 0)
		{
			update();
		}
		else
		{
			if_run = false;
		}

	}

	cuda::closeCUDAGPU();

	int num = repository_mesh_Buffer::get_instance()->number();
}

void repository_meshDexel_simu::update()
{
	std::shared_ptr<cuda::GMesh> oneMesh = repository_mesh_Buffer::get_instance()->popFront();

	if (oneMesh != nullptr)
	{
		double _inErr = 0.05;
		GVec AA = oneMesh->box.AA;
		GVec BB = oneMesh->box.BB;
		AA.x = (AA.x >= 0) ? (float)ceil(AA.x / _inErr) * _inErr : (float)floor(AA.x / _inErr) * _inErr;
		AA.y = (AA.y >= 0) ? (float)ceil(AA.y / _inErr) * _inErr : (float)floor(AA.y / _inErr) * _inErr;
		AA.z = (AA.z >= 0) ? (float)ceil(AA.z / _inErr) * _inErr : (float)floor(AA.z / _inErr) * _inErr;
		BB.x = (BB.x >= 0) ? (float)ceil(BB.x / _inErr) * _inErr : (float)floor(BB.x / _inErr) * _inErr;
		BB.y = (BB.y >= 0) ? (float)ceil(BB.y / _inErr) * _inErr : (float)floor(BB.y / _inErr) * _inErr;
		BB.z = (BB.z >= 0) ? (float)ceil(BB.z / _inErr) * _inErr : (float)floor(BB.z / _inErr) * _inErr;
		int pixelX = (int)((BB.x - AA.x) / _inErr);
		int pixelY = (int)((BB.y - AA.y) / _inErr);
		int pixelZ = (int)((BB.z - AA.z) / _inErr);
		int numAllPixels = pixelY * pixelZ + pixelX * pixelZ + pixelX * pixelY;

		float* outVal_ = new float[numAllPixels * 4]();

		//cuda::raysTrace(&outVal_, oneMesh, 0.05);

		delete[] outVal_;
	}

	/////////////////////////////////////////////////////////////////////////////////

	//raysTrace_MultiThread(float** outVal_, std::queue<std::shared_ptr<cuda::GMesh>> _inMeshes, float _inErr)
}

void repository_meshDexel_simu::stop()
{
	if_run = false;
}

void repository_meshDexel_simu::slotCreateMeshDone()
{
	if_creatingMesh = false;
}