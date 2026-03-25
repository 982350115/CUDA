#include "stdafx.h"
#include "CDatabase_tool.h"
#include "defines_qt.h"

CDatabase_tool::CDatabase_tool()
{
	//connectDB();
}

CDatabase_tool::~CDatabase_tool()
{

}

std::vector<InfoSetting> CDatabase_tool::query_all()
{
	connectDB();

	std::vector<InfoSetting> res_all;

	QString order = "SELECT * FROM tool";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(order);

	if (query.exec()) {
		while (query.next()) {  //判断后面有没有数据
			InfoSetting one_info;

			//取出每列的数据
			QString name				   = query.value("name").toString();
			one_info.model_name			   = trans_tool.QString_To_stdString(name);
			one_info.tool_type			   = query.value("type").toInt();
			one_info.tool_id			   = query.value("tool_id").toInt();
			one_info.tool_radius		   = query.value("tool_radius").toDouble(); 
			one_info.tool_angle			   = query.value("tool_angle").toDouble(); 
			one_info.tool_radius_nose      = query.value("tool_radius_nose").toDouble();
			one_info.tool_blade_length     = query.value("tool_length_blade").toDouble();
			one_info.tool_radius_handle    = query.value("tool_radius_handle").toDouble();
			one_info.tool_length		   = query.value("tool_length").toDouble();
			one_info.tool_stretch_length   = query.value("tool_length_stretch").toDouble();
			one_info.color.R			   = query.value("color_r").toDouble();
			one_info.color.G			   = query.value("color_g").toDouble();
			one_info.color.B			   = query.value("color_b").toDouble();
			QString path				   = query.value("tool_path").toString();
			one_info.model_path			   = trans_tool.QString_To_stdString(path);

			one_info.handle_stretch_radius = query.value("handle_stretch_radius").toDouble();
			one_info.handle_stretch_length = query.value("handle_stretch_length").toDouble();
			QString stretch_name		   = query.value("handle_stretch_name").toString();
			one_info.handle_stretch_name   = trans_tool.QString_To_stdString(stretch_name);
			
			QString handle_name			   = query.value("handle_name").toString();
			one_info.handle_name		   = trans_tool.QString_To_stdString(handle_name);
			
			res_all.push_back(one_info);
		}
	}
	else {
		QString text = query.lastError().text();
		QMessageBox::warning(nullptr, "提示", text);
	}

	return res_all;
}

bool CDatabase_tool::insert_one(InfoSetting _info)
{
	bool res_if = false;

	connectDB();

	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "INSERT INTO tool VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
	//预处理
	query.prepare(sql);
	//绑定数据（顺序不能乱）
	query.addBindValue(QString::fromUtf8(_info.model_name));
	query.addBindValue(_info.tool_type);
	query.addBindValue(_info.tool_id);
	query.addBindValue(_info.tool_radius);
	query.addBindValue(_info.tool_angle);
	query.addBindValue(_info.tool_radius_nose);
	query.addBindValue(_info.tool_blade_length);
	query.addBindValue(_info.tool_radius_handle);
	query.addBindValue(_info.tool_length);
	query.addBindValue(_info.tool_stretch_length);
	query.addBindValue(_info.color.R);
	query.addBindValue(_info.color.G);
	query.addBindValue(_info.color.B);
	query.addBindValue(QString::fromUtf8(_info.model_path));
	query.addBindValue(_info.handle_stretch_radius);
	query.addBindValue(_info.handle_stretch_length);
	query.addBindValue(QString::fromUtf8(_info.handle_stretch_name));
	query.addBindValue(QString::fromUtf8(_info.handle_name));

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

bool CDatabase_tool::delete_one(QString _dhName)
{
	bool res_if = false;

	connectDB();

	// 判断数据在不在
	if (!isDataExists(_dhName)) {
		QMessageBox::warning(nullptr, "提示", "数据不存在！");
		return res_if;
	}
	QString sql = "DELETE FROM tool WHERE name=?";
	QSqlQuery query(sql_db_); //执行操作类对象
	query.prepare(sql);
	query.addBindValue(_dhName);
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

bool CDatabase_tool::delete_all()
{
	bool res_if = false;

	connectDB();

	QString sql = "DELETE FROM tool";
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

bool CDatabase_tool::update_one(InfoSetting _info)
{
	bool res_if = false;

	connectDB();

	//操作类对象
	QSqlQuery query(sql_db_); //执行操作类对象
	//预处理的SQL语句
	QString sql = "UPDATE tool SET type=?,tool_id=?,tool_radius=?,tool_radius_nose=?,tool_length_blade=?,tool_radius_handle=?,tool_length=?,tool_length_stretch=?,color_r=?,color_g=?,color_b=?,tool_path=?,handle_stretch_radius=?,handle_stretch_length=?,handle_stretch_name=?,handle_name=? WHERE name=?";
	//预处理
	query.prepare(sql);
	//绑定
	query.addBindValue(_info.tool_type);
	query.addBindValue(_info.tool_id);
	query.addBindValue(_info.tool_radius);
	query.addBindValue(_info.tool_angle);
	query.addBindValue(_info.tool_radius_nose);
	query.addBindValue(_info.tool_blade_length);
	query.addBindValue(_info.tool_radius_handle);
	query.addBindValue(_info.tool_length);
	query.addBindValue(_info.tool_stretch_length);
	query.addBindValue(_info.color.R);
	query.addBindValue(_info.color.G);
	query.addBindValue(_info.color.B);
	query.addBindValue(QString::fromUtf8(_info.model_path));
	query.addBindValue(_info.handle_stretch_radius);
	query.addBindValue(_info.handle_stretch_length);
	query.addBindValue(QString::fromUtf8(_info.handle_stretch_name));
	query.addBindValue(QString::fromUtf8(_info.handle_name));
	query.addBindValue(QString::fromUtf8(_info.model_name));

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

bool CDatabase_tool::isDataExists(QString _dhName)
{
	connectDB();

	QSqlQuery query(sql_db_); //执行操作类对象
	QString sql = "SELECT * FROM tool WHERE name=?";
	query.prepare(sql);  //预处理
	query.addBindValue(_dhName); //绑定
	query.exec();  //执行
	return query.next(); //只需要返回后面有没有数据
}

bool CDatabase_tool::connectDB()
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