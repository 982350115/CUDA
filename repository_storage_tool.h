#pragma once

#include "repository.h"

class repository_storage_tool :  public repository
{
public:
	repository_storage_tool();
	virtual ~repository_storage_tool();
};

typedef std::shared_ptr<repository_storage_tool> PTR_repository_storage_tool;

