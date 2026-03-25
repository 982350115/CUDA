#include "stdafx.h"
#include "CFormSetMachineCoord.h"
#include "repository_machineTool.h"
#include "singleton.h"

CFormSetMachineCoord::CFormSetMachineCoord(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	setInitial();
}

CFormSetMachineCoord::~CFormSetMachineCoord()
{}

void CFormSetMachineCoord::setInitial()
{
	CRobotParaEuler  euler = singleton<repository_machineTool>::get_instance()->get_M_model_to_machine();

	ui.lineEdit_X->setText(QString::number(euler.x_, 'f', 2));
	ui.lineEdit_Y->setText(QString::number(euler.y_, 'f', 2));
	ui.lineEdit_Z->setText(QString::number(euler.z_, 'f', 2));
	ui.lineEdit_RX->setText(QString::number(euler.rx_, 'f', 2));
	ui.lineEdit_RY->setText(QString::number(euler.ry_, 'f', 2));
	ui.lineEdit_RZ->setText(QString::number(euler.rz_, 'f', 2));
}

void CFormSetMachineCoord::slot_Done()
{
	CRobotParaEuler  euler;

	euler.x_  = ui.lineEdit_X->text().toDouble();
	euler.y_  = ui.lineEdit_Y->text().toDouble();
	euler.z_  = ui.lineEdit_Z->text().toDouble();
	euler.rx_ = ui.lineEdit_RX->text().toDouble();
	euler.ry_ = ui.lineEdit_RY->text().toDouble();
	euler.rz_ = ui.lineEdit_RZ->text().toDouble();

	emit signal_sendValue(euler);
	close();
}

void CFormSetMachineCoord::slot_Cancel()
{
	close();
}
