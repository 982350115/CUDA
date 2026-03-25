#pragma once

#include "defines_qt.h"
#include "CInfoCollision.h"
#include "repository_machineNode_S.h"
#include "repository_simu.h"
#include "repository_workpiece.h"

#include "XThread.h"
class meshThread : public XThread
{
public:
	meshThread()
	{
		//tool = std::make_shared<repository_machineNode_S>();
	}
	virtual ~meshThread() {}

public:
	int id = 0;
	InfoPosMachineToolBlock                 machineBlock;
	std::shared_ptr<CDelaunayToolInterface> p_tool;
	void Main();
};

class dexelThread : public XThread
{
public:
	dexelThread()
	{
		//tool = std::make_shared<repository_machineNode_S>();
	}
	virtual ~dexelThread() {}

public:
	CDelaunayMesh  this_mesh;
	void Main();
};

class repository_path_simuThread_Buffer
{
public:
	repository_path_simuThread_Buffer();
	~repository_path_simuThread_Buffer();

	static std::shared_ptr<repository_path_simuThread_Buffer> get_instance();
	static std::shared_ptr<repository_path_simuThread_Buffer> uniqueInstance;

	void importWorkpiece(std::string _path);
	void importWorkblank(std::string _path);
	CRobotMatrix get_frame_defPart_in_W();

	robot_module_ptr							m_workpiece;
	robot_module_ptr							m_workblank;
	std::shared_ptr<CTriDexel>					dexel_workpiece;
	std::shared_ptr<CFCLObject>					obj_blank;

	//测试
	void importTestblank(QString _path);
	PTR_repository_workpiece mp_testBlank;
};


class repository_path_simuThread  : public repository_simu
{
	Q_OBJECT

public:
	repository_path_simuThread(QObject *parent, std::vector<InfoPosMachineToolBlock_Tool>& _path);
	virtual ~repository_path_simuThread();

public:
	virtual void								run();
	virtual void								stop();
	virtual void								pause();
	virtual void								update();
	virtual std::vector<CInfoCollision>			collide();
	void								        begin();

private:
	void                                        updateToolinThreads(int _toolID, double _error);
	void										updateTool(int _toolID);
	void                                        updateLine();

	QReadWriteLock*								m_lock;
	PTR_repository_machineNodeS					mp_tools_;
	std::vector<CInfoCollision>					m_collision_result;
	std::vector<InfoPosMachineToolBlock_Tool>	m_simu_path;
	std::shared_ptr<CTriDexel>					dexel_workpiece;
	//std::shared_ptr<CTriDexel>				dexel_tool;
	vtkActor_ptr                                blank_actor;
	
	int                                         subThread_number = 64;
	std::unique_ptr<meshThread[]>               mesh_threads;

	int                                         cur_tool_id   = -1;
	int                                         path_tool_id  = 0;
	int                                         path_block_id = 0;
	int                                         simu_timer_period = 2;

	int                                         m_lineID = -1;
	int                                         m_toolID = -1;
	InfoPosMachineToolBlock						m_line_block;
	int                                         block_counter = 0;

public slots:
	void                                        slot_simuLine(int _lineID);
	void                                        slotUpdateRenderDone();
	void                                        slot_outputResult_points();

signals:
	void										sendUpdateSignal();
	void										sendStopSignaltoBooleanThread();
	void										sendInitializeDoneSignal();
	void                                        sendDeleteVTKSignal(vtkActor_ptr _signal);
	void										sendCreateMeshDoneSignal(); // 构造mesh线程结束，发送给线素dexel线程
	void                                        sendAddVTKSignal(vtkActor_ptr _signal);
	void                                        sendInfo(QString _info);
};

typedef std::shared_ptr<repository_path_simuThread> PTR_repository_path_simu;