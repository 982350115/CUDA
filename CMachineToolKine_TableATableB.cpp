#include "stdafx.h"
#include "CMachineToolKine_TableATableB.h"

InfoPosMachineTool CMachineToolKine_TableATableB::normal_solution(InfoPosMachineTool _machineVal)
{
	InfoPosMachineTool res_workpieceVal;

	//res_workpieceVal.Gcode_id = _machineVal.Gcode_id;

	double x = _machineVal.info[0];
	double y = _machineVal.info[1];
	double z = _machineVal.info[2];
	double a = _machineVal.info[3] / 180 * PI;
	double b = _machineVal.info[4] / 180 * PI;
	double c = _machineVal.info[5] / 180 * PI;

	double Qx = (Dx - Mx - Vx + x) * cos(b) + (Vz - (Dz - Mz + z) * cos(a) + (Dy - My + y) * sin(a)) * sin(b) - Lx;
	double Qy = -1 * Vy + (Dy - My + y) * cos(a) + (Dz - Mz + z) * sin(a) - Ly;
	double Qz = -1 * cos(b) * (Vz - (Dz - Mz + z) * cos(a) + (Dy - My + y) * sin(a)) + (Dx - Mx - Vx + x) * sin(b) - Lz;
	double Qi = -1 * cos(a) * sin(b);
	double Qj = sin(a);
	double Qk = cos(a) * cos(b);

	res_workpieceVal.info[0] = Qx;
	res_workpieceVal.info[1] = Qy;
	res_workpieceVal.info[2] = Qz;
	res_workpieceVal.info[3] = Qi;
	res_workpieceVal.info[4] = Qj;
	res_workpieceVal.info[5] = Qk;

	return res_workpieceVal;
}

InfoPosMachineTool CMachineToolKine_TableATableB::inverse_solution(InfoPosMachineTool _workpieceVal, double HL_)
{
	InfoPosMachineTool res_machineVal;
	//res_machineVal.Gcode_id = _workpieceVal.Gcode_id;

	double Qx = _workpieceVal.info[0];
	double Qy = _workpieceVal.info[1];
	double Qz = _workpieceVal.info[2];
	double Qi = _workpieceVal.info[3];
	double Qj = _workpieceVal.info[4];
	double Qk = _workpieceVal.info[5];

	double a = asin(regularZeroAndOne(Qj));
	//double b = atan2(-1*Qi, Qk);
	double b = atan2(regularZeroAndOne(-1 * Qi), regularZeroAndOne(Qk));
	double c = 0;
	double x = Mx + Vx + (Lx + Qx) * cos(b) + (Lz + Qz) * sin(b) - Dx;
	double y = My + (Ly + Qy + Vy) * cos(a) - sin(a) * (Vz + (Lz + Qz) * cos(b) - (Lx + Qx) * sin(b)) - Dy;
	double z = Mz + (Ly + Qy + Vy) * sin(a) + cos(a) * (Vz + (Lz + Qz) * cos(b) - (Lx + Qx) * sin(b)) - (Dz - HL_);

	res_machineVal.info[0] = x;
	res_machineVal.info[1] = y;
	res_machineVal.info[2] = z;
	res_machineVal.info[6] = a * 180 / PI + _workpieceVal.info[6];
	res_machineVal.info[7] = b * 180 / PI + _workpieceVal.info[7];
	res_machineVal.info[8] = c * 180 / PI + _workpieceVal.info[8];

	return res_machineVal;
}