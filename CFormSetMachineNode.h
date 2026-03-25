#pragma once

#include <QWidget>
#include "ui_CFormSetMachineNode.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"

class CFormSetMachineNode : public CFormInterfaceBase//: public QWidget
{
	Q_OBJECT

public:
	CFormSetMachineNode(QWidget* parent = nullptr, robot_component* _cobject = nullptr/*QWidget *parent = nullptr*/);
	~CFormSetMachineNode();

	void setInitial();

public slots:
	void slotSetDone();

private:
	Ui::CFormSetMachineNodeClass ui;
};

typedef std::shared_ptr<CFormSetMachineNode> PTR_FormSetMachineNode;

