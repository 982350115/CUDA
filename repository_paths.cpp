#include "stdafx.h"
#include "repository_paths.h"
#include "repository_path.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "CAMToolsQiPlugin.h"
#include "CStringTranslator.h"


repository_paths::repository_paths()
{
	name_ = "轨迹库";
	type_name_ = "paths";
	icon_string_ = TOOL_PATH_ICON;

	std::shared_ptr<command_paths> c = std::make_shared<command_paths>();
	set_command(c);
}

repository_paths::~repository_paths()
{

}

void repository_paths::import_Path()
{
	CStringTranslator trans_tool;

	QString dir = QDir::currentPath();
	QString file_path = QFileDialog::getOpenFileName(nullptr,
		QString::fromUtf8("请选择数控文件..."), dir,
		QString::fromUtf8("数控文件(*.nc);;文本文件(*.txt)"));

	if (!file_path.isEmpty())
	{
		PTR_repository_path r = std::make_shared<repository_path>();
		add_component(r);

		r->import_file(file_path);

		QString fileName = QFileInfo(file_path).fileName();
		r->set_name(trans_tool.QString_To_stdString(fileName));

		CAMToolsQiPlugin::camtools_plugin_ptr_->setTreeViewModel();
	}

}