#include "stdafx.h"
#include "defines_icon.h"
#include "repository_station.h"
#include "command_concrete.h"
#include "repository_frame.h"

repository_station::repository_station()
{
	name_ = "新工作站";
	type_name_ = "station";
	icon_string_ = STATION_16_ICON;

	std::shared_ptr<command_station> c = std::make_shared<command_station>();
	set_command(c);
}

repository_station::~repository_station()
{

}

std::vector<PTR_robot_component> repository_station::collectAllFrames()
{
	std::vector<PTR_robot_component> res;

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	for (int i = 0; i < all_components.size(); i++)
	{
		if (all_components.at(i)->type_name() == "frame")
		{
			res.push_back(all_components.at(i));
		}
	}

	return res;
}

std::vector<PTR_robot_component> repository_station::collectAllEntities()
{
	std::vector<PTR_robot_component> res;

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	for (int i = 0; i < all_components.size(); i++)
	{
		if (all_components.at(i)->type_name() != "frame")
		{
			res.push_back(all_components.at(i));
		}
	}

	return res;
}

bool repository_station::hasEntity(std::string _name)
{
	bool res = false;

	std::vector<PTR_robot_component> all_entities = collectAllEntities();

	int num = all_entities.size();
	for (int i = 0; i < num; i++)
	{
		if (all_entities[i]->get_name() == _name)
		{
			res = true;
			break;
		}
	}

	return res;
}

//std::vector<PTR_robot_component> repository_station::get_all_sub_components()
//{
//	std::vector<PTR_robot_component> res;
//	return res;
//}


