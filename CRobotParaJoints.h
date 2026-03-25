#pragma once
#include "camtoolsqilib_global.h"

class CAMTOOLSQILIB_EXPORT CRobotParaJoints
{
public:
	CRobotParaJoints();
	CRobotParaJoints(double* _joint);
	~CRobotParaJoints();

	double joint[6];

	void set_joint1(double _j) { joint[0] = _j; }
	void set_joint2(double _j) { joint[1] = _j; }
	void set_joint3(double _j) { joint[2] = _j; }
	void set_joint4(double _j) { joint[3] = _j; }
	void set_joint5(double _j) { joint[4] = _j; }
	void set_joint6(double _j) { joint[5] = _j; }

	void set_initial_joint(double _j[6]);
	void set_initial_joint(double _j1, double _j2, double _j3, double _j4, double _j5, double _j6);
	double distance_from_another_joints(CRobotParaJoints _Js);

	friend CRobotParaJoints  operator+(CRobotParaJoints&, CRobotParaJoints&);
};

