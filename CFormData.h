#pragma once

#include <QWidget>
#include "ui_CFormData.h"
#include "CFormInterfaceBase.h"

#include "CDatabase_D.h"
#include "CDatabase_H.h"

class CFormData : public CFormInterfaceBase //QWidget
{
	Q_OBJECT

public:
	CFormData(QWidget* parent = nullptr, robot_component* _cobject = nullptr);
	~CFormData();

	void initWidget();

	std::vector<addressInfo> address_values;

	CDatabase_D		dbTool_D;
	CDatabase_H		dbTool_H;

	QString         title;

public slots:
	void slotDone();

private:
	Ui::CFormDataClass ui;
};

typedef std::shared_ptr<CFormData> PTR_FormDataController;
