#include "stdafx.h"
#include "CDatabase_G.h"

CDatabase_G::CDatabase_G()
{

}

CDatabase_G::~CDatabase_G()
{

}

void CDatabase_G::insert_all(std::vector<GCoord> _infos)
{
	int num = _infos.size();
	for (int i = 0; i < num; i++)
	{
		update_one(_infos.at(i));
	}
}

std::vector<GCoord> CDatabase_G::query_all()
{
	std::vector<GCoord> res_all;

	connectDB();
	QString order = "SELECT * FROM G_address";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(order);

	if (query.exec()) {
		while (query.next()) {  //判断后面有没有数据
			GCoord one_info;

			one_info.G_code_    = query.value("GCode").toString();
			one_info.coord_.x_  = query.value("X").toDouble();
			one_info.coord_.y_  = query.value("Y").toDouble();
			one_info.coord_.z_  = query.value("Z").toDouble();
			one_info.coord_.rx_ = query.value("RX").toDouble();
			one_info.coord_.ry_ = query.value("RY").toDouble();
			one_info.coord_.rz_ = query.value("RZ").toDouble();

			res_all.push_back(one_info);
		}
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_all;
}

bool CDatabase_G::update_one(GCoord _val)
{
	bool res_if = false;

	connectDB();
	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "UPDATE G_address SET X=?,Y=?,Z=?,RX=?,RY=?,RZ=? WHERE GCode=?";
	//预处理
	query.prepare(sql);
	//绑定
	query.addBindValue(_val.coord_.x_);
	query.addBindValue(_val.coord_.y_);
	query.addBindValue(_val.coord_.z_);
	query.addBindValue(_val.coord_.rx_);
	query.addBindValue(_val.coord_.ry_);
	query.addBindValue(_val.coord_.rz_);
	query.addBindValue(_val.G_code_);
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

bool CDatabase_G::isDataExists(QString _code)
{
	connectDB();
	QSqlQuery query(sql_db_); //执行操作类对象
	QString sql = "SELECT * FROM G_address WHERE GCode=?";
	query.prepare(sql);  //预处理
	query.addBindValue(_code); //绑定
	query.exec();  //执行
	return query.next(); //只需要返回后面有没有数据
}

bool CDatabase_G::connectDB()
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