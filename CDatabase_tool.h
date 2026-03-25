#pragma once
#include "camtoolsqilib_global.h"
#include <QtSql\QSqlDatabase.h>
#include <QString>
#include "defines_typedef.h"
#include "CStringTranslator.h"
#include "InfoSetting.h"

class CAMTOOLSQILIB_EXPORT CDatabase_tool
{
public:
	CDatabase_tool();
	~CDatabase_tool();

public:
	std::vector<InfoSetting> query_all();
	bool					 insert_one(InfoSetting _info);						//查询所有信息
	bool					 delete_one(QString _dhName);						//删除信息
	bool					 delete_all();										//删除信息
	bool					 update_one(InfoSetting _info);						//查询所有信息

	bool isDataExists(QString _dhName);

private:
	bool					 connectDB();							            //连接数据库

	QSqlDatabase		sql_db_;
	CStringTranslator   trans_tool;
};

