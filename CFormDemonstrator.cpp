#include "stdafx.h"
#include "CFormDemonstrator.h"

#include "repository_robot.h"
#include "CRobotDH.h"
#include "CRobotParaJoints.h"

#include "CMobileRecord.h"

CFormDemonstrator::CFormDemonstrator(QWidget *parent, robot_component* _cobject/*, QString _robot_name*/)
	//: QWidget(parent)
{
	ui.setupUi(this);
	ctl_object = new repository_robot();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();

	ui.lineEdit_Name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
	initSetParameters();
	initSetColors();

	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = false;
	}

	
}

CFormDemonstrator::~CFormDemonstrator()
{
	//delete ctl_object;
}

void CFormDemonstrator::initSetColors()
{
	ui.lineEdit_T2F1->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2B1->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_T2B1->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");

	ui.lineEdit_T2F2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2B2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_T2B2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");

	ui.lineEdit_T2F3->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_R2B3->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_T2B3->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");

	ui.lineEdit_T2F4->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_R2B4->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_T2B4->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");

	ui.lineEdit_T2F5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2B5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_T2B5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");

	ui.lineEdit_T2F6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2B6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_T2B6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
}

void CFormDemonstrator::initSetParameters() 
{
	ui.comboBox_whichCoord->addItem("基座坐标系");
	ui.comboBox_whichCoord->addItem("工具坐标系");
	ui.comboBox_whichCoord->addItem("参考坐标系");
	ui.comboBox_whichCoord->setCurrentIndex(0);

	CRobotDH dh_para = static_cast<repository_robot*>(ctl_object)->getDH();
	for (int i =0; i < 6; i++)
	{
		limit_Max[i] = dh_para.DH_limit_Max[i];
		limit_Min[i] = dh_para.DH_limit_Min[i];
	}
	joints_now = static_cast<repository_robot*>(ctl_object)->getInitJoints();

	ui.label_J1_max->setText(QString::number(limit_Max[0], 'f', 2));
	ui.label_J2_max->setText(QString::number(limit_Max[1], 'f', 2));
	ui.label_J3_max->setText(QString::number(limit_Max[2], 'f', 2));
	ui.label_J4_max->setText(QString::number(limit_Max[3], 'f', 2));
	ui.label_J5_max->setText(QString::number(limit_Max[4], 'f', 2));
	ui.label_J6_max->setText(QString::number(limit_Max[5], 'f', 2));

	ui.label_J1_min->setText(QString::number(limit_Min[0], 'f', 2));
	ui.label_J2_min->setText(QString::number(limit_Min[1], 'f', 2));
	ui.label_J3_min->setText(QString::number(limit_Min[2], 'f', 2));
	ui.label_J4_min->setText(QString::number(limit_Min[3], 'f', 2));
	ui.label_J5_min->setText(QString::number(limit_Min[4], 'f', 2));
	ui.label_J6_min->setText(QString::number(limit_Min[5], 'f', 2));

	ui.HScrollBar_J1->setSingleStep(3);
	ui.HScrollBar_J2->setSingleStep(3);
	ui.HScrollBar_J3->setSingleStep(3);
	ui.HScrollBar_J4->setSingleStep(3);
	ui.HScrollBar_J5->setSingleStep(3);
	ui.HScrollBar_J6->setSingleStep(3);
	ui.HScrollBar_J1->setRange((INT)(limit_Min[0]), (INT)(limit_Max[0]));
	ui.HScrollBar_J2->setRange((INT)(limit_Min[1]), (INT)(limit_Max[1]));
	ui.HScrollBar_J3->setRange((INT)(limit_Min[2]), (INT)(limit_Max[2]));
	ui.HScrollBar_J4->setRange((INT)(limit_Min[3]), (INT)(limit_Max[3]));
	ui.HScrollBar_J5->setRange((INT)(limit_Min[4]), (INT)(limit_Max[4]));
	ui.HScrollBar_J6->setRange((INT)(limit_Min[5]), (INT)(limit_Max[5]));

	ui.HScrollBar_J1->setSliderPosition((INT)joints_now.joint[0]);
	ui.HScrollBar_J2->setValue((INT)joints_now.joint[1]);
	ui.HScrollBar_J3->setValue((INT)joints_now.joint[2]);
	ui.HScrollBar_J4->setValue((INT)joints_now.joint[3]);
	ui.HScrollBar_J5->setValue((INT)joints_now.joint[4]);
	ui.HScrollBar_J6->setValue((INT)joints_now.joint[5]);

	ui.lineEdit_J1->setText(QString::number(joints_now.joint[0], 'f', 2));
	ui.lineEdit_J2->setText(QString::number(joints_now.joint[1], 'f', 2));
	ui.lineEdit_J3->setText(QString::number(joints_now.joint[2], 'f', 2));
	ui.lineEdit_J4->setText(QString::number(joints_now.joint[3], 'f', 2));
	ui.lineEdit_J5->setText(QString::number(joints_now.joint[4], 'f', 2));
	ui.lineEdit_J6->setText(QString::number(joints_now.joint[5], 'f', 2));

	ui.dial_move->setWrapping(true);
	ui.dial_move->setMinimum(dial_min);
	ui.dial_move->setMaximum(dial_max);
}

void CFormDemonstrator::updateParameters()
{
	ui.lineEdit_J1->setText(QString::number(joints_now.joint[0], 'f', 2));
	ui.lineEdit_J2->setText(QString::number(joints_now.joint[1], 'f', 2));
	ui.lineEdit_J3->setText(QString::number(joints_now.joint[2], 'f', 2));
	ui.lineEdit_J4->setText(QString::number(joints_now.joint[3], 'f', 2));
	ui.lineEdit_J5->setText(QString::number(joints_now.joint[4], 'f', 2));
	ui.lineEdit_J6->setText(QString::number(joints_now.joint[5], 'f', 2));

	ui.HScrollBar_J1->setSliderPosition((INT)joints_now.joint[0]);
	ui.HScrollBar_J2->setSliderPosition((INT)joints_now.joint[1]);
	ui.HScrollBar_J3->setSliderPosition((INT)joints_now.joint[2]);
	ui.HScrollBar_J4->setSliderPosition((INT)joints_now.joint[3]);
	ui.HScrollBar_J5->setSliderPosition((INT)joints_now.joint[4]);
	ui.HScrollBar_J6->setSliderPosition((INT)joints_now.joint[5]);
}

void CFormDemonstrator::slotChangeCoordTool2Flank(QString _str) {}
void CFormDemonstrator::slotChangeCoordRefer2Base(QString _str) {}
void CFormDemonstrator::slotChangeUnitTool2Flank(int _id) {}
void CFormDemonstrator::slotChangeUnitRefer2Base(int _id) {}
void CFormDemonstrator::slotChangeUnitTool2Refer(int _id) {}
void CFormDemonstrator::slotChangeWhichCoord(int _id) {}

void CFormDemonstrator::slotSliderMoveJ1(int _val) 
{
	int val = ui.HScrollBar_J1->value();
	double f_val = (double)val;
	ui.lineEdit_J1->setText(QString::number(f_val, 'f', 2));

	joints_now.set_joint1(f_val);
	static_cast<repository_robot*>(ctl_object)->orderMove(joints_now);
}

void CFormDemonstrator::slotSliderMoveJ2(int _val) 
{
	int val = ui.HScrollBar_J2->value();
	double f_val = (double)val;
	ui.lineEdit_J2->setText(QString::number(f_val, 'f', 2));

	joints_now.set_joint2(f_val);
	static_cast<repository_robot*>(ctl_object)->orderMove(joints_now);
}

void CFormDemonstrator::slotSliderMoveJ3(int _val) 
{
	int val = ui.HScrollBar_J3->value();
	double f_val = (double)val;
	ui.lineEdit_J3->setText(QString::number(f_val, 'f', 2));

	joints_now.set_joint3(f_val);
	static_cast<repository_robot*>(ctl_object)->orderMove(joints_now);
}

void CFormDemonstrator::slotSliderMoveJ4(int _val) 
{
	int val = ui.HScrollBar_J4->value();
	double f_val = (double)val;
	ui.lineEdit_J4->setText(QString::number(f_val, 'f', 2));

	joints_now.set_joint4(f_val);
	static_cast<repository_robot*>(ctl_object)->orderMove(joints_now);
}

void CFormDemonstrator::slotSliderMoveJ5(int _val) 
{
	int val = ui.HScrollBar_J5->value();
	double f_val = (double)val;
	ui.lineEdit_J5->setText(QString::number(f_val, 'f', 2));

	joints_now.set_joint5(f_val);
	static_cast<repository_robot*>(ctl_object)->orderMove(joints_now);
}

void CFormDemonstrator::slotSliderMoveJ6(int _val) 
{
	int val = ui.HScrollBar_J6->value();
	double f_val = (double)val;
	ui.lineEdit_J6->setText(QString::number(f_val, 'f', 2));

	joints_now.set_joint6(f_val);
	static_cast<repository_robot*>(ctl_object)->orderMove(joints_now);
}

void CFormDemonstrator::slotMoveBack()
{
	CRobotParaJoints init_joints = static_cast<repository_robot*>(ctl_object)->getInitJoints();

	joints_now = init_joints;

	ui.lineEdit_J1->setText(QString::number(init_joints.joint[0], 'f', 2));
	ui.lineEdit_J2->setText(QString::number(init_joints.joint[1], 'f', 2));
	ui.lineEdit_J3->setText(QString::number(init_joints.joint[2], 'f', 2));
	ui.lineEdit_J4->setText(QString::number(init_joints.joint[3], 'f', 2));
	ui.lineEdit_J5->setText(QString::number(init_joints.joint[4], 'f', 2));
	ui.lineEdit_J6->setText(QString::number(init_joints.joint[5], 'f', 2));

	ui.HScrollBar_J1->setSliderPosition((INT)init_joints.joint[0]);
	ui.HScrollBar_J2->setSliderPosition((INT)init_joints.joint[1]);
	ui.HScrollBar_J3->setSliderPosition((INT)init_joints.joint[2]);
	ui.HScrollBar_J4->setSliderPosition((INT)init_joints.joint[3]);
	ui.HScrollBar_J5->setSliderPosition((INT)init_joints.joint[4]);
	ui.HScrollBar_J6->setSliderPosition((INT)init_joints.joint[5]);

	static_cast<repository_robot*>(ctl_object)->orderMove(init_joints);
}

void CFormDemonstrator::slotReferenceFrame(int _val)
{

}

void CFormDemonstrator::slotRadioX(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[0] = 1;
}

void CFormDemonstrator::slotRadioY(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[1] = 1;
}

void CFormDemonstrator::slotRadioZ(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[2] = 1;
}

void CFormDemonstrator::slotRadioRX(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[3] = 1;
}

void CFormDemonstrator::slotRadioRY(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[4] = 1;
}

void CFormDemonstrator::slotRadioRZ(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[5] = 1;
}

void CFormDemonstrator::slotDialMove(int _val) 
{
	int move_val = _val - dial_last_val;

	if (double(move_val) > fabs(double(dial_max - dial_min)*0.9))
	{
		int n = std::round(double(move_val) / double(dial_max - dial_min));
		_val = _val - dial_max*n;
	}

	if (double(move_val) < -1* fabs(double(dial_max - dial_min)*0.9))
	{
		int n = std::round(double(move_val) / double(dial_max - dial_min));
		_val = _val + dial_max*n;
	}

	move_val = _val - dial_last_val;
	dial_last_val = _val;

	//ui.lineEdit_J1->setText(QString::number(_val, 'f', 2));
	//ui.lineEdit_J2->setText(QString::number(dial_last_val, 'f', 2));

	double val[6] = {0};
	for (int i = 0; i < 6; i++)
	{
		val[i] = radio_states[i] * (double)move_val * 5;
	}

	CRobotMatrix _m;
	_m.SetRobotMatrix(val[0], val[1], val[2], val[3], val[4], val[5]);

	int frameIndex_ = ui.comboBox_whichCoord->currentIndex();

	if (frameIndex_ == 0)
	{
		static_cast<repository_robot*>(ctl_object)->orderMoveBase(_m);
	}
	else if (frameIndex_ == 1)
	{
		static_cast<repository_robot*>(ctl_object)->orderMoveEnd(_m);
	}
	else if (frameIndex_ == 2)
	{

	}
	else
	{

	}

	//更新显示对话框坐标
	joints_now = static_cast<repository_robot*>(ctl_object)->getCureJoints();

	updateParameters();
}

void CFormDemonstrator::slotDialPressed()
{
	disconnect(ui.HScrollBar_J1, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ1(int)));
	disconnect(ui.HScrollBar_J2, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ2(int)));
	disconnect(ui.HScrollBar_J3, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ3(int)));
	disconnect(ui.HScrollBar_J4, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ4(int)));
	disconnect(ui.HScrollBar_J5, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ5(int)));
	disconnect(ui.HScrollBar_J6, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ6(int)));
}

void CFormDemonstrator::slotDialReleased()
{
	connect(ui.HScrollBar_J1, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ1(int)));
	connect(ui.HScrollBar_J2, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ2(int)));
	connect(ui.HScrollBar_J3, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ3(int)));
	connect(ui.HScrollBar_J4, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ4(int)));
	connect(ui.HScrollBar_J5, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ5(int)));
	connect(ui.HScrollBar_J6, SIGNAL(actionTriggered(int)), this, SLOT(slotSliderMoveJ6(int)));
}

void CFormDemonstrator::slotCoordNone(bool _yOrN) 
{
	//static_cast<repository_robot*>(ctl_object)->showFrame(0, _yOrN);
}

void CFormDemonstrator::slotCoordBase(bool _yOrN)
{
	static_cast<repository_robot*>(ctl_object)->showFrame(0, _yOrN);
}

void CFormDemonstrator::slotCoordTool(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(7, _yOrN);
}

void CFormDemonstrator::slotCoordRefer(bool _yOrN) {}
void CFormDemonstrator::slotCoordFlank(bool _yOrN) {}

void CFormDemonstrator::slotCoordJ1(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(1, _yOrN);
}

void CFormDemonstrator::slotCoordJ2(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(2, _yOrN);
}

void CFormDemonstrator::slotCoordJ3(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(3, _yOrN);
}

void CFormDemonstrator::slotCoordJ4(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(4, _yOrN);
}

void CFormDemonstrator::slotCoordJ5(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(5, _yOrN);
}

void CFormDemonstrator::slotCoordJ6(bool _yOrN) 
{
	static_cast<repository_robot*>(ctl_object)->showFrame(6, _yOrN);
}
