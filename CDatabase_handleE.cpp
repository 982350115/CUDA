#include "stdafx.h"
#include "CDatabase_handleE.h"

CDatabase_handleE::CDatabase_handleE()
{
	//connectDB();
}

CDatabase_handleE::~CDatabase_handleE()
{

}

std::vector<InfoSetting> CDatabase_handleE::query_all()
{
	connectDB();

	std::vector<InfoSetting> res_all;

	QString order = "SELECT * FROM handle_e";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(order);

	if (query.exec()) {
		while (query.next()) {  //判断后面有没有数据
			InfoSetting one_info;
			//取出每列的数据
			//方式一：按照列序号（0，1，2...）取出
			//QString id = query.value(0).toString();
			//方式二：按照列名取出
			QString name = query.value("name").toString();
			double length = query.value("length").toDouble();
			double length_e = query.value("length_use").toDouble();
			double color_r = query.value("color_r").toDouble();
			double color_g = query.value("color_g").toDouble();
			double color_b = query.value("color_b").toDouble();
			QString path = query.value("path").toString();

			one_info.model_name = trans_tool.QString_To_stdString(name);
			one_info.handle_length = length;
			one_info.handle_stretch_length = length_e;
			one_info.color.R = color_r;
			one_info.color.G = color_g;
			one_info.color.B = color_b;
			one_info.model_path = trans_tool.QString_To_stdString(path);

			res_all.push_back(one_info);
		}
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_all;
}

bool CDatabase_handleE::insert_one(InfoSetting _info)
{
	bool res_if = false;

	connectDB();

	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "INSERT INTO handle_e VALUES(?,?,?,?,?,?,?)";
	//预处理
	query.prepare(sql);
	//绑定数据（顺序不能乱）
	query.addBindValue(QString::fromUtf8(_info.model_name));

	query.addBindValue(_info.handle_length);
	query.addBindValue(_info.handle_stretch_length);

	query.addBindValue(_info.color.R);
	query.addBindValue(_info.color.G);
	query.addBindValue(_info.color.B);
	query.addBindValue(QString::fromUtf8(_info.model_path));
	//真正执行SQL语句，执行的是内部预处理的语句
	if (query.exec()) {
		QMessageBox::information(nullptr, "通知", "成功插入一条数据！");
		res_if = true;
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
		res_if = false;
	}

	return res_if;
}

bool CDatabase_handleE::delete_one(QString _dhName)
{
	bool res_if = false;

	connectDB();

	// 判断数据在不在
	if (!isDataExists(_dhName)) {
		QMessageBox::warning(nullptr, "提示", "数据不存在！");
		return res_if;
	}
	QString sql = "DELETE FROM handle_e WHERE name=?";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(sql);
	query.addBindValue(_dhName);
	if (query.exec()) {
		QMessageBox::information(nullptr, "通知", "成功删除一条数据！");
		res_if = true;
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_if;
}

bool CDatabase_handleE::update_one(InfoSetting _info)
{
	bool res_if = false;

	connectDB();

	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "UPDATE handle_e SET length=?,length_use=?,color_r=?,color_g=?,color_b=?,path=? WHERE name=?";
	//预处理
	query.prepare(sql);
	//绑定
	query.addBindValue(QString::fromUtf8(_info.model_name));

	query.addBindValue(_info.handle_length);
	query.addBindValue(_info.handle_stretch_length);

	query.addBindValue(_info.color.R);
	query.addBindValue(_info.color.G);
	query.addBindValue(_info.color.B);
	query.addBindValue(QString::fromUtf8(_info.model_path));
	//执行
	if (query.exec()) {
		QMessageBox::information(nullptr, "通知", "成功修改一条数据！");

	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_if;
}

bool CDatabase_handleE::isDataExists(QString _dhName)
{
	connectDB();

	QSqlQuery query(sql_db_); //执行操作类对象
	QString sql = "SELECT * FROM handle_e WHERE name=?";
	query.prepare(sql);  //预处理
	query.addBindValue(_dhName); //绑定
	query.exec();  //执行
	return query.next(); //只需要返回后面有没有数据
}

bool CDatabase_handleE::connectDB()
{
	//std::string _path = "../../Model/DataBase/machineTool.db";
	sql_db_ = QSqlDatabase::addDatabase("QSQLITE", "machineTool");
	sql_db_.setDatabaseName("../../Model/DataBase/machineTool.db");
	QString testname = sql_db_.databaseName();
	if (!sql_db_.open())
	{
		QMessageBox::information(NULL, "Warnning", testname/*+ "无法打开数据库！"*/);
		qDebug() << "无法建立数据库连接";
		return false;
	}
	return true;
}