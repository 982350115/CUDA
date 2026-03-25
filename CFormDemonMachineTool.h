#pragma once

#include <QWidget>
#include "ui_CFormDemonMachineTool.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"

class CFormDemonMachineTool : public CFormInterfaceBase//QWidget
{
	Q_OBJECT

public:
	CFormDemonMachineTool(QWidget* parent = nullptr, robot_component* _cobject = nullptr/*QWidget *parent = nullptr*/);
	~CFormDemonMachineTool();

private:
	Ui::CFormDemonMachineToolClass ui;

	double limit_Max[6];
	double limit_Min[6];
	InfoPosMachineTool joints_now;

	double radio_states[6];
	CRobotMatrix current_ref_M;
	int    dial_last_val = 0;
	int    dial_min = 0;
	int    dial_max = 100;

	void initSetParameters();
	void initSetColors();
	void updateParameters();

public slots:
	void slotSliderMoveX(int _val);
	void slotSliderMoveY(int _val);
	void slotSliderMoveZ(int _val);
	void slotSliderMoveA(int _val);
	void slotSliderMoveB(int _val);
	void slotSliderMoveC(int _val);
	void slotMoveBack();
};

typedef std::shared_ptr<CFormDemonMachineTool> PTR_FormDemonMachineTool;
