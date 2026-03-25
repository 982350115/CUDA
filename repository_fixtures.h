#pragma once
#include "repository.h"
#include "CDatabase_fixture.h"

class repository_fixtures : public repository
{
public:
	repository_fixtures();
	virtual ~repository_fixtures();

	void initial_tree();
	void insert_fixture(InfoSetting _info);
	void delete_fixture(QString _name);
	void update_fixture(InfoSetting _info);

	CDatabase_fixture db_tool;
};

