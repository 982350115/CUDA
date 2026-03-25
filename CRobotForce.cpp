#include "stdafx.h"
#include "CRobotForce.h"

CRobotForce::CRobotForce()
{
}

CRobotForce::~CRobotForce()
{
}

void CRobotForce::set_force(double rate_p, double rate_r, double _dx, double _dy, double _dz, double _drx, double _dry, double _drz)
{
	x_force  = (-1) * rate_p * _dx;
	y_force  = (-1) * rate_p * _dy;
	z_force  = (-1) * rate_p * _dz;

	x_torque = (-1) * rate_r * _drx;
	y_torque = (-1) * rate_r * _dry;
	z_torque = (-1) * rate_r * _drz;
}

void CRobotForce::interpolate_force(CRobotForce _aim)
{
	x_force  = x_force  + 0.3 * (_aim.x_force  - x_force);
	y_force  = y_force  + 0.3 * (_aim.y_force  - y_force);
	z_force  = z_force  + 0.3 * (_aim.z_force  - z_force);
	x_torque = x_torque + 0.3 * (_aim.x_torque - x_torque);
	y_torque = y_torque + 0.3 * (_aim.y_torque - y_torque);
	z_torque = z_torque + 0.3 * (_aim.z_torque - z_torque);
}