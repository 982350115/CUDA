#pragma once
#include "repository_machineNode.h"
#include "InfoSetting.h"

class repository_fixture : public repository_machineNode
{
public:
	repository_fixture();
	virtual ~repository_fixture();

	virtual void set_Move(InfoPosMachineTool _infos);
	virtual void set_InitialState(InfoSetting _sets);
	virtual void activate();

public:
	std::string get_path() { return _stl_path; }
	InfoSetting get_info() { return _sets_part; }
	void set_info(InfoSetting _info) { _sets_part = _info; }

private:
	std::string _stl_path;
	InfoSetting _sets_part;
};

typedef std::shared_ptr<repository_fixture> PTR_repository_fixture;

