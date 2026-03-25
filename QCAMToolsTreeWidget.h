#pragma once

#include <QWidget>
#include "ui_QCAMToolsTreeWidget.h"

class QCAMToolsTreeWidget : public QWidget
{
	Q_OBJECT

public:
	QCAMToolsTreeWidget(QWidget* parent = nullptr);
	~QCAMToolsTreeWidget();

	void setModel(QAbstractItemModel* _model);
	void InitTreeWidget();
	robot_component* get_current_robot_component();

	std::shared_ptr<QTreeWidgetItem> TopItem_robot_ptr = nullptr;


private:
	Ui::QCAMToolsTreeWidgetClass ui;
};
