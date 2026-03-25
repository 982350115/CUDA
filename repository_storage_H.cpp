#include "stdafx.h"
#include "repository_storage_H.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_storage_H::repository_storage_H() 
{
	name_ = "H数据";
	type_name_ = "db";
	icon_string_ = ROBOT_WORK_BENCH_ICON;

	std::shared_ptr<command_memory_H> c = std::make_shared<command_memory_H>();
	set_command(c);
}

repository_storage_H::~repository_storage_H() 
{

}