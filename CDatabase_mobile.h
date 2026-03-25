#pragma once
#include "camtoolsqilib_global.h"
#include <QtSql\QSqlDatabase.h>
#include <QString>
#include "CMobilePart.h"
#include "CMobileRecord.h"

class CAMTOOLSQILIB_EXPORT CDatabase_mobile
{
public:
	CDatabase_mobile(QString _dateBaseDir);
	CDatabase_mobile();
	~CDatabase_mobile();

public:
	CMobileParts  queryMobilesByName(QString _dhName);        //查询所有信息

private:
	bool     connectDB(QString _dateBaseDir);                 //连接数据库
	bool     connectDB();							          //连接数据库

	QSqlDatabase sql_db_;
};

