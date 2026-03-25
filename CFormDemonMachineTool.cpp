#include "stdafx.h"
#include "CFormDemonMachineTool.h"
#include "repository_robot.h"
#include "repository_machineTool.h"
#include "repository_machineNode.h"
#include "repository_machineNode_X.h"

CFormDemonMachineTool::CFormDemonMachineTool(QWidget* parent, robot_component* _cobject/*QWidget *parent*/)
	//: QWidget(parent)
{
	ui.setupUi(this);
	ctl_object = new repository_robot();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();
	ui.lineEdit_Name_2->setText(QString::fromUtf8(ctl_object->get_name().c_str()));

	initSetColors();
	initSetParameters();
}

CFormDemonMachineTool::~CFormDemonMachineTool()
{}

void CFormDemonMachineTool::initSetParameters()
{
	ui.comboBox_whichCoord->addItem("机床坐标系");
	ui.comboBox_whichCoord->addItem("工件坐标系");
	ui.comboBox_whichCoord->addItem("参考坐标系");
	ui.comboBox_whichCoord->setCurrentIndex(0);


	PTR_repository_machineNode part_ = std::make_shared<repository_machineNode>();
	bool res = static_cast<repository_machineTool*>(ctl_object)->getEntity_X(part_);
	if (res)
	{
		ui.label_X_max->setDisabled(false);
		ui.label_X_min->setDisabled(false);
		ui.HScrollBar_X->setDisabled(false);
		ui.HScrollBar_X->setDisabled(false);
		ui.lineEdit_X->setDisabled(false);

		ui.label_X_max->setText(QString::number(part_->get_limit_pos(), 'f', 2));
		ui.label_X_min->setText(QString::number(part_->get_limit_neg(), 'f', 2));
		ui.HScrollBar_X->setSingleStep(1);
		ui.HScrollBar_X->setRange((INT)(part_->get_limit_neg()), (INT)(part_->get_limit_pos()));
		ui.HScrollBar_X->setSliderPosition((INT)part_->get_current_postion());
		ui.lineEdit_X->setText(QString::number(part_->get_current_postion(), 'f', 2));
	} 
	else
	{
		ui.label_X_max->setDisabled(true);
		ui.label_X_min->setDisabled(true);
		ui.HScrollBar_X->setDisabled(true);
		ui.HScrollBar_X->setDisabled(true);
		ui.lineEdit_X->setDisabled(true);
	}

	res = static_cast<repository_machineTool*>(ctl_object)->getEntity_Y(part_);
	if (res)
	{
		ui.label_Y_max->setDisabled(false);
		ui.label_Y_min->setDisabled(false);
		ui.HScrollBar_Y->setDisabled(false);
		ui.HScrollBar_Y->setDisabled(false);
		ui.lineEdit_Y->setDisabled(false);

		ui.label_Y_max->setText(QString::number(part_->get_limit_pos(), 'f', 2));
		ui.label_Y_min->setText(QString::number(part_->get_limit_neg(), 'f', 2));
		ui.HScrollBar_Y->setSingleStep(1);
		ui.HScrollBar_Y->setRange((INT)(part_->get_limit_neg()), (INT)(part_->get_limit_pos()));
		ui.HScrollBar_Y->setSliderPosition((INT)part_->get_current_postion());
		ui.lineEdit_Y->setText(QString::number(part_->get_current_postion(), 'f', 2));
	}
	else
	{
		ui.label_Y_max->setDisabled(true);
		ui.label_Y_min->setDisabled(true);
		ui.HScrollBar_Y->setDisabled(true);
		ui.HScrollBar_Y->setDisabled(true);
		ui.lineEdit_Y->setDisabled(true);
	}

	res = static_cast<repository_machineTool*>(ctl_object)->getEntity_Z(part_);
	if (res)
	{
		ui.label_Z_max->setDisabled(false);
		ui.label_Z_min->setDisabled(false);
		ui.HScrollBar_Z->setDisabled(false);
		ui.HScrollBar_Z->setDisabled(false);
		ui.lineEdit_Z->setDisabled(false);

		ui.label_Z_max->setText(QString::number(part_->get_limit_pos(), 'f', 2));
		ui.label_Z_min->setText(QString::number(part_->get_limit_neg(), 'f', 2));
		ui.HScrollBar_Z->setSingleStep(1);
		ui.HScrollBar_Z->setRange((INT)(part_->get_limit_neg()), (INT)(part_->get_limit_pos()));
		ui.HScrollBar_Z->setSliderPosition((INT)part_->get_current_postion());
		ui.lineEdit_Z->setText(QString::number(part_->get_current_postion(), 'f', 2));
	}
	else
	{
		ui.label_Z_max->setDisabled(true);
		ui.label_Z_min->setDisabled(true);
		ui.HScrollBar_Z->setDisabled(true);
		ui.HScrollBar_Z->setDisabled(true);
		ui.lineEdit_Z->setDisabled(true);
	}

	res = static_cast<repository_machineTool*>(ctl_object)->getEntity_A(part_);
	if (res)
	{
		ui.label_A_max->setDisabled(false);
		ui.label_A_min->setDisabled(false);
		ui.HScrollBar_A->setDisabled(false);
		ui.HScrollBar_A->setDisabled(false);
		ui.lineEdit_A->setDisabled(false);

		ui.label_A_max->setText(QString::number(part_->get_limit_pos(), 'f', 2));
		ui.label_A_min->setText(QString::number(part_->get_limit_neg(), 'f', 2));
		ui.HScrollBar_A->setSingleStep(1);
		ui.HScrollBar_A->setRange((INT)(part_->get_limit_neg()), (INT)(part_->get_limit_pos()));
		ui.HScrollBar_A->setSliderPosition((INT)part_->get_current_postion());
		ui.lineEdit_A->setText(QString::number(part_->get_current_postion(), 'f', 2));
	}
	else
	{
		ui.label_A_max->setDisabled(true);
		ui.label_A_min->setDisabled(true);
		ui.HScrollBar_A->setDisabled(true);
		ui.HScrollBar_A->setDisabled(true);
		ui.lineEdit_A->setDisabled(true);
	}

	res = static_cast<repository_machineTool*>(ctl_object)->getEntity_B(part_);
	if (res)
	{
		ui.label_B_max->setDisabled(false);
		ui.label_B_min->setDisabled(false);
		ui.HScrollBar_B->setDisabled(false);
		ui.HScrollBar_B->setDisabled(false);
		ui.lineEdit_B->setDisabled(false);

		ui.label_B_max->setText(QString::number(part_->get_limit_pos(), 'f', 2));
		ui.label_B_min->setText(QString::number(part_->get_limit_neg(), 'f', 2));
		ui.HScrollBar_B->setSingleStep(1);
		ui.HScrollBar_B->setRange((INT)(part_->get_limit_neg()), (INT)(part_->get_limit_pos()));
		ui.HScrollBar_B->setSliderPosition((INT)part_->get_current_postion());
		ui.lineEdit_B->setText(QString::number(part_->get_current_postion(), 'f', 2));
	}
	else
	{
		ui.label_B_max->setDisabled(true);
		ui.label_B_min->setDisabled(true);
		ui.HScrollBar_B->setDisabled(true);
		ui.HScrollBar_B->setDisabled(true);
		ui.lineEdit_B->setDisabled(true);
	}

	res = static_cast<repository_machineTool*>(ctl_object)->getEntity_C(part_);
	if (res)
	{
		ui.label_C_max->setDisabled(false);
		ui.label_C_min->setDisabled(false);
		ui.HScrollBar_C->setDisabled(false);
		ui.HScrollBar_C->setDisabled(false);
		ui.lineEdit_C->setDisabled(false);

		ui.label_C_max->setText(QString::number(part_->get_limit_pos(), 'f', 2));
		ui.label_C_min->setText(QString::number(part_->get_limit_neg(), 'f', 2));
		ui.HScrollBar_C->setSingleStep(1);
		ui.HScrollBar_C->setRange((INT)(part_->get_limit_neg()), (INT)(part_->get_limit_pos()));
		ui.HScrollBar_C->setSliderPosition((INT)part_->get_current_postion());
		ui.lineEdit_C->setText(QString::number(part_->get_current_postion(), 'f', 2));
	}
	else
	{
		ui.label_C_max->setDisabled(true);
		ui.label_C_min->setDisabled(true);
		ui.HScrollBar_C->setDisabled(true);
		ui.HScrollBar_C->setDisabled(true);
		ui.lineEdit_C->setDisabled(true);
	}

	//ui.dial_move->setWrapping(true);
	//ui.dial_move->setMinimum(dial_min);
	//ui.dial_move->setMaximum(dial_max);
}

void CFormDemonMachineTool::initSetColors()
{
	ui.lineEdit_T2F1_2->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2B1_2->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_T2B1_2->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");

	ui.lineEdit_T2F2_2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2B2_2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_T2B2_2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");

	ui.lineEdit_T2F3_2->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_R2B3_2->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_T2B3_2->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");

	ui.lineEdit_T2F4_2->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_R2B4_2->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_T2B4_2->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");

	ui.lineEdit_T2F5_2->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2B5_2->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_T2B5_2->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");

	ui.lineEdit_T2F6_2->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2B6_2->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_T2B6_2->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
}

void CFormDemonMachineTool::updateParameters()
{

}

void CFormDemonMachineTool::slotSliderMoveX(int _val)
{
	int val = ui.HScrollBar_X->value();
	double f_val = (double)val;
	ui.lineEdit_X->setText(QString::number(f_val, 'f', 2));

	joints_now.info[0] = f_val;
	static_cast<repository_machineTool*>(ctl_object)->tree_sendMoveInfos(joints_now);
}

void CFormDemonMachineTool::slotSliderMoveY(int _val)
{
	int val = ui.HScrollBar_Y->value();
	double f_val = (double)val;
	ui.lineEdit_Y->setText(QString::number(f_val, 'f', 2));

	joints_now.info[1] = f_val;
	static_cast<repository_machineTool*>(ctl_object)->tree_sendMoveInfos(joints_now);
}

void CFormDemonMachineTool::slotSliderMoveZ(int _val)
{
	int val = ui.HScrollBar_Z->value();
	double f_val = (double)val;
	ui.lineEdit_Z->setText(QString::number(f_val, 'f', 2));

	joints_now.info[2] = f_val;
	static_cast<repository_machineTool*>(ctl_object)->tree_sendMoveInfos(joints_now);
}

void CFormDemonMachineTool::slotSliderMoveA(int _val)
{
	int val = ui.HScrollBar_A->value();
	double f_val = (double)val;
	ui.lineEdit_A->setText(QString::number(f_val, 'f', 2));

	joints_now.info[3] = f_val;
	static_cast<repository_machineTool*>(ctl_object)->tree_sendMoveInfos(joints_now);
}

void CFormDemonMachineTool::slotSliderMoveB(int _val)
{
	int val = ui.HScrollBar_B->value();
	double f_val = (double)val;
	ui.lineEdit_B->setText(QString::number(f_val, 'f', 2));

	joints_now.info[4] = f_val;
	static_cast<repository_machineTool*>(ctl_object)->tree_sendMoveInfos(joints_now);
}

void CFormDemonMachineTool::slotSliderMoveC(int _val)
{
	int val = ui.HScrollBar_C->value();
	double f_val = (double)val;
	ui.lineEdit_C->setText(QString::number(f_val, 'f', 2));

	joints_now.info[5] = f_val;
	static_cast<repository_machineTool*>(ctl_object)->tree_sendMoveInfos(joints_now);
}

void CFormDemonMachineTool::slotMoveBack()
{
	//CRobotParaJoints init_joints = static_cast<repository_robot*>(ctl_object)->getInitJoints();

	//joints_now = init_joints;

	//ui.lineEdit_X->setText(QString::number(init_joints.joint[0], 'f', 2));
	//ui.lineEdit_Y->setText(QString::number(init_joints.joint[1], 'f', 2));
	//ui.lineEdit_Z->setText(QString::number(init_joints.joint[2], 'f', 2));
	//ui.lineEdit_A->setText(QString::number(init_joints.joint[3], 'f', 2));
	//ui.lineEdit_B->setText(QString::number(init_joints.joint[4], 'f', 2));
	//ui.lineEdit_C->setText(QString::number(init_joints.joint[5], 'f', 2));

	//ui.HScrollBar_X->setSliderPosition((INT)init_joints.joint[0]);
	//ui.HScrollBar_Y->setSliderPosition((INT)init_joints.joint[1]);
	//ui.HScrollBar_Z->setSliderPosition((INT)init_joints.joint[2]);
	//ui.HScrollBar_A->setSliderPosition((INT)init_joints.joint[3]);
	//ui.HScrollBar_B->setSliderPosition((INT)init_joints.joint[4]);
	//ui.HScrollBar_C->setSliderPosition((INT)init_joints.joint[5]);

	//static_cast<repository_robot*>(ctl_object)->orderMove(init_joints);
}