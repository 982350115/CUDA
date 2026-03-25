#include "stdafx.h"

#include <QMimeData>
#include <QNameSpace.h>
#include <QIcon>

#include "camtools_utility.h"
#include "UIUtility.h"
#include "robot_component.h"
#include "CAMToolsTreeModel.h"
//#include "tool_path_doc.h"

//#include "CAMToolsPluginACIS.h"

static const char s_treeNodeMimeType[] = "camtools/treenode";

CAMToolsTreeModel::CAMToolsTreeModel(QObject* parent)
	: QAbstractItemModel(parent)
{

}

CAMToolsTreeModel::~CAMToolsTreeModel()
{

}

QVariant CAMToolsTreeModel::data(const QModelIndex& index, int role) const
{
	if (role == Qt::DisplayRole)
	{
		robot_component* item = static_cast<robot_component*>(index.internalPointer());
		QString name = camtools_utility::ToQString(item->to_string());
		return QVariant(name);
	}
	else if (role == Qt::DecorationRole)
	{
		robot_component* item = static_cast<robot_component*>(index.internalPointer());
		QString str = QString::fromUtf8(item->icon_string_.c_str());
		//QImage  p(QString::fromUtf8(item->icon_string_.c_str()));
		//QImage  p1 = p.scaled(18, 18, Qt::IgnoreAspectRatio);
		QPixmap pp(QString::fromUtf8(item->icon_string_.c_str()));
		QIcon ic(pp);
		return QVariant(ic);
		//return QPixmap(QString::fromUtf8(item->icon_string_.c_str()));
	}
	//else if (role == Qt::TextColorRole)	VC17
	//else if(role == Qt::BackgroundRole)
	//{
	//	return QVariant();
	//	/*robot_component* item = static_cast<robot_component*>(index.internalPointer());
	//	if (item->is_rendered_)
	//	{
	//		return QColor(Qt::white);
	//	}
	//	else
	//	{
	//		return QColor(Qt::gray);
	//	}*/
	//}
	/*else if (role == Qt::ForegroundRole)
	{
		return QVariant(QColor("#000000"));
	}*/
	//else if (role == Qt::FontRole && index.column() == 0) 
	//{
	//	robot_component* item = static_cast<robot_component*>(index.internalPointer());
	//	if (item->is_active_)
	//	{
	//		QFont font;
	////		font.setBold(true);
	//		return font;
	//	}
	//	else
	//	{
	//		QFont font;
	//		return font;
	//	}
	//}
	else
	{
		if (!index.isValid())
			return QVariant();

		if (role != Qt::DisplayRole)
			return QVariant();

		return QString::fromStdString("name");
	}
}

QVariant CAMToolsTreeModel::headerData(int section, Qt::Orientation orientation,
	int role) const
{

	//std::string name = rootItem_->get_name();
	//std::wstring str = camtools_utility::string_to_wstring(name);

	//if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
	//{
	//	return QString::fromStdWString(str);
	//}

	//return QVariant();
	return QVariant(QString::fromStdString("name"));

}

QModelIndex CAMToolsTreeModel::index(int row, int column, const QModelIndex& parent) const
{
	if (!hasIndex(row, column, parent))
		return QModelIndex();

	robot_component* parentItem = nullptr;

	// 如果父模型索引无效，父项是根项
	if (!parent.isValid())
	{
		parentItem = rootItem_;
	}
	// 如果父模型存在，返回父树项
	else
	{
		parentItem = static_cast<robot_component*>(parent.internalPointer());
	}

	// 返回父树项的相应树项
	robot_component* childItem = parentItem->component_n(row).get();

	// 创建模型索引
	if (childItem)
		return createIndex(row, column, childItem);

	return QModelIndex();

}

QModelIndex CAMToolsTreeModel::parent(const QModelIndex& index) const
{
	if (!index.isValid())
		return QModelIndex();

	robot_component* childItem = static_cast<robot_component*>(index.internalPointer());

	robot_component* parentItem = childItem->get_parent();

	if (parentItem == rootItem_)
		return QModelIndex();

	return createIndex(parentItem->index_in_parent(), 0, parentItem);

}

int CAMToolsTreeModel::rowCount(const QModelIndex& parent) const
{
	robot_component* parentItem;
	if (parent.column() > 0)
		return 0;

	if (!parent.isValid())
	{
		parentItem = rootItem_;
	}
	else
	{
		parentItem = (robot_component*)(parent.internalPointer());
	}

	return parentItem->num_sub_tree_items();
}

int CAMToolsTreeModel::columnCount(const QModelIndex& parent /*= QModelIndex()*/) const
{
	return 1;
}

bool CAMToolsTreeModel::removeRows(int position, int rows, const QModelIndex& parent)
{
	robot_component* parentItem = (robot_component*)(parent.internalPointer());
	if (!parentItem)
		return false;

	beginRemoveRows(parent, position, position + rows - 1);
	remove_item_ = nodeForIndex(parent)->shared_from_this();
	parentItem->remove_component(position, rows);
	endRemoveRows();

	return true;
}


robot_component* CAMToolsTreeModel::nodeForIndex(const QModelIndex& index) const
{
	if (!index.isValid())
	{
		return rootItem_;
	}
	else
	{
		robot_component* parentItem = (robot_component*)(index.internalPointer());
		return parentItem;
	}
}


void CAMToolsTreeModel::removeNode(robot_component* parent, robot_component* node)
{
	const int row = node->index_in_parent();
	QModelIndex idx = createIndex(row, 0, node);
	beginRemoveRows(idx.parent(), row, row);
	node->get_parent()->remove_component(node);
	endRemoveRows();
}

#ifdef USE_DRAG

Qt::ItemFlags CAMToolsTreeModel::flags(const QModelIndex& index) const
{
	if (!index.isValid())
		return Qt::NoItemFlags;

	Qt::ItemFlags flags = QAbstractItemModel::flags(index);
	flags = flags | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled;

	return flags;
}

Qt::DropActions CAMToolsTreeModel::supportedDragActions() const
{
	return Qt::MoveAction;
}


Qt::DropActions CAMToolsTreeModel::supportedDropActions() const
{
	return Qt::MoveAction;
}


QStringList CAMToolsTreeModel::mimeTypes() const
{
	return QStringList() << s_treeNodeMimeType;
}


bool CAMToolsTreeModel::dropMimeData(const QMimeData* mimeData,
	Qt::DropAction action,
	int row,
	int column,
	const QModelIndex& parent)
{
	Q_ASSERT(action == Qt::MoveAction);
	Q_UNUSED(column);

	//test if the data type is the good one
	if (!mimeData->hasFormat(s_treeNodeMimeType))
	{
		return false;
	}
	QByteArray data = mimeData->data(s_treeNodeMimeType);
	QDataStream stream(&data, QIODevice::ReadOnly);
	qint64 senderPid;
	stream >> senderPid;
	if (senderPid != QCoreApplication::applicationPid())
	{
		// Let's not cast pointers that come from another process...
		return false;
	}

	robot_component* parentNode = nodeForIndex(parent);
	Q_ASSERT(parentNode);
	int count;
	stream >> count;
	if (row == -1)
	{
		// valid index means: drop onto item. I chose that this should insert
		// a child item, because this is the only way to create the first child of an item...
		// This explains why Qt calls it parent: unless you just support replacing, this
		// is really the future parent of the dropped items.
		if (parent.isValid())
			row = 0;
		else
			// invalid index means: append at bottom, after last toplevel
			row = rowCount(parent);
	}

	for (int i = 0; i < count; ++i)
	{
		// Decode data from the QMimeData
		qlonglong nodePtr;
		stream >> nodePtr;
		robot_component* node = reinterpret_cast<robot_component*>(nodePtr);

		// Adjust destination row for the case of moving an item
		// within the same parent, to a position further down.
		// Its own removal will reduce the final row number by one.
		if (node->index_in_parent() < row && parentNode == node->get_parent())
			--row;

		// Remove from old position
		remove_item_ = node->shared_from_this();
		robot_component* p = remove_item_->get_parent();

		removeNode(p, node);
		beginInsertRows(parent, row, row);
		parentNode->insert_child(row, remove_item_);
		endInsertRows();

		row++;
	}

	singleton<tool_path_doc>::get_instance()->on_transform_update();
	CAMToolsPluginACIS::camtools_plugin_ptr_->UpdateRender();

	return true;
}


QMimeData* CAMToolsTreeModel::mimeData(const QModelIndexList& indexes) const
{
	QMimeData* mimeData = new QMimeData;

	//QDataStream is independant on the OS or proc architecture
	//serialization of C++'s basic data types, like char, short, int, char *, etc.
	//Serialization of more complex data is accomplished
	//by breaking up the data into primitive units.
	QList<robot_component*> nodes;
	foreach(const QModelIndex & index, indexes)
	{
		robot_component* node = nodeForIndex(index);
		if (!nodes.contains(node))
		{
			nodes << node;
		}
	}

	QByteArray data; //a kind of RAW format for datas
	QDataStream stream(&data, QIODevice::WriteOnly);
	stream << QCoreApplication::applicationPid();
	stream << nodes.count();
	foreach(robot_component * node, nodes)
	{
		stream << reinterpret_cast<qlonglong>(node);
	}

	mimeData->setData(s_treeNodeMimeType, data);

	return mimeData;
}

#endif