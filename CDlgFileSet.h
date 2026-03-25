#pragma once

#include <QDialog>
#include "ui_CDlgFileSet.h"
#include "CDatabase_Order.h"

class CDlgFileSet : public QDialog
{
	Q_OBJECT

public:
	CDlgFileSet(QWidget *parent = nullptr);
	~CDlgFileSet();

	void initialize();

	CDatabase_Order db_tool;

private:
	Ui::CDlgFileSetClass ui;
};
