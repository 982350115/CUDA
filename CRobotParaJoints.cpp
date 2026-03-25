#include "stdafx.h"
#include "CRobotParaJoints.h"
#include <math.h>

CRobotParaJoints::CRobotParaJoints()
{
	for (int i = 0; i < 6; i++)
	{
		joint[i] = 0;
	}
}

CRobotParaJoints::CRobotParaJoints(double* _joint)
{
	for (int i = 0; i < 6; i++)
	{
		joint[i] = _joint[i];
	}
}

CRobotParaJoints::~CRobotParaJoints()
{

}

void CRobotParaJoints::set_initial_joint(double _j[6])
{
	joint[0] = _j[0];
	joint[1] = _j[1];
	joint[2] = _j[2];
	joint[3] = _j[3];
	joint[4] = _j[4];
	joint[5] = _j[5];
}

void CRobotParaJoints::set_initial_joint(double _j1, double _j2, double _j3, double _j4, double _j5, double _j6)
{
	joint[0] = _j1;
	joint[1] = _j2;
	joint[2] = _j3;
	joint[3] = _j4;
	joint[4] = _j5;
	joint[5] = _j6;
}

double CRobotParaJoints::distance_from_another_joints(CRobotParaJoints _Js)
{
	double j1 = fabs(joint[0] - _Js.joint[0]);
	double j2 = fabs(joint[1] - _Js.joint[1]);
	double j3 = fabs(joint[2] - _Js.joint[2]);
	double j4 = fabs(joint[3] - _Js.joint[3]);
	double j5 = fabs(joint[4] - _Js.joint[4]);
	double j6 = fabs(joint[5] - _Js.joint[5]);

	double res = sqrt(j1 * j1 + j2 * j2 + j3 * j3 + j4 * j4 + j5 * j5 + j6 * j6);

	return res;
}

CRobotParaJoints operator+(CRobotParaJoints& _A, CRobotParaJoints& _B)
{
	CRobotParaJoints res;

	for (int i = 0; i < 6; i++) {
		res.joint[i] = _A.joint[i] + _B.joint[i];
	}

	return res;
}