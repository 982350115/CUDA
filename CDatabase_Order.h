#pragma once
#include "camtoolsqilib_global.h"
#include <QtSql\QSqlDatabase.h>
#include <QString>
#include "CStringTranslator.h"

struct InfoOrdersCp
{
	QString order_unstd;
	QString order_std;
};

class CAMTOOLSQILIB_EXPORT CDatabase_Order
{
public:
	CDatabase_Order(){}
	~CDatabase_Order(){}

public:
	std::vector<InfoOrdersCp> query_all();
	bool					  insert_one(InfoOrdersCp _info);					//查询所有信息
	bool					  delete_all();										//删除信息

private:
	bool					  connectDB();							            //连接数据库

	QSqlDatabase		sql_db_;
	CStringTranslator   trans_tool;
};

