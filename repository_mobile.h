#pragma once
#include "repository.h"
#include "CRobotKinematics_Interface.h"
#include "CRobotDynamics_Interface.h"
#include "repository_simu.h"
#include "CRobotParaJoints.h"
#include "CRobotParaMatrixes.h"
#include "CRobotParaEuler.h"
#include "CFormDemonstrator.h"
#include "repository_mobile_simuThread.h"
#include "CMobileRecord.h"
#include "CFormMobileController.h"

class CAMTOOLSQILIB_EXPORT repository_mobile :  public repository
{
public:
	repository_mobile();
	~repository_mobile();

	void						  initialize(QString robot_name);

	void						  set_kinematics(PTR_RobotKinematics_Interface _kine_ptr);

	void						  simulate();
	virtual void                  on_transform_update();

	// 显示示教器
	virtual void				  showDemonstrator();
	virtual void				  setDemonstrator(PTR_FormInterfaceBase _demon_controller);

	virtual void				  orderMove(CRobotParaJoints _order);
	virtual void				  orderMoveBase(CRobotMatrix _order);
	virtual void				  orderMoveBase(CRobotParaEuler _order);
	virtual void				  orderMoveEnd(CRobotMatrix _order);
	virtual void				  orderMoveEnd(CRobotParaEuler _order);
	virtual void			      orderMoveRef(CRobotMatrix _order);
	virtual void                  orderMoveRef(CRobotParaEuler _order);

	freedom_def                   getFreedom();
	std::vector<CRobotMatrix>     getFlanges();

private:
	void						  create_simu_robot(CMobileRecord* _mobile);
	void						  init_kine_from_database(QString mobile_name);
	void						  init_dyna_from_database(QString mobile_name);

	CMobileRecord*                mobile_Record;
	PTR_repository_mobile_simu    simu_mobile_ptr;
	PTR_RobotKinematics_Interface kine_tool_ptr;
	PTR_RobotDynamics_Interface   dyna_tool_ptr;

	PTR_FormInterfaceBase         demon_tool_ptr;

	// 标示机器人底座摆放法兰位置，影响运动学计算
	//CRobotMatrix                m_flange_matrix;

	// 移动机器人位姿
	CRobotParaEuler               m_mobile_initial_euler;
	CRobotParaEuler               m_mobile_current_euler;
	CRobotMatrix                  m_mobile_initial_matrix;
	CRobotMatrix                  m_mobile_current_matrix;
};

typedef std::shared_ptr<repository_mobile> PTR_repository_mobile;