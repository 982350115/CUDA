#pragma once
#include "camtoolsqilib_global.h"
#include <QWidget>
#include "ui_CFormNewRobot.h"

#include <QtSql\QSqlQuery>
#include <QtSql\QSqlError>
#include <QtSql\QSqlRecord>
#include <QMessageBox>
#include <QDir>

#include "CFormInterfaceBase.h"

class CAMTOOLSQILIB_EXPORT CFormNewRobot : public CFormInterfaceBase//public QWidget
{
	Q_OBJECT

public:
	CFormNewRobot(QWidget *parent = nullptr);
	~CFormNewRobot();
	
	QSqlDatabase sql_brand;

private:
	Ui::CFormNewRobotClass ui;

	std::vector<QString> brand_names;
	QString              brand_name_select;
	QString              tableName_;
	QString              imgPathStr_;
	int                  brand_num = 0;
	int                  btn_width = 0;

public:
	virtual void receiveClickedInfo(QString _robotName);

private:
	void initialForm();
	void readDatabase();
	
public slots:
	void resizeEvent(QResizeEvent* size);
	
signals:
	void signal_NewRobotName(QString);
};
