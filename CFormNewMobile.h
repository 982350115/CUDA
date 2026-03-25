#pragma once
#include "camtoolsqilib_global.h"
#include <QWidget>
#include "ui_CFormNewMobile.h"

#include <QtSql\QSqlQuery>
#include <QtSql\QSqlError>
#include <QtSql\QSqlRecord>
#include <QMessageBox>
#include <QDir>

#include "CFormInterfaceBase.h"

class CAMTOOLSQILIB_EXPORT CFormNewMobile : public CFormInterfaceBase//QWidget
{
	Q_OBJECT

public:
	CFormNewMobile(QWidget *parent = nullptr);
	~CFormNewMobile();

	QSqlDatabase sql_brand;

private:
	Ui::CFormNewMobileClass ui;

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
	void readDatabase();   // 从数据库中找机器人
	void readStreamFile(); // 从序列化文件夹中找机器人

public slots:
	void resizeEvent(QResizeEvent* size);

signals:
	void signal_NewMobileName(QString);
};
