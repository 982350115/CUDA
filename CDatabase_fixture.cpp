#include "stdafx.h"
#include "CDatabase_fixture.h"

CDatabase_fixture::CDatabase_fixture()
{
	//connectDB();
}

CDatabase_fixture::~CDatabase_fixture()
{

}

std::vector<InfoSetting> CDatabase_fixture::query_all()
{
	std::vector<InfoSetting> res_all;

	connectDB();
	QString order = "SELECT * FROM fixture";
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
			double local_x = query.value("local_x").toDouble();
			double local_y = query.value("local_y").toDouble();
			double local_z = query.value("local_z").toDouble();
			double local_rx = query.value("local_rx").toDouble();
			double local_ry = query.value("local_ry").toDouble();
			double local_rz = query.value("local_rz").toDouble();
			double inner_x = query.value("inner_x").toDouble();
			double inner_y = query.value("inner_y").toDouble();
			double inner_z = query.value("inner_z").toDouble();
			double inner_rx = query.value("inner_rx").toDouble();
			double inner_ry = query.value("inner_ry").toDouble();
			double inner_rz = query.value("inner_rz").toDouble();
			double color_r = query.value("color_r").toDouble();
			double color_g = query.value("color_g").toDouble();
			double color_b = query.value("color_b").toDouble();
			QString path = query.value("path").toString();

			one_info.model_name = trans_tool.QString_To_stdString(name);
			one_info.trans_from_last.setValue(local_x, local_y, local_z, local_rx, local_ry, local_rz);
			one_info.trans_from_inner.setValue(inner_x, inner_y, inner_z, inner_rx, inner_ry, inner_rz);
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

bool CDatabase_fixture::insert_one(InfoSetting _info)
{
	bool res_if = false;

	connectDB();
	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "INSERT INTO fixture VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
	//预处理
	query.prepare(sql);
	//绑定数据（顺序不能乱）
	query.addBindValue(QString::fromUtf8(_info.model_name));
	
	query.addBindValue(_info.trans_from_last.x_);
	query.addBindValue(_info.trans_from_last.y_);
	query.addBindValue(_info.trans_from_last.z_);
	query.addBindValue(_info.trans_from_last.rx_);
	query.addBindValue(_info.trans_from_last.ry_);
	query.addBindValue(_info.trans_from_last.rz_);

	query.addBindValue(_info.trans_from_inner.x_);
	query.addBindValue(_info.trans_from_inner.y_);
	query.addBindValue(_info.trans_from_inner.z_);
	query.addBindValue(_info.trans_from_inner.rx_);
	query.addBindValue(_info.trans_from_inner.ry_);
	query.addBindValue(_info.trans_from_inner.rz_);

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

bool CDatabase_fixture::delete_one(QString _dhName)
{
	bool res_if = false;

	connectDB();
	// 判断数据在不在
	if (!isDataExists(_dhName)) {
		QMessageBox::warning(nullptr, "提示", "数据不存在！");
		return res_if;
	}
	QString sql = "DELETE FROM fixture WHERE name=?";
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

bool CDatabase_fixture::update_one(InfoSetting _info)
{
	bool res_if = false;

	connectDB();
	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "UPDATE fixture SET local_x=?,local_y=?,local_z=?,local_rx=?,local_ry=?,local_rz=?,inner_x=?,inner_y=?,inner_z=?,inner_rx=?,inner_ry=?,inner_rz=?,color_r=?,color_g=?,color_b=?,path=? WHERE name=?";
	//预处理
	query.prepare(sql);
	//绑定
	query.addBindValue(QString::fromUtf8(_info.model_name));

	query.addBindValue(_info.trans_from_last.x_);
	query.addBindValue(_info.trans_from_last.y_);
	query.addBindValue(_info.trans_from_last.z_);
	query.addBindValue(_info.trans_from_last.rx_);
	query.addBindValue(_info.trans_from_last.ry_);
	query.addBindValue(_info.trans_from_last.rz_);

	query.addBindValue(_info.trans_from_inner.x_);
	query.addBindValue(_info.trans_from_inner.y_);
	query.addBindValue(_info.trans_from_inner.z_);
	query.addBindValue(_info.trans_from_inner.rx_);
	query.addBindValue(_info.trans_from_inner.ry_);
	query.addBindValue(_info.trans_from_inner.rz_);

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

bool CDatabase_fixture::isDataExists(QString _dhName)
{
	connectDB();

	QSqlQuery query(sql_db_); //执行操作类对象
	QString sql = "SELECT * FROM fixture WHERE name=?";
	query.prepare(sql);  //预处理
	query.addBindValue(_dhName); //绑定
	query.exec();  //执行
	return query.next(); //只需要返回后面有没有数据
}

bool CDatabase_fixture::connectDB()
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