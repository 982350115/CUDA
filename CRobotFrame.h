#pragma once
#include "CRobotMatrix.h"
#include "defines_qt.h"

class CRobotFrame
{
public:
	CRobotFrame();
	~CRobotFrame();

private:
	QString       frame_name;
	CRobotMatrix  frame_matrix;
};

