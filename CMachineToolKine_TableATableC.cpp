#include "stdafx.h"
#include "CMachineToolKine_TableATableC.h"

InfoPosMachineTool CMachineToolKine_TableATableC::normal_solution(InfoPosMachineTool _machineVal)
{
	InfoPosMachineTool res_workpieceVal;

	//res_workpieceVal.Gcode_id = _machineVal.Gcode_id;

	double x = _machineVal.info[0];
	double y = _machineVal.info[1];
	double z = _machineVal.info[2];
	double a = _machineVal.info[3] / 180 * PI;
	double b = _machineVal.info[4] / 180 * PI;
	double c = _machineVal.info[5] / 180 * PI;

	double Qx = (Dx - Mx - Vx + x) * cos(c) + (-1* Vy + (Dy - My + y) * cos(a) + (Dz - Mz + z) * sin(a)) * sin(c) - Lx;
	double Qy = cos(c) * (-1 * Vy + (Dy - My + y) * cos(a) + (Dz - Mz + z) * sin(a)) + (-1*Dx + Mx + Vx - x)*sin(c) - Ly;
	double Qz = -1 * Vz + (Dz - Mz + z) * cos(a) - (Dy - My + y) * sin(a) - Lz;
	double Qi = sin(a) * sin(c);
	double Qj = sin(a) * cos(c);
	double Qk = cos(a);

	res_workpieceVal.info[0] = Qx;
	res_workpieceVal.info[1] = Qy;
	res_workpieceVal.info[2] = Qz;
	res_workpieceVal.info[3] = Qi;
	res_workpieceVal.info[4] = Qj;
	res_workpieceVal.info[5] = Qk;

	return res_workpieceVal;
}

InfoPosMachineTool CMachineToolKine_TableATableC::inverse_solution(InfoPosMachineTool _workpieceVal, double HL_)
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
	//double c = atan2(Qi, Qj);
	double c = atan2(regularZeroAndOne(Qi), regularZeroAndOne(Qj));
	double b = 0;
	double x = Mx + Vx + (Lx + Qx) * cos(c) - (Lz + Qz) * sin(c) - Dx;
	double y = My - (Lz + Qz + Vz) * sin(a) + cos(a) * (Vy + (Ly + Qy) * cos(c) + (Lx + Qx) * sin(c)) - Dy;
	double z = Mz + (Lz + Qz + Vz) * cos(a) + sin(a) * (Vy + (Ly + Qy) * cos(c) + (Lx + Qx) * sin(c)) - (Dz - HL_);

	res_machineVal.info[0] = x;
	res_machineVal.info[1] = y;
	res_machineVal.info[2] = z;
	res_machineVal.info[6] = a * 180 / PI + _workpieceVal.info[6];
	res_machineVal.info[7] = b * 180 / PI + _workpieceVal.info[7];
	res_machineVal.info[8] = c * 180 / PI + _workpieceVal.info[8];

	return res_machineVal;
}