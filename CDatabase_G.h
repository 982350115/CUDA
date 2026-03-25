#pragma once
#include "CDatabase_G.h"
#include <QtSql\QSqlDatabase.h>
#include <QString>
#include "CStringTranslator.h"

struct GCoord
{
	QString G_code_;
	CRobotParaEuler coord_;
};

class CAMTOOLSQILIB_EXPORT CDatabase_G
{
public:
	CDatabase_G();
	~CDatabase_G();

public:
	std::vector<GCoord> query_all();
	void                insert_all(std::vector<GCoord> _infos);
	bool				update_one(GCoord _val);						//查询所有信息

	bool				isDataExists(QString _code);

private:
	bool				connectDB();							            //连接数据库

	QSqlDatabase		sql_db_;
	CStringTranslator   trans_tool;
};

