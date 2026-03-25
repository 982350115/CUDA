#include "stdafx.h"
#include "defines_qt.h"
#include "CFormObstacleSet.h"
#include "repository_robot.h"
#include "repository_station.h"
#include "QtCheckBoxDelegate.h"
#include "singleton.h"
#include "robot_component.h"

CFormObstacleSet::CFormObstacleSet(QWidget *parent, robot_component* _cobject)
	//: QWidget(parent)
{
	ui.setupUi(this);

	initialTable();

	ctl_object = new repository_robot();
	ctl_object = _cobject;

	ui.lineEdit_Name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
}

CFormObstacleSet::~CFormObstacleSet()
{}

void CFormObstacleSet::initialTable()
{
	model = new QStandardItemModel(0, 2, this);
	ui.tableView_obstaclesSelect->setModel(model);

	//view设置标题栏
	model->setHorizontalHeaderLabels(QStringList() << "可作为障碍的部件" << "是否选中");

	//view设置标题栏缩放策略
	ui.tableView_obstaclesSelect->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);

	std::vector<PTR_robot_component> _objects = singleton<repository_station>::get_instance()->collectAllEntities();

	//model插入数据
	for (int i = 0; i < _objects.size(); i++)
	{
		int newRow = model->rowCount();//获取当前行数
		model->insertRow(newRow, QModelIndex());//插入一行
		model->setData(model->index(newRow, 0), QString::fromUtf8(_objects[i]->get_name()));//插入数据
	}

	ui.tableView_obstaclesSelect->setItemDelegateForColumn(1, new QtCheckBoxDelegate(QtCheckBoxDelegate::CheckBoxPaintType::OwnerDraw, this));
	//ui.tableView_obstaclesSelect->setItemDelegateForColumn(1, new CheckBoxDelegate(CheckBoxDelegate::CheckBoxPaintType::OwnerDraw, this));
	//ui.tableView_obstaclesSelect->setItemDelegateForColumn(2, new CheckBoxDelegate(CheckBoxDelegate::CheckBoxPaintType::DrawImage, this));
}

void CFormObstacleSet::slotObstacleSelectedDone()
{
	_colision_objects.clear();

	//循环表格，获取checkbox选中的行数据
	for (int i = 0; i < ui.tableView_obstaclesSelect->model()->rowCount(); ++i) {
		
		QModelIndex index_ = ui.tableView_obstaclesSelect->model()->index(i, 1);

		bool if_sel = ui.tableView_obstaclesSelect->model()->data(index_, Qt::UserRole).toBool();

		if (if_sel)
		{
			//ctl_object->
		}
	}
}
