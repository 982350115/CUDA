#include "stdafx.h"
#include "repository_storage_tool.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_storage_tool::repository_storage_tool()
{
	name_ = "刀具库";
	type_name_ = "tools";
	icon_string_ = TOOL_16_ICON;
}

repository_storage_tool::~repository_storage_tool(){}