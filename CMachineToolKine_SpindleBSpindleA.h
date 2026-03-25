#pragma once
#include "CMachineToolKine_Interface.h"

class CMachineToolKine_SpindleBSpindleA : public CMachineToolKine_Interface
{
	virtual InfoPosMachineTool normal_solution(InfoPosMachineTool _machineVal);
	virtual InfoPosMachineTool inverse_solution(InfoPosMachineTool _workpieceVal, double HL_ = 0);
};

