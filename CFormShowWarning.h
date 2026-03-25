#pragma once

#include <QWidget>
#include "ui_CFormShowWarning.h"
#include "Observer.h"
#include "defines_typedef.h"

class CFormShowWarning : public QWidget, Observer
{
	Q_OBJECT

public:
	CFormShowWarning(QWidget *parent = nullptr);
	~CFormShowWarning();

	void initWidget();
	void clearAll();
	void insertWarning(InfoWarning _info);

public:
	virtual void Update(SubjectRaw& subject);

private:
	Ui::CFormShowWarningClass ui;
	int counter = 0;
};
