#include "stdafx.h"
#include "CFormData.h"
#include "defines_qt.h"
#include "BufferSetting.h"

CFormData::CFormData(QWidget* parent, robot_component* _cobject)
	//: QWidget(parent)
{
	ui.setupUi(this);

	ctl_object = new robot_component();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();

	ui.lineEdit_name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));

	initWidget();
}

CFormData::~CFormData()
{}

void CFormData::initWidget()
{
	//// 初始化界面
	ui.tableWidget->setColumnCount(2);

	QTableWidgetItem* item1 = new QTableWidgetItem;
	QTableWidgetItem* item2 = new QTableWidgetItem;

	//设置显示内容
	item1->setText("地址");
	item2->setText("数据");

	//设置水平表头
	ui.tableWidget->setHorizontalHeaderItem(0, item1);
	ui.tableWidget->setHorizontalHeaderItem(1, item2);

	//设置最后一列填充整个表
	ui.tableWidget->horizontalHeader()->setStretchLastSection(true);

	// 读取数据
	if (ctl_object->get_name() == "D数据")
	{
		address_values = dbTool_D.query_all();
		title = "D";
		BufferSetting::get_instance()->D_update_all(address_values);
	}
	else if (ctl_object->get_name() == "H数据")
	{
		address_values = dbTool_H.query_all();
		title = "H";
		BufferSetting::get_instance()->H_update_all(address_values);
	}

	// 显示
	for (int i = 0; i < address_values.size(); i++)
	{
		int curRow = ui.tableWidget->rowCount();
		ui.tableWidget->insertRow(curRow);

		QTableWidgetItem* item1 = new QTableWidgetItem;
		QTableWidgetItem* item2 = new QTableWidgetItem;

		//设置显示内容
		item1->setFlags(item1->flags() & ~Qt::ItemIsEditable);
		item1->setText(title + QString::number(address_values.at(i).key));
		item2->setText(QString::number(address_values.at(i).value, 'f', 3));

		ui.tableWidget->setItem(curRow, 0, item1);
		ui.tableWidget->setItem(curRow, 1, item2);
	}

}

void CFormData::slotDone()
{
	std::vector<addressInfo> all_infos;

	int curRow = ui.tableWidget->rowCount();

	for (int i = 0; i < curRow; i++)
	{
		addressInfo one_info;

		QString str2   = ui.tableWidget->item(i, 1)->text();//取出字符串

		one_info.key   = i+1;
		one_info.value = str2.toDouble();

		all_infos.push_back(one_info);
	}
	
	if (ctl_object->get_name() == "D数据")
	{
		dbTool_D.insert_all(all_infos);
	}
	else if (ctl_object->get_name() == "H数据")
	{
		dbTool_H.insert_all(all_infos);
	}
}
