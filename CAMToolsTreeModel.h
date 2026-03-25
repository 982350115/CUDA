#ifndef CAMTOOLSTREEMODEL_H
#define CAMTOOLSTREEMODEL_H

#include <QAbstractItemModel>

// 打开关闭拖放操作
//#define  USE_DRAG

class CAMToolsTreeModel : public QAbstractItemModel
{
	Q_OBJECT

public:
	CAMToolsTreeModel(QObject* parent = nullptr);
	~CAMToolsTreeModel();

	// 数据
	virtual QVariant data(const QModelIndex& index, int role) const Q_DECL_OVERRIDE;
	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const Q_DECL_OVERRIDE;
	virtual QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const Q_DECL_OVERRIDE;
	virtual QModelIndex parent(const QModelIndex& index) const Q_DECL_OVERRIDE;
	virtual int rowCount(const QModelIndex& parent = QModelIndex()) const Q_DECL_OVERRIDE;
	virtual int columnCount(const QModelIndex& parent = QModelIndex()) const Q_DECL_OVERRIDE;

	// 删除操作
	virtual bool removeRows(int position, int rows, const QModelIndex& parent) Q_DECL_OVERRIDE;

	// 拖放操作
#ifdef USE_DRAG
	Qt::ItemFlags flags(const QModelIndex& index) const Q_DECL_OVERRIDE;
	virtual Qt::DropActions supportedDragActions() const Q_DECL_OVERRIDE;
	virtual Qt::DropActions supportedDropActions() const Q_DECL_OVERRIDE;
	virtual QStringList mimeTypes() const Q_DECL_OVERRIDE;
	virtual QMimeData* mimeData(const QModelIndexList& indexes) const Q_DECL_OVERRIDE;
	virtual bool dropMimeData(const QMimeData* mimeData, Qt::DropAction action, int row, int column, const QModelIndex& parent) Q_DECL_OVERRIDE;
#endif

	robot_component* rootItem_ = nullptr;

private:

	void removeNode(robot_component* parent, robot_component* node);
	robot_component* nodeForIndex(const QModelIndex& index) const;

	robot_component_ptr remove_item_ = nullptr;

};

#endif // CAMTOOLSTREEMODEL_H
