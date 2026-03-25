#pragma once
#include "repository_machineNode.h"

class CAMTOOLSQILIB_EXPORT repository_machineNode_B : public repository_machineNode
{
public:
	repository_machineNode_B();
	virtual ~repository_machineNode_B();

	virtual void set_Move(InfoPosMachineTool _infos);

	virtual double        get_initial_postion() { return m_initial_pos; }
	virtual double        get_current_postion() { return m_current_pos; }
	virtual double        get_limit_pos() { return m_limit_pos; }
	virtual double        get_limit_neg() { return m_limit_neg; }

protected:
	virtual CRobotMatrix  getInitialOffset();
};
typedef std::shared_ptr<repository_machineNode_B> PTR_repository_machineNodeB;
