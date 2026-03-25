#include "stdafx.h"
#include "CDatabase_mobile.h"
#include "defines_qt.h"

CDatabase_mobile::CDatabase_mobile(QString _dateBaseDir)
{
	connectDB(_dateBaseDir);
}

CDatabase_mobile::CDatabase_mobile()
{
	connectDB();
}

CMobileParts CDatabase_mobile::queryMobilesByName(QString _dhName)
{
	CMobileParts resMobile;

	//查询数据
	QSqlQuery query(sql_db_); //执行操作类对象

	QString order = "SELECT * FROM ";
	order = order + "Mobile";
	query.prepare(order);
	query.exec(); //执行

	QSqlTableModel* tableModel = new QSqlTableModel(NULL, sql_db_);
	QString TableName = _dhName;
	tableModel->setTable(TableName);
	tableModel->select();
	int nRecordCount = tableModel->rowCount();
	int nColumnCount = tableModel->columnCount();

	QSqlRecord recode = query.record(); //recode保存查询到一些内容信息，如表头、列数等等

	int column = recode.count(); //获取读取结果的列数

	int i = 0;
	while (query.next())
	{
		CMobilePart one_part;
		one_part.part_file = query.value("partName").toString();
		//one_part.part_color.R = query.value("color_R").toDouble();
		//one_part.part_color.G = query.value("color_G").toDouble();
		//one_part.part_color.B = query.value("color_B").toDouble();

		resMobile.push_back(one_part);
	}

	return resMobile;
}

bool CDatabase_mobile::connectDB(QString _dateBaseDir)
{
	sql_db_ = QSqlDatabase::addDatabase("QSQLITE", "Mobile");
	sql_db_.setDatabaseName(".//sql_mobile_parts.db3");
	QString testname = sql_db_.databaseName();
	if (!sql_db_.open())
	{
		QMessageBox::information(NULL, "Warnning", testname/*+ "无法打开数据库！"*/);
		qDebug() << "无法建立数据库连接";
		return false;
	}
	return true;
}

bool CDatabase_mobile::connectDB()
{
	sql_db_ = QSqlDatabase::addDatabase("QSQLITE", "Mobile");
	sql_db_.setDatabaseName(".//sql_mobile_parts.db3");
	QString testname = sql_db_.databaseName();
	if (!sql_db_.open())
	{
		QMessageBox::information(NULL, "Warnning", testname/*+ "无法打开数据库！"*/);
		qDebug() << "无法建立数据库连接";
		return false;
	}
	return true;
}