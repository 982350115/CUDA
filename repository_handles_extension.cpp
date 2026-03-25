#include "stdafx.h"
#include "repository_handles_extension.h"
#include "repository_handle_extension.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_handles_extension::repository_handles_extension()
{
	name_ = "加长杆";
	type_name_ = "handles_e";
	icon_string_ = TOOL_16_ICON;

	std::shared_ptr<command_handles_extension> c = std::make_shared<command_handles_extension>();
	set_command(c);

	initial_tree();
}

repository_handles_extension::~repository_handles_extension()
{

}

void repository_handles_extension::initial_tree()
{
	std::vector<InfoSetting> all_info = db_tool.query_all();

	int num = all_info.size();
	for (int i = 0; i < num; i++)
	{
		PTR_repository_handle_e ptr_tool = std::make_shared<repository_handle_extension>();
		this->add_component(ptr_tool);
		ptr_tool->set_info(all_info.at(i));
		ptr_tool->set_name(all_info.at(i).model_name);
	}
}

void repository_handles_extension::insert_handleE(InfoSetting _info)
{
	db_tool.insert_one(_info);
}

void repository_handles_extension::delete_handleE(QString _name)
{
	db_tool.delete_one(_name);
}

void repository_handles_extension::update_handleE(InfoSetting _info)
{
	if (db_tool.isDataExists(QString::fromUtf8(_info.model_name)))
	{
		db_tool.update_one(_info);
	}
}

////////////////////////////////////////////////////////////////////
bool repository_handles_extension::if_has(std::string _toolName)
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


PTR_repository_handle_e repository_handles_extension::get_handleE(std::string _toolName)
{
	PTR_repository_handle_e res_tool = std::make_shared<repository_handle_extension>();

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	int num = all_components.size();
	for (int i = 0; i < num; i++)
	{
		if (all_components.at(i)->get_name() == _toolName)
		{
			res_tool = std::static_pointer_cast<repository_handle_extension>(all_components.at(i)->shared_from_this());
		}
	}

	return res_tool;
}

InfoSetting repository_handles_extension::get_handleE_info(std::string _toolName)
{
	PTR_repository_handle_e tool_ = get_handleE(_toolName);

	InfoSetting res_info = tool_->get_info();

	return res_info;
}
