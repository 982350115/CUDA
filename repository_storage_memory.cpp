#include "stdafx.h"
#include "repository_storage_memory.h"
#include "defines_icon.h"
#include "command_concrete.h"


repository_storage_memory::repository_storage_memory()
{
	name_ = "数据";
	type_name_ = "db";
	icon_string_ = ROBOT_WORK_BENCH_ICON;

	//std::shared_ptr<command_tools> c = std::make_shared<command_tools>();
	//set_command(c);

	// 添加
	handle_d_ = std::make_shared<repository_storage_D>();
	handle_h_ = std::make_shared<repository_storage_H>();
	handle_g_ = std::make_shared<repository_storage_G>();

	this->add_component(handle_d_);
	this->add_component(handle_h_);
	this->add_component(handle_g_);
}

repository_storage_memory::~repository_storage_memory()
{

}
