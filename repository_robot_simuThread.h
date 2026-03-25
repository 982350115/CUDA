#pragma once
#include "CRobotParaMatrixes.h"
#include "repository_simu.h"
#include "robot_module.h"
#include "VTK_Lines.h"

class repository_robot_simuThread  : public repository_simu
{
	Q_OBJECT

public:
	repository_robot_simuThread(QObject *parent, QString _model_name);
	~repository_robot_simuThread();

public:
	virtual void						run();
	virtual void						stop();
	virtual void						update();
	virtual std::vector<CInfoCollision> collide();

public:
	void								load_stl_model();
	void								set_joint_matrixes(CRobotParaMatrixes& _jointMs);
	void								set_joint_frame_visiable(int _id, bool _if_visiable);

	std::vector<CInfoCollision>			collideSingleModel(robot_module_ptr _p_model, std::vector<std::shared_ptr<CFCLObject>> _obstacles);
	void                                showCollisionLines();
public:
	QReadWriteLock* m_lock;

	std::vector<CInfoCollision>         m_collision_result;

signals:
	void								sendUpdateSignal();
	void								sendInitializeDoneSignal();

private:
	CRobotParaMatrixes m_jointMs;

	robot_module_ptr robot_basel = nullptr;
	robot_module_ptr robot_link1 = nullptr;
	robot_module_ptr robot_link2 = nullptr;
	robot_module_ptr robot_link3 = nullptr;
	robot_module_ptr robot_link4 = nullptr;
	robot_module_ptr robot_link5 = nullptr;
	robot_module_ptr robot_link6 = nullptr;
	robot_module_ptr robot_tool = nullptr;
	robot_module_ptr robot_object = nullptr;

	std::shared_ptr<VTK_Lines> lines_collision;
};

typedef std::shared_ptr<repository_robot_simuThread> PTR_repository_robot_simu;
