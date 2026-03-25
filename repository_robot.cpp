#include "stdafx.h"
#include "defines_icon.h"
#include "repository_robot.h"
#include "CRobotDH.h"
#include "CRobotDH_Database.h"
#include "CRobotKinematics_qrl.h"
#include "command_concrete.h"
#include "CAMToolsQiPlugin.h"


repository_robot::repository_robot()
{
	name_ = "新机械臂";
	type_name_ = "robot";
	icon_string_ = ROBOT_ICON;

	std::shared_ptr<command_robot> c = std::make_shared<command_robot>();
	set_command(c);

	timer_ptr = std::make_shared<QTimer>();
	connect(&(*timer_ptr), SIGNAL(timeout()), this, SLOT(slotOnTimerOut()));

	m_lock = new QReadWriteLock();
}

repository_robot::~repository_robot()
{
	//disconnect(&(*simu_robot_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
	simu_robot_ptr->stop();
	timer_ptr->stop();
}

void repository_robot::destroy()
{
	simu_robot_ptr->stop();
	timer_ptr->stop();
}

void repository_robot::initialize(CRobotMatrix _base_M, QString robot_name)
{
	// 1. 设置名字，根据名字读DH数据库
	name_ = std::string(robot_name.toLocal8Bit());
	m_base_matrix = _base_M;

	QString qname = QString::fromLocal8Bit(name_.c_str());
	// 2. 根据数据库设置运动学
	init_kine_from_database(qname);
	init_dyna_from_database(qname);

	// 3. 创造仿真对象
	create_simu_robot(qname);

	// 更新仿真对象位置
	//on_transform_update();
}

void repository_robot::set_kinematics(PTR_RobotKinematics_Interface _kine_ptr)
{
	kine_tool_ptr = _kine_ptr;
	//simu_robot_ptr->set_kinematic_tool(_kine_ptr);
}

void repository_robot::create_simu_robot(QString robot_name)
{
	simu_robot_ptr = std::make_shared<repository_robot_simuThread>(nullptr, robot_name);

	connect(&(*simu_robot_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
	connect(&(*simu_robot_ptr), SIGNAL(sendInitializeDoneSignal()), this, SLOT(slotInitializeDone()));
	
	simu_robot_ptr->set_joint_matrixes(m_joint_Matrixes);
	simu_robot_ptr->start();
}

void repository_robot::init_kine_from_database(QString robot_name)
{
	CRobotDH_Database db_tool(robot_name);
	m_dh_para = db_tool.queryDHByName(robot_name);

	kine_tool_ptr = std::make_shared<CRobotKinematics_qrl>();
	//kine_tool_ptr->setBaseMatrix(m_base_matrix);
	m_joint_init_angles = kine_tool_ptr->initialDH(m_dh_para);
	m_joint_angles = m_joint_init_angles;

	m_joint_Matrixes = kine_tool_ptr->normal_solution(m_joint_angles);

	(*inner_transform_) = m_joint_Matrixes.m_base.get_inverse_matrix() * m_joint_Matrixes.m_hand;
}

void repository_robot::init_dyna_from_database(QString robot_name)
{
	dyna_tool_ptr = std::make_shared<CRobotDynamics_Interface>();
}

void repository_robot::simulate()
{
	simu_robot_ptr->set_if_update(false);
	
	simu_robot_ptr->set_joint_matrixes(m_joint_Matrixes);

	simu_robot_ptr->set_if_update(true);
}

void repository_robot::on_transform_update()
{
	transform_matrix_ptr father_f = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr l_f = std::make_shared<CRobotMatrix>();
	l_f = this->get_local_transform();

	m_joint_Matrixes.m_base = (*father_f) * (*l_f);
	kine_tool_ptr->setBaseMatrix(m_joint_Matrixes.m_base);
	m_joint_Matrixes = kine_tool_ptr->normal_solution(m_joint_angles);

	simulate();
	//CAMToolsQiPlugin::renderer_ptr_->GetVTKWindow()->Render();
}

void repository_robot::showDemonstrator()
{
	//QString qname = QString::fromLocal8Bit(name_.c_str());
	//demon_tool_ptr = std::make_shared<CFormDemonstrator>(nullptr, this);
	demon_tool_ptr->show();
}

void repository_robot::setDemonstrator(PTR_FormInterfaceBase _demon_controller)
{
	demon_tool_ptr = _demon_controller;
}

CRobotMatrix repository_robot::getEndMatrix()
{
	return m_joint_Matrixes.m_hand;
}

void repository_robot::orderMove(CRobotParaJoints _order)
{
	QWriteLocker writeLocker(&(*m_lock));

	m_joint_angles = _order;
	m_joint_Matrixes = kine_tool_ptr->normal_solution(m_joint_angles);
	//重要更新代码
	(*inner_transform_) = m_joint_Matrixes.m_base.get_inverse_matrix() * m_joint_Matrixes.m_hand;
	simulate();
}

void repository_robot::orderMove(CRobotMatrix _order)
{
	QWriteLocker writeLocker(&(*m_lock));

	CRobotParaJoints joints_output;
	bool res = kine_tool_ptr->inverse_solution(_order, m_joint_angles, joints_output);

	if (res)
	{
		m_joint_angles = joints_output;
		m_joint_Matrixes = kine_tool_ptr->normal_solution(m_joint_angles);
		//重要更新代码
		(*inner_transform_) = m_joint_Matrixes.m_base.get_inverse_matrix() * m_joint_Matrixes.m_hand;
		simulate();
	}
}

void repository_robot::orderMoveBase(CRobotMatrix _order)
{
	QWriteLocker writeLocker(&(*m_lock));

	CRobotParaJoints joints_output;

	CRobotMatrix m_r = _order.GetRobotRotationMatrix();
	CRobotMatrix m_t = _order.GetRobotTranslateMatrix();

	CRobotMatrix _m;
	_m = m_t * (m_joint_Matrixes.m_hand.GetRobotTranslateMatrix());
	_m = _m  * m_r;
	_m = _m  * m_joint_Matrixes.m_hand.GetRobotRotationMatrix();

	bool res = kine_tool_ptr->inverse_solution(_m, m_joint_angles, joints_output);

	if (res)
	{
		m_joint_angles = joints_output;
		m_joint_Matrixes = kine_tool_ptr->normal_solution(m_joint_angles);
		//重要更新代码
		(*inner_transform_) = m_joint_Matrixes.m_base.get_inverse_matrix() * m_joint_Matrixes.m_hand;
		simulate();
	}
}

void repository_robot::orderMoveBase(CRobotParaEuler _order)
{

}

void repository_robot::orderMoveEnd(CRobotMatrix _order)
{
	QWriteLocker writeLocker(&(*m_lock));

	CRobotParaJoints joints_output;
	bool res = kine_tool_ptr->inverse_solution(m_joint_Matrixes.m_hand * _order, m_joint_angles, joints_output);

	if (res)
	{
		m_joint_angles = joints_output;
		m_joint_Matrixes = kine_tool_ptr->normal_solution(m_joint_angles);
		//重要更新代码
		(*inner_transform_) = m_joint_Matrixes.m_base.get_inverse_matrix() * m_joint_Matrixes.m_hand;
		simulate();
	}
}

void repository_robot::orderMoveEnd(CRobotParaEuler _order)
{

}

void repository_robot::orderMoveRef(CRobotMatrix _order)
{

}

void repository_robot::orderMoveRef(CRobotParaEuler _order)
{

}

void repository_robot::showFrame(int _id, bool _if_visiable)
{
	simu_robot_ptr->set_joint_frame_visiable(_id, _if_visiable);
}

void repository_robot::slotInitializeDone()
{
	on_transform_update();
	timer_ptr->start(timer_period);
}

void repository_robot::setCollisionDetectObject(std::vector<std::shared_ptr<CFCLObject>> _colision_objects)
{
	simu_robot_ptr->updateCollisionObject(_colision_objects);
}

void repository_robot::slotOnTimerOut()
{
	QReadLocker readLocker(&(*m_lock));
	// 更新速度
	for (int i = 0; i < 6; i++)
	{
		m_joint_velocity_last[i] = m_joint_velocity[i];
	}

	for (int i = 0; i < 6; i++)
	{
		// 计算速度
		m_joint_velocity[i] = (m_joint_angles.joint[i] - m_joint_angles_last.joint[i]) * 1000 / ((double)timer_period);

		// 计算加速度
		m_joint_acceleration[i] = (m_joint_velocity[i] - m_joint_velocity_last[i]) * 1000 / ((double)timer_period);
	}

	// 更新位置
	m_joint_angles_last = m_joint_angles;

	on_transform_update();
}

