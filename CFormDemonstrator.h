#pragma once

#include <QWidget>
#include "ui_CFormDemonstrator.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"

class CFormDemonstrator : public CFormInterfaceBase//QWidget
{
	Q_OBJECT

public:
	CFormDemonstrator(QWidget *parent = nullptr, robot_component* _cobject = nullptr/*, QString _robot_name = "unknownRobot"*/);
	~CFormDemonstrator();

private:
	Ui::CFormDemonstratorClass ui;
	//std::vector<PTR_robot_component> frames_;
	double limit_Max[6];
	double limit_Min[6];
	CRobotParaJoints joints_now;
	double radio_states[6];
	CRobotMatrix current_ref_M;
	int    dial_last_val = 0;
	int    dial_min = 0;
	int    dial_max = 100;

	void initSetParameters();
	void initSetColors();
	void updateParameters();

public slots:
	void slotChangeCoordTool2Flank(QString _str);
	void slotChangeCoordRefer2Base(QString _str);
	void slotChangeUnitTool2Flank(int _id);
	void slotChangeUnitRefer2Base(int _id);
	void slotChangeUnitTool2Refer(int _id);
	void slotChangeWhichCoord(int _id);
	void slotSliderMoveJ1(int _val);
	void slotSliderMoveJ2(int _val);
	void slotSliderMoveJ3(int _val);
	void slotSliderMoveJ4(int _val);
	void slotSliderMoveJ5(int _val);
	void slotSliderMoveJ6(int _val);
	void slotMoveBack();

	void slotReferenceFrame(int _val);
	void slotRadioX(bool  _sta);
	void slotRadioY(bool  _sta);
	void slotRadioZ(bool  _sta);
	void slotRadioRX(bool _sta);
	void slotRadioRY(bool _sta);
	void slotRadioRZ(bool _sta);
	
	void slotDialMove(int _val);
	void slotDialPressed();
	void slotDialReleased();

	void slotCoordNone(bool _yOrN);
	void slotCoordBase(bool _yOrN);
	void slotCoordTool(bool _yOrN);
	void slotCoordRefer(bool _yOrN);
	void slotCoordFlank(bool _yOrN);
	void slotCoordJ1(bool _yOrN);
	void slotCoordJ2(bool _yOrN);
	void slotCoordJ3(bool _yOrN);
	void slotCoordJ4(bool _yOrN);
	void slotCoordJ5(bool _yOrN);
	void slotCoordJ6(bool _yOrN);
};

typedef std::shared_ptr<CFormDemonstrator> PTR_FormDemonstrator;