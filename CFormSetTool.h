#pragma once

#include <QWidget>
#include "ui_CFormSetTool.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"

enum ToolType
{
	Cylinder_FlatEnd = 0,
	Cylinder_BallEnd = 1,
};

class CFormSetTool : public CFormInterfaceBase /*: public QWidget*/
{
	Q_OBJECT

public:
	CFormSetTool(QWidget* parent = nullptr, robot_component* _cobject = nullptr/*QWidget *parent = nullptr*/);
	~CFormSetTool();

	void setInitial();

public slots:
	void slotOnBtToolFlat();
	void slotOnBtToolBall();
	void slotDone();

public:
	ToolType typeChoose = Cylinder_FlatEnd;

private:
	Ui::CFormSetToolClass ui;
};

typedef std::shared_ptr<CFormSetTool> PTR_FormSetTool;
