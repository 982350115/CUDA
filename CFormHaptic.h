#pragma once

#include <QWidget>
#include "ui_CFormHaptic.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"
#include "Filter_SixDimention.h"

class CFormHaptic : public CFormInterfaceBase//QWidget
{
	Q_OBJECT

public:
	CFormHaptic(QWidget *parent = nullptr, robot_component * _cobject = nullptr);
	~CFormHaptic();

	void initSetParameters();
	void initSetColors();

	

public slots:
	void slotConnectHaptic();
	void slotDisconnectHaptic();
	void slotOnTimerOut();

	void slotRadioKeepNone(bool _state);
	void slotRadioKeepCone(bool _state);
	void slotRadioKeepParaboloid(bool _state);
	void slotCheckForceSencor(bool);
	void slotCheckForceRobotEnd(bool);
	void slotCheckForceObstacle(bool);
	void slotCheckForceResistanceEnd(bool);
	void slotCheckForceResistanceLink(bool);
	void slotComboForceSelect();

private:
	Ui::CFormHapticClass ui;
	void closeEvent(QCloseEvent* event);
	std::shared_ptr<QTimer> timer_ptr;
	CRobotMatrix     m_end_zero;

private:
	int test=0;

	bool             if_haptic_on = false;

	Filter_SixDimention     filter_tool;

	double           haptic_px = 0;
	double           haptic_py = 0;
	double           haptic_pz = 0;
	double           haptic_px_last = 0;
	double           haptic_py_last = 0;
	double           haptic_pz_last = 0;
	double           haptic_px_zero = 0;
	double           haptic_py_zero = 0;
	double           haptic_pz_zero = 0;
	double           haptic_px_inc = 0;
	double           haptic_py_inc = 0;
	double           haptic_pz_inc = 0;

	double           haptic_angle_rx = 0;
	double           haptic_angle_ry = 0;
	double           haptic_angle_rz = 0;
	double           haptic_angle_rx_inc = 0;
	double           haptic_angle_ry_inc = 0;
	double           haptic_angle_rz_inc = 0;
	double           haptic_angle_rx_last = 0;
	double           haptic_angle_ry_last = 0;
	double           haptic_angle_rz_last = 0;
	double           haptic_angle_rx_zero = 0;
	double           haptic_angle_ry_zero = 0;
	double           haptic_angle_rz_zero = 0;
};

typedef std::shared_ptr<CFormHaptic> PTR_FormHaptic;
