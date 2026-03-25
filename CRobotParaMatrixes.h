#pragma once
#include "camtoolsqilib_global.h"
#include "CRobotMatrix.h"

class CAMTOOLSQILIB_EXPORT CRobotParaMatrixes
{
public:
	CRobotMatrix m_base;
	CRobotMatrix mat[6];
	CRobotMatrix m_hand;
};

