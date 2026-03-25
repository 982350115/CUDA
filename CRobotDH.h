#pragma once
#include "camtoolsqilib_global.h"

#include <string>
#include <QString>

typedef struct DH_row
{
	double alf = 0;
	double a = 0;
	double d = 0;
	double theta = 0;
}DH_row;

class CAMTOOLSQILIB_EXPORT CRobotDH
{
public:
	CRobotDH();
	~CRobotDH();

	DH_row dhline[6];
	DH_row dhTool;

	double DH_Alf[6];
	double DH_A[6];
	double DH_D[6];
	double DH_Theta[6];

	double DH_limit_Max[6];
	double DH_limit_Min[6];
};

