#include "stdafx.h"
#include "repository_storage_D.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_storage_D::repository_storage_D() 
{
	name_ = "D数据";
	type_name_ = "db";
	icon_string_ = ROBOT_WORK_BENCH_ICON;

	std::shared_ptr<command_memory_D> c = std::make_shared<command_memory_D>();
	set_command(c);
}

repository_storage_D::~repository_storage_D() 
{

}