#include "stdafx.h"

#include <QStyleFactory>

#include "QCAMToolsTreeWidget.h"

QCAMToolsTreeWidget::QCAMToolsTreeWidget(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	InitTreeWidget();
}

QCAMToolsTreeWidget::~QCAMToolsTreeWidget()
{}

void QCAMToolsTreeWidget::setModel(QAbstractItemModel* _model)
{
	ui.treeView->setModel(_model);
	ui.treeView->expandAll();
}

void QCAMToolsTreeWidget::InitTreeWidget()
{
	ui.treeView->setStyle(QStyleFactory::create("windows"));

	ui.treeView->setObjectName(QString::fromUtf8("fatherwidget"));
	ui.treeView->setContextMenuPolicy(Qt::CustomContextMenu);
	ui.treeView->setStyleSheet(QString::fromUtf8("#fatherwidget{border-style:none;background:transparent;color: white; font-size: 16px;}"));
	ui.treeView->setWindowFlags(Qt::FramelessWindowHint);
	ui.treeView->setAttribute(Qt::WA_TranslucentBackground, true);
	ui.treeView->setHeaderHidden(true);

	QList<QString> allRobotItem(QStringList{ "robot", "status", "model" });
	TopItem_robot_ptr = std::make_shared<QTreeWidgetItem>(allRobotItem);
	//ui.treeView->ad(&(*TopItem_robot_ptr));
	QVariant var_robot(1);
	TopItem_robot_ptr->setData(0, Qt::UserRole, var_robot);
}

robot_component* QCAMToolsTreeWidget::get_current_robot_component()
{
	QModelIndex index = ui.treeView->currentIndex();
	robot_component* t = static_cast<robot_component*>(index.internalPointer());
	if (t)
	{
		return t;
	}
	else
	{
		return nullptr;
	}
}
