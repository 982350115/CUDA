#pragma once

#include <QWidget>
#include "ui_CFormObstacleSet.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"
#include "CFCLObject.h"

class CFormObstacleSet : public CFormInterfaceBase//QWidget
{
	Q_OBJECT

public:
	CFormObstacleSet(QWidget *parent = nullptr, robot_component* _cobject = nullptr);
	~CFormObstacleSet();

public:
	void initialTable();

public slots:
	void slotObstacleSelectedDone();

private:
	std::vector<std::shared_ptr<CFCLObject>> _colision_objects;
	Ui::CFormObstacleSetClass ui;
	robot_component* ctl_object;
	QStandardItemModel* model;
};
