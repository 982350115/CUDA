#pragma once
#include "camtoolsqilib_global.h"
#include <QtSql\QSqlDatabase.h>
#include <QString>
#include "CStringTranslator.h"
#include "CMachineToolAddress.h"

class CAMTOOLSQILIB_EXPORT CDatabase_H
{
public:
	CDatabase_H();
	~CDatabase_H();

public:
	std::vector<addressInfo> query_all();
	void                     insert_all(std::vector<addressInfo> _infos);

	bool					 insert_one(addressInfo _info);						//查询所有信息
	bool					 insert_one(int _val, double _value);				//查询所有信息
	bool					 delete_one(int _key);								//查询所有信息
	bool					 update_one(addressInfo _info);						//查询所有信息

	bool					 isDataExists(int _key);

private:
	bool					 connectDB();							            //连接数据库

	QSqlDatabase			 sql_db_;
	CStringTranslator		 trans_tool;
};

