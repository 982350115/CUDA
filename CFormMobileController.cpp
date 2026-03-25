#include "stdafx.h"
#include "CFormMobileController.h"
#include "repository_mobile.h"

CFormMobileController::CFormMobileController(QWidget *parent, robot_component* _cobject)
	//: QWidget(parent)
{
	ui.setupUi(this);

	ctl_object = new repository_mobile();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();

	ui.lineEdit_Name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
	initSetParameters();
	initSetColors();

	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = false;
	}

	timer_ptr = std::make_shared<QTimer>();
	connect(&(*timer_ptr), SIGNAL(timeout()), this, SLOT(slotOnTimerOut()));
}

CFormMobileController::~CFormMobileController()
{}

void CFormMobileController::initSetParameters()
{
	ui.comboBox_whichCoord->addItem("基座坐标系");
	ui.comboBox_whichCoord->addItem("移动坐标系");
	ui.comboBox_whichCoord->addItem("参考坐标系");
	ui.comboBox_whichCoord->setCurrentIndex(0);

	ui.dial_move->setWrapping(true);
	ui.dial_move->setMinimum(dial_min);
	ui.dial_move->setMaximum(dial_max);

	freedom_def freedom_ = static_cast<repository_mobile*>(ctl_object)->getFreedom();

	if (freedom_.x_)
	{
		ui.radioBt_move_x->setEnabled(true);
	}
	else
	{
		ui.radioBt_move_x->setEnabled(false);
	}

	if (freedom_.y_)
	{
		ui.radioBt_move_y->setEnabled(true);
	}
	else
	{
		ui.radioBt_move_y->setEnabled(false);
	}

	if (freedom_.z_)
	{
		ui.radioBt_move_z->setEnabled(true);
	}
	else
	{
		ui.radioBt_move_z->setEnabled(false);
	}
	
	if (freedom_.rx_)
	{
		ui.radioBt_move_rx->setEnabled(true);
	}
	else
	{
		ui.radioBt_move_rx->setEnabled(false);
	}

	if (freedom_.ry_)
	{
		ui.radioBt_move_ry->setEnabled(true);
	}
	else
	{
		ui.radioBt_move_ry->setEnabled(false);
	}

	if (freedom_.rz_)
	{
		ui.radioBt_move_rz->setEnabled(true);
	}
	else
	{
		ui.radioBt_move_rz->setEnabled(false);
	}
}

void CFormMobileController::initSetColors()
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

void CFormMobileController::slotMoveBack()
{

}

void CFormMobileController::slotReferenceFrame(int _val)
{

}

void CFormMobileController::slotRadioX(bool  _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[0] = 1;
}

void CFormMobileController::slotRadioY(bool  _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[1] = 1;
}

void CFormMobileController::slotRadioZ(bool  _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[2] = 1;
}

void CFormMobileController::slotRadioRX(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[3] = 1;
}

void CFormMobileController::slotRadioRY(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[4] = 1;
}

void CFormMobileController::slotRadioRZ(bool _sta)
{
	for (int i = 0; i < 6; i++)
	{
		radio_states[i] = 0;
	}
	radio_states[5] = 1;
}

void CFormMobileController::slotDialMove(int _val)
{
	int move_val = _val - dial_last_val;

	//ui.lineEdit_T2F1->setText(QString::number(move_val));

	if (double(move_val) > double(dial_max - dial_min) * 0.9)           // 负向加圈
	{
		move_val = move_val - (dial_max - dial_min);
	}

	if (double(move_val) < -1 * double(dial_max - dial_min) * 0.9)      // 正向加圈
	{
		move_val = move_val + (dial_max - dial_min);
	}

	//ui.lineEdit_R2B1->setText(QString::number(move_val));

	dial_last_val = _val;

	double val[6] = { 0 };
	for (int i = 0; i < 6; i++)
	{
		val[i] = radio_states[i] * (double)move_val * 5;
	}

	CRobotMatrix _m;
	_m.SetRobotMatrix(val[0], val[1], val[2], val[3], val[4], val[5]);

	int frameIndex_ = ui.comboBox_whichCoord->currentIndex();

	if (frameIndex_ == 0)
	{
		static_cast<repository_mobile*>(ctl_object)->orderMoveBase(_m);
	}
	else if (frameIndex_ == 1)
	{
		static_cast<repository_mobile*>(ctl_object)->orderMoveEnd(_m);
	}
	else if (frameIndex_ == 2)
	{

	}
	else
	{

	}

	//更新显示对话框坐标
	//joints_now = static_cast<repository_mobile*>(ctl_object)->getCureJoints();
}

void CFormMobileController::slotCoordNone(bool _yOrN)
{

}

void CFormMobileController::slotCoordBase(bool _yOrN)
{

}

void CFormMobileController::slotCoordTool(bool _yOrN)
{

}

void CFormMobileController::slotCoordRefer(bool _yOrN)
{

}
