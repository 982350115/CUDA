#include "stdafx.h"
#include "CFormHaptic.h"
#include "repository_robot.h"
#include "CRobotHapticComm.h"

CFormHaptic::CFormHaptic(QWidget* parent, robot_component* _cobject)
	//: QWidget(parent)
{
	ui.setupUi(this);
	ctl_object = new repository_robot();
	ctl_object = _cobject;

	ui.lineEdit_Name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));

	initSetColors();
	initSetParameters();

	timer_ptr = std::make_shared<QTimer>();
	connect(&(*timer_ptr), SIGNAL(timeout()), this, SLOT(slotOnTimerOut()));
}

CFormHaptic::~CFormHaptic()
{
	//delete ctl_object;
	//timer_ptr->stop();
}

void CFormHaptic::initSetColors()
{
	ui.lineEdit_T2F1->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2B1->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_T2B1->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");
	ui.lineEdit_Force_x->setStyleSheet("background-color: rgb(255, 85, 127);""color: rgb(85,85,127);");

	ui.lineEdit_T2F2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2B2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_T2B2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_Force_y->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");

	ui.lineEdit_T2F3->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_R2B3->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_T2B3->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_Force_z->setStyleSheet("background-color: rgb(255, 255, 0);""color: rgb(85,85,127);");

	ui.lineEdit_T2F4->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_R2B4->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_T2B4->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");
	ui.lineEdit_Torque_x->setStyleSheet("background-color: rgb(170, 255, 0);""color: rgb(85,85,127);");

	ui.lineEdit_T2F5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2B5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_T2B5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_Torque_y->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");

	ui.lineEdit_T2F6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2B6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_T2B6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
	ui.lineEdit_Torque_z->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
}

void CFormHaptic::initSetParameters()
{
	ui.comboBox_whichCoord->addItem("基座坐标系");
	ui.comboBox_whichCoord->addItem("工具坐标系");
	ui.comboBox_whichCoord->addItem("参考坐标系");
	ui.comboBox_whichCoord->setCurrentIndex(0);

	//ui.radioBt_keepForce_none->setChecked(true);

	//slotRadioKeepNone(true);
}

void CFormHaptic::slotConnectHaptic()
{
	int res = CRobotHapticComm::GetInstance()->initialize();
	if (-1 == res)
	{
		QMessageBox::warning(nullptr, "My Application", QString("您指定的设备不存在！"), QMessageBox::StandardButton::NoButton, QMessageBox::StandardButton::Ok);
	}
	if (0 == res)
	{
		QMessageBox::warning(nullptr, "My Application", QString("存在初始化错误！"), QMessageBox::StandardButton::NoButton, QMessageBox::StandardButton::Ok);
	}
	else if (1 == res)
	{
		QMessageBox::warning(nullptr, "My Application", QString("遥操作设备已经打开！"), QMessageBox::StandardButton::NoButton, QMessageBox::StandardButton::Ok);
		if_haptic_on = true;
		timer_ptr->start(20);
	}
}

void CFormHaptic::slotDisconnectHaptic()
{
	CRobotHapticComm::GetInstance()->close();
}

void CFormHaptic::slotOnTimerOut()
{
	test++;
	ui.lineEdit_T2B6->setText(QString::number(test));

	if (if_haptic_on == true )
	{
		if (CRobotHapticComm::GetInstance()->CheckBtState())
		{
			CRobotHapticComm::GetInstance()->getPosition(haptic_px, haptic_py, haptic_pz);
			CRobotHapticComm::GetInstance()->getRotation(haptic_angle_rx, haptic_angle_ry, haptic_angle_rz);

			haptic_px_inc = haptic_px - haptic_px_zero;
			haptic_py_inc = haptic_py - haptic_py_zero;
			haptic_pz_inc = haptic_pz - haptic_pz_zero;

			haptic_angle_rz_inc = haptic_angle_rz - haptic_angle_rz_zero;
			haptic_angle_ry_inc = haptic_angle_ry - haptic_angle_ry_zero;
			haptic_angle_rx_inc = haptic_angle_rx - haptic_angle_rx_zero;

			// 开展低通滤波
			filter_tool.lowPassFilter(haptic_px_inc, haptic_py_inc, haptic_pz_inc, haptic_angle_rx_inc, haptic_angle_ry_inc, haptic_angle_rz_inc);

			CRobotMatrix _m;
			_m.SetRobotMatrix(haptic_px_inc, haptic_py_inc, haptic_pz_inc, haptic_angle_rx_inc, haptic_angle_ry_inc, haptic_angle_rz_inc);

			int frameIndex_ = ui.comboBox_whichCoord->currentIndex();

			if (frameIndex_ == 0)
			{
				CRobotMatrix m_r = _m.GetRobotRotationMatrix();
				CRobotMatrix m_t = _m.GetRobotTranslateMatrix();

				_m = m_t * (m_end_zero.GetRobotTranslateMatrix());
				_m = _m * m_r;
				_m = _m * m_end_zero.GetRobotRotationMatrix();
				static_cast<repository_robot*>(ctl_object)->orderMove(_m);
			}
			else if (frameIndex_ == 1)
			{
				_m = m_end_zero * _m ;
				static_cast<repository_robot*>(ctl_object)->orderMove(_m);
			}
			else if (frameIndex_ == 2)
			{

			}
			else
			{

			}
		} 
		else
		{
			CRobotHapticComm::GetInstance()->getPosition(haptic_px_zero, haptic_py_zero, haptic_pz_zero);
			CRobotHapticComm::GetInstance()->getRotation(haptic_angle_rx_zero, haptic_angle_ry_zero, haptic_angle_rz_zero);

			haptic_px_last = haptic_px_zero;
			haptic_py_last = haptic_py_zero;
			haptic_pz_last = haptic_pz_zero;

			haptic_angle_rx_last = haptic_angle_rx_zero;
			haptic_angle_ry_last = haptic_angle_ry_zero;
			haptic_angle_rz_last = haptic_angle_rz_zero;

			haptic_angle_rx_last = 0;
			haptic_angle_ry_last = 0;
			haptic_angle_rz_last = 0;

			m_end_zero = static_cast<repository_robot*>(ctl_object)->getEndMatrix();

			filter_tool.lowPassFilter_Reset();
		}
		
	}
}

void CFormHaptic::closeEvent(QCloseEvent* event)
{
	timer_ptr->stop();
}

void CFormHaptic::slotRadioKeepNone(bool _state)
{
	QPixmap originalPixmap("./Warehouse/Picture/plane.png");
	// 获取 QLabel 控件的大小
	QSize labelSize = ui.label_force_graph->size();
	// 根据 QLabel 控件的大小进行缩放
	QPixmap scaledPixmap = originalPixmap.scaled(labelSize, Qt::KeepAspectRatio);
	// 将缩放后的图片设置到 QLabel 上
	ui.label_force_graph->setPixmap(scaledPixmap);

	ui.label_force_graph->show();
}

void CFormHaptic::slotRadioKeepCone(bool _state)
{
	QPixmap originalPixmap("./Warehouse/Picture/cone.png");
	// 获取 QLabel 控件的大小
	QSize labelSize = ui.label_force_graph->size();
	// 根据 QLabel 控件的大小进行缩放
	QPixmap scaledPixmap = originalPixmap.scaled(labelSize, Qt::KeepAspectRatio);
	// 将缩放后的图片设置到 QLabel 上
	ui.label_force_graph->setPixmap(scaledPixmap);

	ui.label_force_graph->show();
}

void CFormHaptic::slotRadioKeepParaboloid(bool _state)
{
	QPixmap originalPixmap("./Warehouse/Picture/resistance.png");
	// 获取 QLabel 控件的大小
	QSize labelSize = ui.label_force_graph->size();
	// 根据 QLabel 控件的大小进行缩放
	QPixmap scaledPixmap = originalPixmap.scaled(labelSize, Qt::KeepAspectRatio);
	// 将缩放后的图片设置到 QLabel 上
	ui.label_force_graph->setPixmap(scaledPixmap);

	ui.label_force_graph->show();
}

void CFormHaptic::slotCheckForceSencor(bool)
{

}

void CFormHaptic::slotCheckForceRobotEnd(bool)
{

}

void CFormHaptic::slotCheckForceObstacle(bool)
{

}

void CFormHaptic::slotCheckForceResistanceEnd(bool)
{

}

void CFormHaptic::slotCheckForceResistanceLink(bool)
{

}

void CFormHaptic::slotComboForceSelect()
{

}