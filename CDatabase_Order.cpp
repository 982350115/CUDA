#include "stdafx.h"
#include "CDatabase_Order.h"


std::vector<InfoOrdersCp> CDatabase_Order::query_all()
{
	connectDB();

	std::vector<InfoOrdersCp> res_all;

	QString order = "SELECT * FROM orderLine";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(order);

	if (query.exec()) {
		while (query.next()) {  //判断后面有没有数据
			InfoOrdersCp one_info;

			//取出每列的数据
			one_info.order_unstd = query.value("unstdOrder").toString();
			one_info.order_std   = query.value("stdOrder").toString();

			res_all.push_back(one_info);
		}
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_all;
}

bool CDatabase_Order::insert_one(InfoOrdersCp _info)
{
	bool res_if = false;

	connectDB();

	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "INSERT INTO orderLine VALUES(?,?)";
	//预处理
	query.prepare(sql);
	//绑定数据（顺序不能乱）
	query.addBindValue(_info.order_unstd);
	query.addBindValue(_info.order_std);

	//真正执行SQL语句，执行的是内部预处理的语句
	if (query.exec()) {
		//QMessageBox::information(nullptr, "通知", "成功插入一条数据！");
		res_if = true;
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
		res_if = false;
	}

	return res_if;
}

bool CDatabase_Order::delete_all()
{
	bool res_if = false;

	connectDB();

	QString sql = "DELETE FROM orderLine";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(sql);
	if (query.exec()) {
		//QMessageBox::information(nullptr, "通知", "成功删除一条数据！");
		res_if = true;
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_if;
}

bool CDatabase_Order::connectDB()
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
