#include "stdafx.h"
#include "defines_qt.h"
#include "CTableView.h"
#include "repository_path.h"
#include "BufferFile.h"
#include "repository_machineTool.h"

CTableView::CTableView(QWidget*parent): QTableView(parent)
{
	//// 设置信息关联
	BufferFile::get_instance()->RegisterObserver(this);
	//connect(this, SIGNAL(clicked(QModelIndex)), this, SLOT(slot_clicked(QModelIndex)));    // 获取行号
	connect(this, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(slot_doubleClicked(QModelIndex)));    // 获取行号
	connect(this, SIGNAL(sendSimuLineId(int)), &(*singleton<repository_machineTool>::get_instance()), SLOT(slot_simulate_onePoint(int)));
}

CTableView::~CTableView()
{}

void CTableView::initialTable()
{
	// 计算页数
	num_all = GCodeFile.size();
	num_all_pages = (INT)num_all / num_every_page - 1;
	if (num_all_pages > 0)
	{
		emit sendMaxRang(num_all_pages);
	}

	// 初始化界面
	this->resizeColumnsToContents();
	this->resizeRowsToContents();
	this->setEditTriggers(QAbstractItemView::NoEditTriggers);
	this->setSelectionBehavior(QAbstractItemView::SelectRows);
	this->setMouseTracking(true);//important
	this->horizontalHeader()->setStretchLastSection(true);
	this->verticalHeader()->hide();//隐藏行号方法

	if (num_all < num_every_page)
		model_view.setRowCount(num_all);
	else
		model_view.setRowCount(num_every_page);
	model_view.setColumnCount(2);
	this->setModel(&model_view);

	QStringList  modelheader;
	modelheader << "行号" << "代码";
	model_view.setHorizontalHeaderLabels(modelheader);

	showPage(counter_page);
}

void CTableView::showPage(int _page_counter)
{
	clearPage();

	for (int i = 0; i < num_every_page; i++)
	{
		if (num_every_page* counter_page + i < num_all)
		{
			QStandardItem* pItem0 = new QStandardItem;
			QStandardItem* pItem1 = new QStandardItem;

			pItem0->setText(QString::number(GCodeFile.at(num_every_page * _page_counter + i).Gcode_ID));
			pItem1->setText(GCodeFile.at(num_every_page * _page_counter + i).Gcode_line);
			// 设置居中显示
			pItem0->setTextAlignment(Qt::AlignCenter);

			model_view.setItem(i, 0, pItem0);
			model_view.setItem(i, 1, pItem1);
		}
	}
}

void CTableView::clearPage()
{
	for (int row = 0; row < model_view.rowCount(); ++row)
	{
		for (int column = 0; column < model_view.columnCount(); ++column)
		{
			QModelIndex index = model_view.index(row, column);
			model_view.clearItemData(index);
		}
	}

}

void CTableView::slot_clicked(const QModelIndex& index)
{

}

void CTableView::slot_doubleClicked(const QModelIndex& index)
{
	int row = index.row();

	QStandardItem* item = model_view.item(row, 0);
	if (item) {
		QString data = item->text();
		// 处理数据
		int line_id = data.toInt();

		emit sendSimuLineId(line_id);
	}
}

void CTableView::slot_update_page(int _pageVal)
{
	clearPage();
	showPage(_pageVal);
}

void CTableView::Update(SubjectRaw& subject)
{
	GCodeFile.clear();
	GCodeFile = BufferFile::get_instance()->getGCodes();
	initialTable();
}
