#include "stdafx.h"
#include "CFormSetMachineNode.h"
#include "repository_machineNode.h"
#include "defines_typedef.h"

CFormSetMachineNode::CFormSetMachineNode(QWidget* parent, robot_component* _cobject/*QWidget *parent*/)
	//: QWidget(parent)
{
	ui.setupUi(this);

	ctl_object = new repository_machineNode();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();
	ui.lineEdit_NodeName->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
	setInitial();
}

CFormSetMachineNode::~CFormSetMachineNode()
{}

void CFormSetMachineNode::setInitial()
{
	transform_matrix_ptr _local_m = ctl_object->get_local_transform(); 
	CRobotParaEuler euler = _local_m->GetRobotEuler();

	ui.lineEdit_X->setText(QString::number(euler.x_, 'f', 2));
	ui.lineEdit_Y->setText(QString::number(euler.y_, 'f', 2));
	ui.lineEdit_Z->setText(QString::number(euler.z_, 'f', 2));
	ui.lineEdit_Rx->setText(QString::number(euler.rx_, 'f', 2));
	ui.lineEdit_Ry->setText(QString::number(euler.ry_, 'f', 2));
	ui.lineEdit_Rz->setText(QString::number(euler.rz_, 'f', 2));

	ui.lineEdit_X_Now->setText(QString::number(static_cast<repository_machineNode*>(ctl_object)->get_initial_postion(), 'f', 2));
	ui.lineEdit_X_Pos->setText(QString::number(static_cast<repository_machineNode*>(ctl_object)->get_limit_pos(), 'f', 2));
	ui.lineEdit_X_Neg->setText(QString::number(static_cast<repository_machineNode*>(ctl_object)->get_limit_neg(), 'f', 2));
}

void CFormSetMachineNode::slotSetDone()
{
	double _x = ui.lineEdit_X->text().toDouble();
	double _y = ui.lineEdit_Y->text().toDouble();
	double _z = ui.lineEdit_Z->text().toDouble();
	double _rx = ui.lineEdit_Rx->text().toDouble();
	double _ry = ui.lineEdit_Ry->text().toDouble();
	double _rz = ui.lineEdit_Rz->text().toDouble();

	double _p_now  = ui.lineEdit_X_Now->text().toDouble();
	double _p_limP = ui.lineEdit_X_Pos->text().toDouble();
	double _p_limN = ui.lineEdit_X_Neg->text().toDouble();

	InfoSetting _input_setting;

	_input_setting.trans_from_last.setValue(_x, _y, _z, _rx, _ry, _rz);
	_input_setting.current_pos = _p_now;
	_input_setting.limit_pos = _p_limP;
	_input_setting.limit_neg = _p_limN;

	static_cast<repository_machineNode*>(ctl_object)->set_InitialState(_input_setting);
}
