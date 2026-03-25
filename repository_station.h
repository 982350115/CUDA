#pragma once
#include "repository.h"

class CAMTOOLSQILIB_EXPORT repository_station : public repository
{
public:
	repository_station();
	virtual ~repository_station();

	//std::vector<PTR_robot_component> get_all_sub_components();

	std::vector<PTR_robot_component> collectAllFrames();
	std::vector<PTR_robot_component> collectAllEntities();

	bool hasEntity(std::string _name);
};

