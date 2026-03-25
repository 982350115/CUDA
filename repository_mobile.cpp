#include "stdafx.h"
#include "defines_icon.h"
#include "repository_mobile.h"
#include "command_concrete.h"
#include "CAMToolsQiPlugin.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"

repository_mobile::repository_mobile()
{
	name_ = "新移动基座";
	type_name_ = "mobile";
	icon_string_ = BASE_ICON;

	std::shared_ptr<command_mobile> c = std::make_shared<command_mobile>();
	set_command(c);
	
}
repository_mobile::~repository_mobile()
{

}

void repository_mobile::initialize(QString robot_name)
{
	// 1. 设置名字，根据名字读DH数据库
	name_ = std::string(robot_name.toLocal8Bit());
	QString qname = QString::fromLocal8Bit(name_.c_str());

	QString filePath;
	filePath = "../../Model/Mobile/" + robot_name + "/" + robot_name + ".mobile";
	QDir dir(filePath);

	mobile_Record = new CMobileRecord(nullptr);
	mobile_Record->deserializeData(filePath);

	// 2. 根据数据库设置运动学
	//init_kine_from_database(qname);
	//init_dyna_from_database(qname);

	// 3. 创造仿真对象
	create_simu_robot(mobile_Record);

	on_transform_update();
}

void repository_mobile::set_kinematics(PTR_RobotKinematics_Interface _kine_ptr)
{

}

void repository_mobile::simulate()
{
	// 更新图形
	simu_mobile_ptr->set_if_update(false);

	simu_mobile_ptr->set_mobile_matrixes(m_mobile_current_matrix);

	updateSubSystem();

	simu_mobile_ptr->set_if_update(true);

	// 更新模型local位置
	//transform_matrix_ptr trans_p_g = this->get_parent()->get_global_transform();
	//transform_matrix_ptr trans_s_l = std::make_shared<CRobotMatrix>();
	//*(trans_s_l) = trans_p_g->get_inverse_matrix() * m_mobile_current_matrix;
	//this->set_local_transform(trans_s_l);
}

void repository_mobile::on_transform_update()
{
	transform_matrix_ptr father_f = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr l_f = std::make_shared<CRobotMatrix>();
	l_f = this->get_local_transform();

	m_mobile_current_matrix = (*father_f) * (*l_f);
	
	simu_mobile_ptr->set_mobile_matrixes(m_mobile_current_matrix);

	simulate();
}

void repository_mobile::showDemonstrator()
{
	demon_tool_ptr->show();
}

void repository_mobile::setDemonstrator(PTR_FormInterfaceBase _demon_controller)
{
	demon_tool_ptr = _demon_controller;
}

void repository_mobile::orderMove(CRobotParaJoints _order)
{

}

void repository_mobile::orderMoveBase(CRobotMatrix _order)
{
	CRobotMatrix m_r = _order.GetRobotRotationMatrix();
	CRobotMatrix m_t = _order.GetRobotTranslateMatrix();

	CRobotMatrix _m;
	_m = m_t * (m_mobile_current_matrix.GetRobotTranslateMatrix());
	_m = _m * m_r;
	m_mobile_current_matrix = _m * m_mobile_current_matrix.GetRobotRotationMatrix();

	// 重要代码
	(*inner_transform_) = m_mobile_initial_matrix.get_inverse_matrix() * m_mobile_current_matrix;

	simulate();
}

void repository_mobile::orderMoveBase(CRobotParaEuler _order)
{

}

void repository_mobile::orderMoveEnd(CRobotMatrix _order)
{
	m_mobile_current_matrix = m_mobile_current_matrix * _order;

	// 重要代码
	(*inner_transform_) = m_mobile_initial_matrix.get_inverse_matrix() * m_mobile_current_matrix;

	simulate();
}

void repository_mobile::orderMoveEnd(CRobotParaEuler _order)
{

}

void repository_mobile::orderMoveRef(CRobotMatrix _order)
{

}

void repository_mobile::orderMoveRef(CRobotParaEuler _order)
{

}

freedom_def repository_mobile::getFreedom()
{
	return mobile_Record->dof_;
}

std::vector<CRobotMatrix> repository_mobile::getFlanges()
{
	std::vector<CRobotMatrix> res;

	int num = mobile_Record->franges_.size();
	for (int i = 0; i < num; i++)
	{
		CRobotParaEuler one_para = mobile_Record->franges_.at(i);

		CRobotMatrix one_m;
		one_m.SetRobotMatrix(one_para.x_, one_para.y_, one_para.z_, one_para.rz_, one_para.ry_, one_para.rx_);

		res.push_back(one_m);
	}

	return res;
}

void repository_mobile::create_simu_robot(CMobileRecord* _mobile)
{
	simu_mobile_ptr = std::make_shared<repository_mobile_simuThread>(nullptr, _mobile);

	connect(&(*simu_mobile_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));

	simu_mobile_ptr->set_mobile_matrixes(m_mobile_current_matrix);
	simu_mobile_ptr->start();
}

void repository_mobile::init_kine_from_database(QString mobile_name)
{

}

void repository_mobile::init_dyna_from_database(QString mobile_name)
{

}