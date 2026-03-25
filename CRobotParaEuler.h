#pragma once
#include "camtoolsqilib_global.h"

class CRobotMatrix;

class CAMTOOLSQILIB_EXPORT CRobotParaEuler
{
public:
	CRobotParaEuler();
	~CRobotParaEuler();

	void setValue(double _x, double _y, double _z, double _rx, double _ry, double _rz);
	CRobotMatrix getMatrix();

	double x_ = 0.0;
	double y_ = 0.0;
	double z_ = 0.0;
	double rx_ = 0.0;
	double ry_ = 0.0;
	double rz_ = 0.0;
};

