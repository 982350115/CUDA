#pragma once
#include "camtoolsqilib_global.h"
#include "CRobotDH_Database.h"
#include "CRobotKinematics_Interface.h"

class CAMTOOLSQILIB_EXPORT CRobotKinematics_kdl : public CRobotKinematics_Interface
{
public:
	CRobotKinematics_kdl();
	~CRobotKinematics_kdl();

public:
	virtual CRobotParaJoints initialDH(CRobotDH _dh);

private:


};

