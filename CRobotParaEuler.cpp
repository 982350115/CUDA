#include "stdafx.h"
#include "CRobotParaEuler.h"
#include "CRobotMatrix.h"

CRobotParaEuler::CRobotParaEuler()
{

}

CRobotParaEuler::~CRobotParaEuler()
{

}

void CRobotParaEuler::setValue(double _x, double _y, double _z, double _rx, double _ry, double _rz)
{
	x_ = _x;
	y_ = _y;
	z_ = _z;
	rx_ = _rx;
	ry_ = _ry;
	rz_ = _rz;
}

CRobotMatrix CRobotParaEuler::getMatrix()
{
	CRobotMatrix res;

	res.SetRobotMatrix(x_, y_, z_, rz_, ry_, rx_);

	return res;
}