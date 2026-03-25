#pragma once

class CRobotForce
{
public:
	CRobotForce();
	~CRobotForce();

public:
	void set_force(double rate_p, double rate_r, double _dx, double _dy, double _dz, double _drx, double _dry, double _drz);
	void interpolate_force(CRobotForce _aim);
	double fx() { return x_force;  }
	double fy() { return y_force;  }
	double fz() { return z_force;  }
	double tx() { return x_torque; }
	double ty() { return y_torque; }
	double tz() { return z_torque; }

private:
	double x_force  = 0;
	double y_force  = 0;
	double z_force  = 0;
	double x_torque = 0;
	double y_torque = 0;
	double z_torque = 0;
};

