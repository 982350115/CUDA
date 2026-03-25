#include "stdafx.h"
#include "CMachineToolKine_TableBTableA.h"

InfoPosMachineTool CMachineToolKine_TableBTableA::normal_solution(InfoPosMachineTool _machineVal)
{
	InfoPosMachineTool res_workpieceVal;

	//res_workpieceVal.Gcode_id = _machineVal.Gcode_id;

	double x = _machineVal.info[0];
	double y = _machineVal.info[1];
	double z = _machineVal.info[2];
	double a = _machineVal.info[3] / 180 * PI;
	double b = _machineVal.info[4] / 180 * PI;
	double c = _machineVal.info[5] / 180 * PI;

	double Qx = -1 * Vx + (Dx - Mx + x) * cos(b) - (Dz - Mz + z) * sin(b) - Lx;
	double Qy = (Dy - My - Vy + y) * cos(a) + (-1 * Vz + (Dz - Mz + z) * cos(b) + (Dx - Mx + x) * sin(b)) * sin(a) - Ly;
	double Qz = (-1 * Dy + My + Vy - y) * sin(a) + cos(a) * (-1* Vz + (Dz - Mz + z) * cos(b) + (Dx - Mx + x) * sin(b)) - Lz;
	double Qi = -1 * sin(b);
	double Qj = cos(b) * sin(a);
	double Qk = cos(a) * cos(b);

	res_workpieceVal.info[0] = Qx;
	res_workpieceVal.info[1] = Qy;
	res_workpieceVal.info[2] = Qz;
	res_workpieceVal.info[3] = Qi;
	res_workpieceVal.info[4] = Qj;
	res_workpieceVal.info[5] = Qk;

	return res_workpieceVal;
}

InfoPosMachineTool CMachineToolKine_TableBTableA::inverse_solution(InfoPosMachineTool _workpieceVal, double HL_)
{
	InfoPosMachineTool res_machineVal;

	//res_machineVal.Gcode_id = _workpieceVal.Gcode_id;

	double Qx = _workpieceVal.info[0];
	double Qy = _workpieceVal.info[1];
	double Qz = _workpieceVal.info[2];
	double Qi = _workpieceVal.info[3];
	double Qj = _workpieceVal.info[4];
	double Qk = _workpieceVal.info[5];

	//double a = atan2(Qj, Qk);
	double a = atan2(regularZeroAndOne(Qj), regularZeroAndOne(Qk));
	double b = -1 * asin(regularZeroAndOne(Qi));
	double c = 0;
	double x = Mx + (Lx + Qx + Vx) * cos(b) - sin(b) * (Vz + (Lz + Qz) * cos(a) + (Ly + Qy) * sin(a)) - Dx;
	double y = My + Vy + (Ly + Qy) * cos(a) - (Lz + Qz) * sin(a) - Dy;
	double z = Mz - (Lx + Qx + Vx) * sin(b) + cos(b) * (Vz + (Lz + Qz) * cos(a) + (Ly + Qy) * sin(a)) - (Dz - HL_);

	res_machineVal.info[0] = x;
	res_machineVal.info[1] = y;
	res_machineVal.info[2] = z;
	res_machineVal.info[6] = a * 180 / PI + _workpieceVal.info[6];
	res_machineVal.info[7] = b * 180 / PI + _workpieceVal.info[7];
	res_machineVal.info[8] = c * 180 / PI + _workpieceVal.info[8];

	return res_machineVal;
}