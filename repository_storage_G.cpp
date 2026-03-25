#include "stdafx.h"
#include "repository_storage_G.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_storage_G::repository_storage_G()
{
	name_ = "G数据";
	type_name_ = "db";
	icon_string_ = ROBOT_WORK_BENCH_ICON;

	std::shared_ptr<command_memory_G> c = std::make_shared<command_memory_G>();
	set_command(c);
}

repository_storage_G::~repository_storage_G()
{

}