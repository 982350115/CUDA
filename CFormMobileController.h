#pragma once

#include <QWidget>
#include "CFormInterfaceBase.h"
#include "ui_CFormMobileController.h"
#include "robot_component.h"

class CFormMobileController : public CFormInterfaceBase
{
	Q_OBJECT

public:
	CFormMobileController(QWidget *parent = nullptr, robot_component* _cobject = nullptr);
	~CFormMobileController();

private:
	Ui::CFormMobileControllerClass ui;
	std::shared_ptr<QTimer> timer_ptr;

	CRobotMatrix            current_ref_M;
	double                  radio_states[6];
	int                     dial_last_real_val = 0;
	int                     dial_last_val      = 0;
	int                     dial_min           = 0;
	int                     dial_max           = 100;

	void initSetParameters();
	void initSetColors();

public slots:
	void slotMoveBack();

	void slotReferenceFrame(int _val);
	void slotRadioX(bool  _sta);
	void slotRadioY(bool  _sta);
	void slotRadioZ(bool  _sta);
	void slotRadioRX(bool _sta);
	void slotRadioRY(bool _sta);
	void slotRadioRZ(bool _sta);

	void slotDialMove(int _val);

	void slotCoordNone(bool _yOrN);
	void slotCoordBase(bool _yOrN);
	void slotCoordTool(bool _yOrN);
	void slotCoordRefer(bool _yOrN);
};

typedef std::shared_ptr<CFormMobileController> PTR_FormMobileController;
