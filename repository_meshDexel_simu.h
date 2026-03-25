#pragma once
#include <queue>
#include <QObject>
#include "qt_headers.h"
#include "../CAMToolsCuda/CAMToolsCuda.h"
#include "CDelaunayMesh.h"

class repository_mesh_Buffer
{
public:
	repository_mesh_Buffer();
	~repository_mesh_Buffer();

	static std::shared_ptr<repository_mesh_Buffer> get_instance();
	static std::shared_ptr<repository_mesh_Buffer> uniqueInstance;

	void							clearAll();
	void							pushBack(std::shared_ptr<cuda::GMesh> _mesh);
	int								number();
	std::shared_ptr<cuda::GMesh>	popFront();


	void							pushBack_test(CDelaunayMesh _mesh);
	int								number_test();
	CDelaunayMesh					popFront_test();

public:
	std::vector<std::shared_ptr<cuda::GMesh>>  result_meshes;
	std::queue<CDelaunayMesh>                 result_meshes_test;

};

class repository_meshDexel_simu  : public QThread
{
	Q_OBJECT

public:
	repository_meshDexel_simu(QObject *parent);
	~repository_meshDexel_simu();

public:
	virtual void								run();
	virtual void								update();
	virtual void								stop();

public slots:
	void										slotCreateMeshDone();

private:
	bool                                        if_run             = true;
	bool                                        if_creatingMesh    = true;
};

typedef std::shared_ptr<repository_meshDexel_simu> PTR_repository_meshDexel_simu;
