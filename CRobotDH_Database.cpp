#include "stdafx.h"
#include "CRobotDH_Database.h"
#include <QMessageBox>

#include <QtSql\QSqlError>
#include <QtSql\QSqlQuery>
#include <QtSql\QSqlRecord>
#include <QMessageBox>
#include <QDir>
#include <QtSql\QSqlTableModel>
#include "CRobotDH.h"

CRobotDH_Database::CRobotDH_Database(QString _dateBaseDir)
{
	connectDB(_dateBaseDir);
}

CRobotDH_Database::CRobotDH_Database()
{
	connectDB();
}

CRobotDH_Database::~CRobotDH_Database()
{

}

bool CRobotDH_Database::connectDB(QString _dateBaseDir)
{
	sql_db_ = QSqlDatabase::addDatabase("QSQLITE", "Robot_DH");
	sql_db_.setDatabaseName(".//sql_dh.db3");
	QString testname = sql_db_.databaseName();
	if (!sql_db_.open())
	{
		QMessageBox::information(NULL, "Warnning", testname/*+ "无法打开数据库！"*/);
		qDebug() << "无法建立数据库连接";
		return false;
	}
	return true;
}

bool CRobotDH_Database::connectDB()
{
	sql_db_ = QSqlDatabase::addDatabase("QSQLITE", "Robot_DH");
	sql_db_.setDatabaseName(".//sql_dh.db3");
	QString testname = sql_db_.databaseName();
	if (!sql_db_.open())
	{
		QMessageBox::information(NULL, "Warnning", testname/*+ "无法打开数据库！"*/);
		qDebug() << "无法建立数据库连接";
		return false;
	}
	return true;
}

CRobotDH CRobotDH_Database::queryDHByName(QString _dhName)
{
	CRobotDH resDH;

	//查询数据
	QSqlQuery query(sql_db_); //执行操作类对象

	QString order = "SELECT * FROM ";
	order = order + "Robot_DH";
	query.prepare(order);
	query.exec(); //执行

	QSqlTableModel* tableModel = new QSqlTableModel(NULL, sql_db_);
	QString TableName = "Robot_DH";
	tableModel->setTable(TableName);
	tableModel->select();
	int nRecordCount = tableModel->rowCount();
	int nColumnCount = tableModel->columnCount();

	QSqlRecord recode = query.record(); //recode保存查询到一些内容信息，如表头、列数等等

	int column = recode.count(); //获取读取结果的列数

	int i = 0;
	while (query.next())
	{
		QString str = query.value("name").toString();
		
		if (str == _dhName)
		{
			resDH.DH_Alf[0] = query.value("alf0").toDouble();
			resDH.DH_Alf[1] = query.value("alf1").toDouble();
			resDH.DH_Alf[2] = query.value("alf2").toDouble();
			resDH.DH_Alf[3] = query.value("alf3").toDouble();
			resDH.DH_Alf[4] = query.value("alf4").toDouble();
			resDH.DH_Alf[5] = query.value("alf5").toDouble();

			resDH.DH_A[0] = query.value("a0").toDouble();
			resDH.DH_A[1] = query.value("a1").toDouble();
			resDH.DH_A[2] = query.value("a2").toDouble();
			resDH.DH_A[3] = query.value("a3").toDouble();
			resDH.DH_A[4] = query.value("a4").toDouble();
			resDH.DH_A[5] = query.value("a5").toDouble();

			resDH.DH_D[0] = query.value("d1").toDouble();
			resDH.DH_D[1] = query.value("d2").toDouble();
			resDH.DH_D[2] = query.value("d3").toDouble();
			resDH.DH_D[3] = query.value("d4").toDouble();
			resDH.DH_D[4] = query.value("d5").toDouble();
			resDH.DH_D[5] = query.value("d6").toDouble();

			resDH.DH_Theta[0] = query.value("theta1").toDouble();
			resDH.DH_Theta[1] = query.value("theta2").toDouble();
			resDH.DH_Theta[2] = query.value("theta3").toDouble();
			resDH.DH_Theta[3] = query.value("theta4").toDouble();
			resDH.DH_Theta[4] = query.value("theta5").toDouble();
			resDH.DH_Theta[5] = query.value("theta6").toDouble();

			resDH.DH_limit_Max[0] = query.value("limit_pos1").toDouble();
			resDH.DH_limit_Max[1] = query.value("limit_pos2").toDouble();
			resDH.DH_limit_Max[2] = query.value("limit_pos3").toDouble();
			resDH.DH_limit_Max[3] = query.value("limit_pos4").toDouble();
			resDH.DH_limit_Max[4] = query.value("limit_pos5").toDouble();
			resDH.DH_limit_Max[5] = query.value("limit_pos6").toDouble();

			resDH.DH_limit_Min[0] = query.value("limit_neg1").toDouble();
			resDH.DH_limit_Min[1] = query.value("limit_neg2").toDouble();
			resDH.DH_limit_Min[2] = query.value("limit_neg3").toDouble();
			resDH.DH_limit_Min[3] = query.value("limit_neg4").toDouble();
			resDH.DH_limit_Min[4] = query.value("limit_neg5").toDouble();
			resDH.DH_limit_Min[5] = query.value("limit_neg6").toDouble();

			break;
		}
	}

	return resDH;
}