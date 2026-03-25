#pragma once
#include "camtoolsqilib_global.h"
#include <QtSql\QSqlDatabase.h>
#include <QString>
class CRobotDH;

class CAMTOOLSQILIB_EXPORT CRobotDH_Database
{
public:
	CRobotDH_Database(QString _dateBaseDir);
	CRobotDH_Database();
	~CRobotDH_Database();

public:
	CRobotDH queryDHByName(QString _dhName);        //查询所有信息

private:
	bool     connectDB(QString _dateBaseDir);       //连接数据库
	bool     connectDB();							//连接数据库

	QSqlDatabase sql_db_;
};

