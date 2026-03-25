#include "stdafx.h"
#include "CFormShowWarning.h"
#include "BufferWarning.h"

CFormShowWarning::CFormShowWarning(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	initWidget();
}

CFormShowWarning::~CFormShowWarning()
{}


void CFormShowWarning::initWidget()
{
	//// 设置信息关联
	BufferWarning::get_instance()->RegisterObserver(this);
	
	//// 初始化界面
	ui.tableWidget_Warning->setColumnCount(3);

	QTableWidgetItem* item1 = new QTableWidgetItem;
	QTableWidgetItem* item2 = new QTableWidgetItem;
	QTableWidgetItem* item3 = new QTableWidgetItem;

	//设置显示内容
	item1->setText("行号");
	item2->setText("G代码");
	item3->setText("警告信息");

	//设置水平表头
	ui.tableWidget_Warning->setHorizontalHeaderItem(0, item1);
	ui.tableWidget_Warning->setHorizontalHeaderItem(1, item2);
	ui.tableWidget_Warning->setHorizontalHeaderItem(2, item3);

	//设置最后一列填充整个表
	ui.tableWidget_Warning->horizontalHeader()->setStretchLastSection(true);
}

void CFormShowWarning::clearAll()
{
	ui.tableWidget_Warning->clear();
	initWidget();
	counter = 0;
}

void CFormShowWarning::insertWarning(InfoWarning _info)
{
	int curRow = ui.tableWidget_Warning->rowCount();
	ui.tableWidget_Warning->insertRow(curRow);

	QTableWidgetItem* item1 = new QTableWidgetItem;
	QTableWidgetItem* item2 = new QTableWidgetItem;
	QTableWidgetItem* item3 = new QTableWidgetItem;

	//设置显示内容
	item1->setText(QString::number(_info.Gcode_ID));
	item2->setText(QString::fromUtf8(_info.Gcode_line.c_str() ) );
	item3->setText(QString::fromUtf8( _info.warn_info.c_str() ) );

	ui.tableWidget_Warning->setItem(curRow, 0, item1);
	ui.tableWidget_Warning->setItem(curRow, 1, item2);
	ui.tableWidget_Warning->setItem(curRow, 2, item3);
}

void CFormShowWarning::Update(SubjectRaw& subject)
{
	int num = BufferWarning::get_instance()->number();

	if (num > 0)
	{
		InfoWarning last_info = BufferWarning::get_instance()->get_id(num-1);

		insertWarning(last_info);
	}
	else
	{
		clearAll();
	}
}
