#pragma once
#include <QObject>
#include "repository.h"
#include "CRobotKinematics_Interface.h"
#include "CRobotDynamics_Interface.h"
#include "repository_robot_simuThread.h"
#include "CRobotParaJoints.h"
#include "CRobotParaMatrixes.h"
#include "CFormDemonstrator.h"
#include "CFormInterfaceBase.h"
#include "CFormMobileController.h"

class CAMTOOLSQILIB_EXPORT repository_robot : public repository
{
	Q_OBJECT
public:
	repository_robot();
	~repository_robot();

	void              destroy();

	void              initialize(CRobotMatrix _base_M, QString robot_name);
	//void setBase();
	//void setTool();
	void              set_kinematics(PTR_RobotKinematics_Interface _kine_ptr);

	void              simulate();

	virtual void	  on_transform_update();
	// 显示示教器
	virtual void      showDemonstrator();
	virtual void      setDemonstrator(PTR_FormInterfaceBase _demon_controller);

	CRobotDH          getDH() { return m_dh_para; }
	CRobotParaJoints  getInitJoints() { return m_joint_init_angles; }
	CRobotParaJoints  getCureJoints() { return m_joint_angles; }
	CRobotMatrix      getEndMatrix();

	virtual void      orderMove(CRobotParaJoints _order);
	virtual void      orderMove(CRobotMatrix _order);
	virtual void      orderMoveBase(CRobotMatrix _order);
	virtual void      orderMoveBase(CRobotParaEuler _order);
	virtual void      orderMoveEnd(CRobotMatrix _order);
	virtual void      orderMoveEnd(CRobotParaEuler _order);
	virtual void      orderMoveRef(CRobotMatrix _order);
	virtual void      orderMoveRef(CRobotParaEuler _order);
	void              showFrame(int _id, bool _if_visiable);

	void              setCollisionDetectObject(std::vector<std::shared_ptr<CFCLObject>> _colision_objects);

public slots:
	void slotInitializeDone();
	void slotOnTimerOut();

private:
	void create_simu_robot(QString robot_name);
	void init_kine_from_database(QString robot_name);
	void init_dyna_from_database(QString robot_name);
	
	PTR_repository_robot_simu         simu_robot_ptr;
	PTR_RobotKinematics_Interface     kine_tool_ptr;
	PTR_RobotDynamics_Interface       dyna_tool_ptr;

	PTR_FormInterfaceBase             demon_tool_ptr;

	std::shared_ptr<QTimer>           timer_ptr;
	int                               timer_period = 20;
	QReadWriteLock*                   m_lock;

protected:
	CRobotDH                          m_dh_para;
	// 标示机器人底座摆放位置，影响运动学计算
	CRobotMatrix                      m_base_matrix;                           
	CRobotParaMatrixes                m_joint_Matrixes;                  // 仿真给定，但目前没有值，待编写
	CRobotParaJoints                  m_joint_init_angles;
	CRobotParaJoints                  m_joint_angles;
	// 实时更新
	CRobotParaJoints                  m_joint_angles_last;
	double                            m_joint_velocity_last[6];
	double                            m_joint_velocity[6];
	double                            m_joint_acceleration[6];
	
};

typedef std::shared_ptr<repository_robot> PTR_repository_robot;