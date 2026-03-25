#include "stdafx.h"
#include "CFormGCoord.h"
#include "defines_qt.h"
#include "BufferSetting.h"

CFormGCoord::CFormGCoord(QWidget* parent, robot_component* _cobject)
	//: QWidget(parent)
{
	ui.setupUi(this);

	//ctl_object = new robot_component();
	//ctl_object = _cobject;
	//std::string str = ctl_object->get_name();

	initWidget();
}

CFormGCoord::~CFormGCoord()
{}

void CFormGCoord::initWidget()
{
	//// 初始化界面
	ui.tableWidget->setColumnCount(7);

	QTableWidgetItem* item0 = new QTableWidgetItem;
	QTableWidgetItem* item1 = new QTableWidgetItem;
	QTableWidgetItem* item2 = new QTableWidgetItem;
	QTableWidgetItem* item3 = new QTableWidgetItem;
	QTableWidgetItem* item4 = new QTableWidgetItem;
	QTableWidgetItem* item5 = new QTableWidgetItem;
	QTableWidgetItem* item6 = new QTableWidgetItem;

	//设置显示内容
	item0->setText("G代码");
	item1->setText("X");
	item2->setText("Y");
	item3->setText("Z");
	item4->setText("RX");
	item5->setText("RY");
	item6->setText("RZ");

	//设置水平表头
	ui.tableWidget->setHorizontalHeaderItem(0, item0);
	ui.tableWidget->setHorizontalHeaderItem(1, item1);
	ui.tableWidget->setHorizontalHeaderItem(2, item2);
	ui.tableWidget->setHorizontalHeaderItem(3, item3);
	ui.tableWidget->setHorizontalHeaderItem(4, item4);
	ui.tableWidget->setHorizontalHeaderItem(5, item5);
	ui.tableWidget->setHorizontalHeaderItem(6, item6);

	// 读取数据
	std::vector<GCoord> g_values = dbTool_G.query_all();

	//BufferSetting::get_instance()->G_update_all(g_values);

	// 显示
	for (int i = 0; i < g_values.size(); i++)
	{
		int curRow = ui.tableWidget->rowCount();
		ui.tableWidget->insertRow(curRow);

		QTableWidgetItem* item0 = new QTableWidgetItem;
		QTableWidgetItem* item1 = new QTableWidgetItem;
		QTableWidgetItem* item2 = new QTableWidgetItem;
		QTableWidgetItem* item3 = new QTableWidgetItem;
		QTableWidgetItem* item4 = new QTableWidgetItem;
		QTableWidgetItem* item5 = new QTableWidgetItem;
		QTableWidgetItem* item6 = new QTableWidgetItem;

		//设置显示内容
		item0->setFlags(item1->flags() & ~Qt::ItemIsEditable);

		item0->setText(g_values.at(i).G_code_);
		item1->setText(QString::number(g_values.at(i).coord_.x_, 'f', 3));
		item2->setText(QString::number(g_values.at(i).coord_.y_, 'f', 3));
		item3->setText(QString::number(g_values.at(i).coord_.z_, 'f', 3));
		item4->setText(QString::number(g_values.at(i).coord_.rx_, 'f', 3));
		item5->setText(QString::number(g_values.at(i).coord_.ry_, 'f', 3));
		item6->setText(QString::number(g_values.at(i).coord_.rz_, 'f', 3));

		ui.tableWidget->setItem(curRow, 0, item0);
		ui.tableWidget->setItem(curRow, 1, item1);
		ui.tableWidget->setItem(curRow, 2, item2);
		ui.tableWidget->setItem(curRow, 3, item3);
		ui.tableWidget->setItem(curRow, 4, item4);
		ui.tableWidget->setItem(curRow, 5, item5);
		ui.tableWidget->setItem(curRow, 6, item6);
	}
}

void CFormGCoord::slotDone()
{
	std::vector<GCoord> all_infos;

	int curRow = ui.tableWidget->rowCount();

	for (int i = 0; i < curRow; i++)
	{
		GCoord one_info;

		QString str0 = ui.tableWidget->item(i, 0)->text();//取出字符串
		QString str1 = ui.tableWidget->item(i, 1)->text();//取出字符串
		QString str2 = ui.tableWidget->item(i, 2)->text();//取出字符串
		QString str3 = ui.tableWidget->item(i, 3)->text();//取出字符串
		QString str4 = ui.tableWidget->item(i, 4)->text();//取出字符串
		QString str5 = ui.tableWidget->item(i, 5)->text();//取出字符串
		QString str6 = ui.tableWidget->item(i, 6)->text();//取出字符串

		one_info.G_code_    = str0;
		one_info.coord_.x_  = str1.toDouble();
		one_info.coord_.y_  = str2.toDouble();
		one_info.coord_.z_  = str3.toDouble();
		one_info.coord_.rx_ = str4.toDouble();
		one_info.coord_.ry_ = str5.toDouble();
		one_info.coord_.rz_ = str6.toDouble();

		all_infos.push_back(one_info);
	}

	dbTool_G.insert_all(all_infos);
}
