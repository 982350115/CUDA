#include "stdafx.h"

#include <QMouseEvent>

#include "CAMToolsQiPlugin.h"

#include "robot_component.h"

#include "CAMToolsTreeView.h"

CAMToolsTreeView::CAMToolsTreeView(QWidget *parent)
	: QTreeView(parent)
{
	// 使能拖放
	// setDragDropMode(QAbstractItemView::DragDrop);
	//viewport()->setAcceptDrops(true);
	//setDropIndicatorShown(true);

	setContextMenuPolicy(Qt::CustomContextMenu);
	connect(this,
		SIGNAL(customContextMenuRequested(const QPoint &)),
		this,
		SLOT(onCustomContextMenu(const QPoint &)));

}

CAMToolsTreeView::~CAMToolsTreeView()
{

}

void CAMToolsTreeView::mouseDoubleClickEvent(QMouseEvent *event)
{
	QPoint point(event->pos());              //获取鼠标点击位置坐标点
	QModelIndex index = indexAt(point);    //取出坐标点处的modelindex
	if (event->button() == Qt::LeftButton)
	{
		if (index.isValid())                //判断index是否是有效的
		{
			robot_component* t = static_cast<robot_component*>(index.internalPointer());
			if (t)
			{
				t->on_double_click();
			}
		}
	}
}

void CAMToolsTreeView::mousePressEvent(QMouseEvent *event)
{
	QTreeView::mousePressEvent(event);

	QPoint point(event->pos());					//获取鼠标点击位置坐标点
	QModelIndex index = indexAt(point);			//取出坐标点处的modelindex
	if (event->button() == Qt::LeftButton)
	{
		if (index.isValid())					//判断index是否是有效的
		{
			robot_component* t = static_cast<robot_component*>(index.internalPointer());
			if (t)
			{
				t->on_mouse_press();
			}
			if (t && observer_)
			{
				observer_->OnUpdate(t);
			}
		}
	}
}

void CAMToolsTreeView::keyPressEvent(QKeyEvent *event)
{
	QModelIndex currentIndex = this->currentIndex();

	if (event->key() == Qt::Key_Left && currentIndex.isValid())
	{
		this->collapse(this->isExpanded(currentIndex) ? currentIndex : currentIndex.parent());
	}
	else if ((event->modifiers() == Qt::ControlModifier) && (event->key() == Qt::Key_Up))
	{ 
		if (currentIndex.isValid())					//判断index是否是有效的
		{
			robot_component* t = static_cast<robot_component*>(currentIndex.internalPointer());
			if (t)
			{
				t->move_backward();
				CAMToolsQiPlugin::camtools_plugin_ptr_->setTreeViewModel();
			}
		}
	}
	else if ((event->modifiers() == Qt::ControlModifier) && (event->key() == Qt::Key_Down))
	{
		if (currentIndex.isValid())					//判断index是否是有效的
		{
			robot_component* t = static_cast<robot_component*>(currentIndex.internalPointer());
			if (t)
			{
				t->move_forward();
				CAMToolsQiPlugin::camtools_plugin_ptr_->setTreeViewModel();
			}
		}
	}
	else
	{

		QTreeView::keyPressEvent(event);
	}
}

void CAMToolsTreeView::onCustomContextMenu(const QPoint &point)
{
	QModelIndex index = indexAt(point);
	if (index.isValid())
	{
		QMenu menu;
		QModelIndex index = currentIndex();
		robot_component* t = static_cast<robot_component*>(index.internalPointer());
		if (t)
		{
			t->set_menu(&menu);
			t->on_context_menu();
		}
		menu.exec(viewport()->mapToGlobal(point));
	}
}

QDocTreeViewObserver::QDocTreeViewObserver()
{
}

QDocTreeViewObserver::~QDocTreeViewObserver()
{
}