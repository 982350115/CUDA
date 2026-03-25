#include "stdafx.h"
#include "repository_tools.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "repository_tool.h"

repository_tools::repository_tools()
{
	name_ = "刀具";
	type_name_ = "tools";
	icon_string_ = TOOL_16_ICON;

	std::shared_ptr<command_tools> c = std::make_shared<command_tools>();
	set_command(c);

	initial_tree();
}

repository_tools::~repository_tools()
{

}

void repository_tools::insert_tools(std::vector<InfoSetting> _allTools)
{
	int num_tool = _allTools.size();
	for (int i = 0; i < num_tool; i++)
	{
		InfoSetting one_info = _allTools.at(i);
		one_info.model_path = "../../Model/Tools/tool/" + one_info.model_name + ".STL";

		if (if_has(one_info.model_name))
		{
			//this->remove_component()
			PTR_repository_tool the_tool = get_tool(one_info.model_name);
			singleton<repository_tools>::get_instance()->remove_component(the_tool);
			this->delete_tool(QString::fromUtf8(one_info.model_name));
		} 
		else
		{
			PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();
			this->add_component(ptr_tool);                 // 增加刀具类，挂接树状结构
			ptr_tool->set_info(one_info);                  // 把刀具信息传递给刀具类
			ptr_tool->set_name(one_info.model_name);       // 设置名字
			ptr_tool->create_tool(one_info);               // 创建模型，插入数据库
			//insert_tool(one_info);                       // 插入数据库
		}



		////if (if_has(one_info.model_name))
		////{
		////	//this->remove_component()
		////	PTR_repository_tool the_tool = get_tool(one_info.model_name);
		////	singleton<repository_tools>::get_instance()->remove_component(the_tool);
		////	this->delete_tool(QString::fromUtf8(one_info.model_name));
		////} 
		////else
		////{
		//	PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();
		//	this->add_component(ptr_tool);                 // 增加刀具类，挂接树状结构
		//	ptr_tool->set_info(one_info);                  // 把刀具信息传递给刀具类
		//	ptr_tool->set_name(one_info.model_name);       // 设置名字
		//	ptr_tool->create_tool(one_info);               // 创建模型，插入数据库
		//	//insert_tool(one_info);                       // 插入数据库
		////}


	}
}

void repository_tools::unload_tools()
{
	int num = this->num_components();
	for (int i = 0; i < num; i++)
	{
		this->clear();
	}
}

void repository_tools::initial_tree()
{
	std::vector<InfoSetting> all_info = db_tool.query_all();

	int num = all_info.size();
	for (int i = 0; i < num; i++)
	{
		PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();
		this->add_component(ptr_tool);
		ptr_tool->set_info(all_info.at(i));
		ptr_tool->set_name(all_info.at(i).model_name);
	}
}

void repository_tools::insert_tool(InfoSetting _info)
{
	db_tool.insert_one(_info);
}

void repository_tools::delete_tool(QString _name)
{
	db_tool.delete_one(_name);
}

void repository_tools::delete_tools()
{
	db_tool.delete_all();
}

void repository_tools::update_tool(InfoSetting _info)
{
	if (db_tool.isDataExists(QString::fromUtf8(_info.model_name)))
	{
		db_tool.update_one(_info);
	}
}

////////////////////////////////////////////////////////////////////
bool repository_tools::if_has(std::string _toolName)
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

bool repository_tools::if_has(int _toolID)
{
	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	int num = all_components.size();
	for (int i = 0; i < num; i++)
	{
		if (std::static_pointer_cast<repository_tool>(all_components.at(i))->get_info().tool_id == _toolID)
		{
			return true;
		}
	}

	return false;
}

PTR_repository_tool repository_tools::get_tool(std::string _toolName)
{
	PTR_repository_tool res_tool = std::make_shared<repository_tool>();

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	int num = all_components.size();
	for (int i = 0; i < num; i++)
	{
		if (all_components.at(i)->get_name() == _toolName)
		{
			res_tool = std::static_pointer_cast<repository_tool>(all_components.at(i)->shared_from_this());
		}
	}

	return res_tool;
}

PTR_repository_tool repository_tools::get_tool(int _toolID)
{
	PTR_repository_tool res_tool = std::make_shared<repository_tool>();

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	int num = all_components.size();
	for (int i = 0; i < num; i++)
	{
		if (std::static_pointer_cast<repository_tool>(all_components.at(i))->get_info().tool_id == _toolID)
		{
			res_tool = std::static_pointer_cast<repository_tool>(all_components.at(i)->shared_from_this());

			return res_tool;
		}
	}

	return res_tool;
}

InfoSetting repository_tools::get_tool_info(std::string _toolName)
{
	PTR_repository_tool tool_ = get_tool(_toolName);

	InfoSetting res_info = tool_->get_info();

	return res_info;
}

InfoSetting repository_tools::get_tool_info(int _toolID)
{
	PTR_repository_tool tool_ = get_tool(_toolID);

	InfoSetting res_info = tool_->get_info();

	return res_info;
}