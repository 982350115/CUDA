#pragma once
#include "repository.h"
#include "repository_machineNode.h"
#include "defines_typedef.h"
#include "InfoSetting.h"

class CAMTOOLSQILIB_EXPORT repository_handle :  public repository_machineNode
{
public:
	repository_handle();
	virtual ~repository_handle();

	virtual void set_Move(InfoPosMachineTool _infos);
	virtual void set_InitialState(InfoSetting _sets);
	virtual void activate();

public:
	std::string get_path() { return _stl_path; }
	InfoSetting get_info() { return _sets_part; }
	void set_info(InfoSetting _info) { _sets_part = _info; }

public:
	// 序列化
	virtual QJsonObject         output_Json();
	virtual void                init_by_Json(QJsonObject& rootObject){}

private:
	std::string _stl_path;
	InfoSetting _sets_part;
};

typedef std::shared_ptr<repository_handle> PTR_repository_handle;

