#include "stdafx.h"
#include "CDlgFileSet.h"
#include "CDatabase_Order.h"

CDlgFileSet::CDlgFileSet(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	initialize();
}

CDlgFileSet::~CDlgFileSet()
{}

void CDlgFileSet::initialize()
{
	//// 初始化界面
	ui.tableWidget_Unstandard->setColumnCount(2);
	ui.tableWidget_Standard->setColumnCount(2);

	QTableWidgetItem item1;// = new QTableWidgetItem;
	QTableWidgetItem item2;// = new QTableWidgetItem;

	//设置显示内容
	item1.setText("序号");
	item2.setText("代码");

	//设置水平表头
	ui.tableWidget_Unstandard->setHorizontalHeaderItem(0, &item1);
	ui.tableWidget_Unstandard->setHorizontalHeaderItem(1, &item2);
	//设置最后一列填充整个表
	ui.tableWidget_Unstandard->horizontalHeader()->setStretchLastSection(true);

	QTableWidgetItem item3;// = new QTableWidgetItem;
	QTableWidgetItem item4;// = new QTableWidgetItem;

	//设置显示内容
	item3.setText("序号");
	item4.setText("代码");
	//设置水平表头
	ui.tableWidget_Standard->setHorizontalHeaderItem(0, &item3);
	ui.tableWidget_Standard->setHorizontalHeaderItem(1, &item4);
	//设置最后一列填充整个表
	ui.tableWidget_Standard->horizontalHeader()->setStretchLastSection(true);

	// 读取数据
	std::vector<InfoOrdersCp> orders = db_tool.query_all();

	// 显示
	ui.tableWidget_Standard->insertRow(orders.size());
	ui.tableWidget_Unstandard->insertRow(orders.size());

	for (int i = 0; i < orders.size(); i++)
	{
		int curRow = ui.tableWidget_Unstandard->rowCount();
		ui.tableWidget_Unstandard->insertRow(curRow);
		ui.tableWidget_Standard->insertRow(curRow);

		QTableWidgetItem* item_1 = new QTableWidgetItem;
		QTableWidgetItem* item_2 = new QTableWidgetItem;
		QTableWidgetItem* item_u = new QTableWidgetItem;
		QTableWidgetItem* item_s = new QTableWidgetItem;

		//设置显示内容
		item_1->setFlags(item_1->flags() & ~Qt::ItemIsEditable);
		item_1->setText(QString::number(i));
		item_2->setFlags(item_2->flags() & ~Qt::ItemIsEditable);
		item_2->setText(QString::number(i));
		item_u->setText(orders.at(i).order_unstd);
		item_s->setText(orders.at(i).order_std);

		ui.tableWidget_Unstandard->setItem(curRow, 0, item_1);
		ui.tableWidget_Unstandard->setItem(curRow, 1, item_u);

		ui.tableWidget_Standard->setItem(curRow, 0, item_2);
		ui.tableWidget_Standard->setItem(curRow, 1, item_s);
	}
}
