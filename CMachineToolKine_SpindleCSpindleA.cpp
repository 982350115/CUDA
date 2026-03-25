#include "stdafx.h"
#include "CMachineToolKine_SpindleCSpindleA.h"

InfoPosMachineTool CMachineToolKine_SpindleCSpindleA::normal_solution(InfoPosMachineTool _machineVal)
{
	InfoPosMachineTool res_workpieceVal;

	//res_workpieceVal.Gcode_id = _machineVal.Gcode_id;

	double x = _machineVal.info[0];
	double y = _machineVal.info[1];
	double z = _machineVal.info[2];
	double a = _machineVal.info[3] / 180 * PI;
	double b = _machineVal.info[4] / 180 * PI;
	double c = _machineVal.info[5] / 180 * PI;

	double Qx = Mx + x + Vx * cos(c) - (Vy + TL_ * sin(a)) * sin(c) - Lx;
	double Qy = My + y + Vx * sin(c) + (Vy + TL_ * sin(a)) * cos(c) - Ly;
	double Qz = Mz + Vz + z - TL_ * cos(a) - Lz;
	double Qi = sin(a) * sin(c);
	double Qj = -1 * cos(c) * sin(a);
	double Qk = cos(a);

	res_workpieceVal.info[0] = Qx;
	res_workpieceVal.info[1] = Qy;
	res_workpieceVal.info[2] = Qz;
	res_workpieceVal.info[3] = Qi;
	res_workpieceVal.info[4] = Qj;
	res_workpieceVal.info[5] = Qk;

	return res_workpieceVal;
}

InfoPosMachineTool CMachineToolKine_SpindleCSpindleA::inverse_solution(InfoPosMachineTool _workpieceVal, double HL_)
{
	InfoPosMachineTool res_machineVal;

	//res_machineVal.Gcode_id = _workpieceVal.Gcode_id;

	double Qx = _workpieceVal.info[0];
	double Qy = _workpieceVal.info[1];
	double Qz = _workpieceVal.info[2];
	double Qi = _workpieceVal.info[3];
	double Qj = _workpieceVal.info[4];
	double Qk = _workpieceVal.info[5];

	double a = acos(regularZeroAndOne(Qk));
	//double c = atan2(Qi, -1*Qj);
	double c = atan2(regularZeroAndOne(Qi), regularZeroAndOne(-1*Qj));
	double b = 0;
	double x = Lx + Qx - (Mx + Vx * cos(c) - (Vy + (TL_ + HL_) * sin(a)) * sin(c));
	double y = Ly + Qy - (My + Vx * sin(c) + (Vy + (TL_ + HL_) * sin(a)) * cos(c));
	double z = Lz + Qz - (Mz + Vz - (TL_ + HL_) * cos(a));

	res_machineVal.info[0] = x;
	res_machineVal.info[1] = y;
	res_machineVal.info[2] = z;
	res_machineVal.info[6] = a * 180 / PI + _workpieceVal.info[6];
	res_machineVal.info[7] = b * 180 / PI + _workpieceVal.info[7];
	res_machineVal.info[8] = c * 180 / PI + _workpieceVal.info[8];

	return res_machineVal;
}