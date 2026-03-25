#include "stdafx.h"
#include "repository_handles.h"
#include "repository_handle.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_handles::repository_handles() 
{
	name_ = "刀柄";
	type_name_ = "handls";
	icon_string_ = TOOL_16_ICON;

	std::shared_ptr<command_handles> c = std::make_shared<command_handles>();
	set_command(c);

	initial_tree();
}

repository_handles::~repository_handles() {}

void repository_handles::initial_tree()
{
	std::vector<InfoSetting> all_info = db_tool.query_all();

	int num = all_info.size();
	for (int i = 0; i < num; i++)
	{
		PTR_repository_handle ptr_tool = std::make_shared<repository_handle>();
		this->add_component(ptr_tool);
		ptr_tool->set_info(all_info.at(i));
		ptr_tool->set_name(all_info.at(i).model_name);
	}
}

void repository_handles::insert_handle(InfoSetting _info)
{
	db_tool.insert_one(_info);
}

void repository_handles::delete_handle(QString _name)
{
	db_tool.delete_one(_name);
}

void repository_handles::update_handle(InfoSetting _info)
{
	if (db_tool.isDataExists(QString::fromUtf8(_info.model_name)))
	{
		db_tool.update_one(_info);
	}
}

////////////////////////////////////////////////////////////////////
bool repository_handles::if_has(std::string _toolName)
{
	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	int num = all_components.size();
	for (int i = 0; i < num; i++)
	{
		if (all_components.at(i)->get_name() == _toolName)
		{
			return true;
		}
	}

	return false;
}


PTR_repository_handle repository_handles::get_handle(std::string _toolName)
{
	PTR_repository_handle res_tool = std::make_shared<repository_handle>();

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	int num = all_components.size();
	for (int i = 0; i < num; i++)
	{
		if (all_components.at(i)->get_name() == _toolName)
		{
			res_tool = std::static_pointer_cast<repository_handle>(all_components.at(i)->shared_from_this());
		}
	}

	return res_tool;
}

InfoSetting repository_handles::get_handle_info(std::string _toolName)
{
	PTR_repository_handle tool_ = get_handle(_toolName);

	InfoSetting res_info = tool_->get_info();

	return res_info;
}