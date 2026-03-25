#include "stdafx.h"
#include "repository_pointclouds.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "CStringTranslator.h"

repository_pointclouds::repository_pointclouds()
{
	name_ = "点云库";
	type_name_ = "clouds";
	icon_string_ = PATH_POINT_CLOUD_ICON;

	std::shared_ptr<command_point_cloud_repository> c = std::make_shared<command_point_cloud_repository>();
	set_command(c);
}

void repository_pointclouds::import_PointCloud()
{

}