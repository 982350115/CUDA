#include "stdafx.h"
#include "CAMToolsDispatcher.h"
#include "repository_station.h"
#include "repository_frame.h"
#include "repository_robot.h"
#include "repository_tool.h"
#include "repository_machineTool.h"
#include "repository_paths.h"
#include "repository_path.h"
#include "repository_machineNode_Base.h"
#include "repository_workpiece.h"
#include "repository_storage_tool.h"
#include "repository_tools.h"
#include "repository_handles.h"
#include "repository_handles_extension.h"
#include "repository_storage_memory.h"
#include "repository_fixtures.h"
#include "repository_pointclouds.h"
#include "repository_pointcloud.h"

CAMToolsDispatcher::CAMToolsDispatcher()
{
	name_ = "workstation";
}
CAMToolsDispatcher::~CAMToolsDispatcher()
{

}

void CAMToolsDispatcher::handler_to_message(const std::wstring& _msg) const
{
	if (statusBar_)
	{
		QString msg = QString::fromStdWString(_msg);
		statusBar_->showMessage(msg);
	}
}

void CAMToolsDispatcher::handler_to_status_bar_value(int _status_bar_value) const
{
	if (progressBar_)
	{
		//if (progress_bar_min <= _status_bar_value && _status_bar_value <= progress_bar_max)
		//{
		//	progressBar_->setValue(_status_bar_value);
		//}
	}
}

void CAMToolsDispatcher::init()
{
	clear();

	//singleton<repository_station>::get_instance()->populate_parent();
	//add_component(singleton<repository_station>::get_instance());

	singleton<repository_machineTool>::get_instance()->populate_parent();
	add_component(singleton<repository_machineTool>::get_instance());

	PTR_repository_machineNodeBase r = std::make_shared<repository_machineNode_Base>();
	singleton<repository_machineTool>::get_instance()->add_component(r);

	singleton<repository_storage_tool>::get_instance()->populate_parent();
	add_component(singleton<repository_storage_tool>::get_instance());
	singleton<repository_storage_tool>::get_instance()->add_component(singleton<repository_handles>::get_instance());
	singleton<repository_storage_tool>::get_instance()->add_component(singleton<repository_handles_extension>::get_instance());
	singleton<repository_storage_tool>::get_instance()->add_component(singleton<repository_tools>::get_instance());
	
	singleton<repository_fixtures>::get_instance()->populate_parent();
	add_component(singleton<repository_fixtures>::get_instance());

	singleton<repository_paths>::get_instance()->populate_parent();
	add_component(singleton<repository_paths>::get_instance());

	singleton<repository_pointclouds>::get_instance()->populate_parent();
	add_component(singleton<repository_pointclouds>::get_instance());

	singleton<repository_storage_memory>::get_instance()->populate_parent();
	add_component(singleton<repository_storage_memory>::get_instance());

	base_class::init();

}