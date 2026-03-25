#include "stdafx.h"
#include "repository_fixtures.h"
#include "repository_fixture.h"
#include "defines_icon.h"
#include "command_concrete.h"

repository_fixtures::repository_fixtures()
{
	name_ = "夹具";
	type_name_ = "fixtures";
	icon_string_ = BASE_ICON;

	std::shared_ptr<command_fixtures> c = std::make_shared<command_fixtures>();
	set_command(c);

	initial_tree();
}

repository_fixtures::~repository_fixtures()
{

}

void repository_fixtures::initial_tree()
{
	std::vector<InfoSetting> all_info = db_tool.query_all();

	int num = all_info.size();
	for (int i = 0; i < num; i++)
	{
		PTR_repository_fixture ptr_fixture = std::make_shared<repository_fixture>();
		this->add_component(ptr_fixture);
		ptr_fixture->set_info(all_info.at(i));
		ptr_fixture->set_name(all_info.at(i).model_name);
	}
}

void repository_fixtures::insert_fixture(InfoSetting _info)
{
	db_tool.insert_one(_info);
}

void repository_fixtures::delete_fixture(QString _name)
{
	db_tool.delete_one(_name);
}

void repository_fixtures::update_fixture(InfoSetting _info)
{
	if (db_tool.isDataExists(QString::fromUtf8(_info.model_name)))
	{
		db_tool.update_one(_info);
	}
}
