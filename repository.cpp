#include "StdAfx.h"

#include "CAMToolsQiPlugin.h"

#include "repository.h"

repository::repository(void)
{
	is_rendered_ = true;
}

repository::~repository(void)
{
}

void repository::init()
{
	base_class::init();
	parentWidget_ = CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow();
}

int repository::rowCount(const QModelIndex& parent /*= QModelIndex()*/) const
{
	return 0;
}

int repository::columnCount(const QModelIndex& parent /*= QModelIndex()*/) const
{
	return 0;
}

QVariant repository::data(const QModelIndex& index, int role) const
{
	return QVariant();
}

QVariant repository::headerData(int section, Qt::Orientation orientation, int role /*= Qt::DisplayRole*/) const
{
	return QVariant();
}
