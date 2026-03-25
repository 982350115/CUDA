#pragma once

#include <QWidget>
#include "ui_CFormSetMachineCoord.h"

class CFormSetMachineCoord : public QWidget
{
	Q_OBJECT

public:
	CFormSetMachineCoord(QWidget *parent = nullptr);
	~CFormSetMachineCoord();

public:
	void setInitial();

private:
	Ui::CFormSetMachineCoordClass ui;

public slots:
	void slot_Done();
	void slot_Cancel();

signals:
	void signal_sendValue(CRobotParaEuler);
};
