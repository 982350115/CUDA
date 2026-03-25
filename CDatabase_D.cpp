#include "stdafx.h"
#include "CDatabase_D.h"

CDatabase_D::CDatabase_D()
{

}

CDatabase_D::~CDatabase_D()
{

}

std::vector<addressInfo> CDatabase_D::query_all()
{
	std::vector<addressInfo> res_all;

	connectDB();
	QString order = "SELECT * FROM D_address";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(order);

	if (query.exec()) {
		while (query.next()) {  //判断后面有没有数据
			addressInfo one_info;
			//取出每列的数据
			//方式一：按照列序号（0，1，2...）取出
			//QString id = query.value(0).toString();
			//方式二：按照列名取出
			one_info.key   = query.value("key").toInt();
			one_info.value = query.value("value").toDouble();

			res_all.push_back(one_info);
		}
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_all;
}

void CDatabase_D::insert_all(std::vector<addressInfo> _infos)
{
	int num = _infos.size();
	for (int i = 0; i < num; i++)
	{
		update_one(_infos.at(i));
	}
	
}

bool CDatabase_D::insert_one(addressInfo _info)
{
	bool res_if = false;

	connectDB();
	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "INSERT INTO D_address VALUES(?,?)";
	//预处理
	query.prepare(sql);
	//绑定数据（顺序不能乱）
	query.addBindValue(_info.key);
	query.addBindValue(_info.value);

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

bool CDatabase_D::insert_one(int _val, double _value)
{
	bool res_if = false;

	connectDB();
	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "INSERT INTO D_address VALUES(?,?)";
	//预处理
	query.prepare(sql);
	//绑定数据（顺序不能乱）
	query.addBindValue(_val);
	query.addBindValue(_value);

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

bool CDatabase_D::delete_one(int _key)
{
	bool res_if = false;

	connectDB();
	// 判断数据在不在
	if (!isDataExists(_key)) {
		QMessageBox::warning(nullptr, "提示", "数据不存在！");
		return res_if;
	}
	QString sql = "DELETE FROM D_address WHERE key=?";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(sql);
	query.addBindValue(_key);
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

bool CDatabase_D::update_one(addressInfo _info)
{
	bool res_if = false;

	connectDB();
	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "UPDATE D_address SET value=? WHERE key=?";
	//预处理
	query.prepare(sql);
	//绑定
	query.addBindValue(_info.value);
	query.addBindValue(_info.key);
	//执行
	if (query.exec()) {
		//QMessageBox::information(nullptr, "通知", "成功修改一条数据！");
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_if;
}

bool CDatabase_D::isDataExists(int _key)
{
	connectDB();
	QSqlQuery query(sql_db_); //执行操作类对象
	QString sql = "SELECT * FROM D_address WHERE key=?";
	query.prepare(sql);  //预处理
	query.addBindValue(_key); //绑定
	query.exec();  //执行
	return query.next(); //只需要返回后面有没有数据
}

bool CDatabase_D::connectDB()
{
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
