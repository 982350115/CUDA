#pragma once

#include <QDialog>
#include "ui_CFormRename.h"
#include "robot_component.h"
#include "CFormInterfaceBase.h"

class CFormRename : public CFormInterfaceBase//QDialog
{
	Q_OBJECT

public:
	CFormRename(QWidget *parent = nullptr, robot_component* _cobject = nullptr);
	~CFormRename();

public slots:
	void showEvent(QShowEvent* event);
	void slotRenameOK();
	
private:
	Ui::CFormRenameClass ui;
};
