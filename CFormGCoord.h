#pragma once

#include <QWidget>
#include "ui_CFormGCoord.h"
#include "CFormInterfaceBase.h"
#include "CDatabase_G.h"

class CFormGCoord : public CFormInterfaceBase
{
	Q_OBJECT

public:
	CFormGCoord(QWidget* parent = nullptr, robot_component* _cobject = nullptr);
	~CFormGCoord();

	void initWidget();

	CDatabase_G		dbTool_G;

private:
	Ui::CFormGCoordClass ui;

public slots:
	void slotDone();
};

typedef std::shared_ptr<CFormGCoord> PTR_FormGCoordController;
