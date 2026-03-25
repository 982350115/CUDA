#pragma once
#include "repository_machineNode.h"

class repository_machineNode_Base : public repository_machineNode
{
public:
	repository_machineNode_Base();
	virtual ~repository_machineNode_Base();
};

typedef std::shared_ptr<repository_machineNode_Base> PTR_repository_machineNodeBase;

