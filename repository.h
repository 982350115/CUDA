#pragma once

#include <QAbstractListModel>

#include "robot_component.h"

class CAMTOOLSQILIB_EXPORT repository : public robot_component_composite, public QAbstractListModel
{
	using base_class = robot_component_composite;
public:
	repository(void);
	virtual ~repository(void);

	//virtual std::string type_name() override { return "repository"; }
	virtual void	init() override;

	// QT表格
	int			rowCount(const QModelIndex& parent = QModelIndex()) const override;
	int			columnCount(const QModelIndex& parent = QModelIndex()) const override;
	QVariant	data(const QModelIndex& index, int role) const;
	QVariant	headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;


	///////////////////////////////////////////////////////////////////////////
	// 曲线
	//virtual void get_selected_edge(vtkActor* _edge_actor, int _edge_id, lcg_edge_ptr& _edge_){}


protected:

	QWidget* parentWidget_ = nullptr;		// 父窗口

};

#ifdef USE_CEREAL

CEREAL_REGISTER_TYPE(repository);
CEREAL_REGISTER_POLYMORPHIC_RELATION(robot_component_composite, repository)

#endif