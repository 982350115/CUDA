#pragma once
#include "repository_machineNode.h"
#include "defines_typedef.h"
#include "InfoSetting.h"

class repository_handle_extension : public repository_machineNode
{
public:
	repository_handle_extension();
	virtual ~repository_handle_extension();

	virtual void set_Move(InfoPosMachineTool _infos);
	virtual void set_InitialState(InfoSetting _sets);

public:
	std::string get_path() { return _stl_path; }
	InfoSetting get_info() { return _sets_part; }
	void set_info(InfoSetting _info) { _sets_part = _info; }

public:
	// 序列化
	virtual QJsonObject         output_Json();
	virtual void                init_by_Json(QJsonObject& rootObject) {}

public:
	virtual void activate();

private:
	std::string _stl_path;
	InfoSetting _sets_part;
};

typedef std::shared_ptr<repository_handle_extension> PTR_repository_handle_e;

