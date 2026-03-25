#include "stdafx.h"
#include "CMachineToolKine_TableBTableC.h"

InfoPosMachineTool CMachineToolKine_TableBTableC::normal_solution(InfoPosMachineTool _machineVal)
{
	InfoPosMachineTool res_workpieceVal;

	//res_workpieceVal.Gcode_id = _machineVal.Gcode_id;

	double x = _machineVal.info[0];
	double y = _machineVal.info[1];
	double z = _machineVal.info[2];
	double a = _machineVal.info[3] / 180 * PI;
	double b = _machineVal.info[4] / 180 * PI;
	double c = _machineVal.info[5] / 180 * PI;

	double Qx = -1 * cos(c) * (Vx - (Dx - Mx + x) * cos(b) + (Dz - Mz + z) * sin(b)) + (Dy - My - Vy + y) * sin(c) - Lx;
	double Qy = (Dy - My - Vy + y) * cos(c) + (Vx - (Dx - Mx + x) * cos(b) + (Dz - Mz + z) * sin(b)) * sin(c) - Ly;
	double Qz = -1 * Vz + (Dz - Mz + z) * cos(b) + (Dx - Mx + x) * sin(b) - Lz;
	double Qi = -1 * sin(b) * cos(c);
	double Qj = sin(b) * sin(c);
	double Qk = cos(b);


	res_workpieceVal.info[0] = Qx;
	res_workpieceVal.info[1] = Qy;
	res_workpieceVal.info[2] = Qz;
	res_workpieceVal.info[3] = Qi;
	res_workpieceVal.info[4] = Qj;
	res_workpieceVal.info[5] = Qk;

	return res_workpieceVal;
}

InfoPosMachineTool CMachineToolKine_TableBTableC::inverse_solution(InfoPosMachineTool _workpieceVal, double HL_)
{
	InfoPosMachineTool res_machineVal;

	//res_machineVal.Gcode_id = _workpieceVal.Gcode_id;

	double Qx = _workpieceVal.info[0];
	double Qy = _workpieceVal.info[1];
	double Qz = _workpieceVal.info[2];
	double Qi = _workpieceVal.info[3];
	double Qj = _workpieceVal.info[4];
	double Qk = _workpieceVal.info[5];

	double a = 0;
	double b = acos(regularZeroAndOne(Qk));
	double c = atan2(regularZeroAndOne(Qj), regularZeroAndOne(-1 * Qi));
	//double c = std::atan2(Qj, -1 * Qi);
	double x = Mx + (Lz + Qz + Vz) * sin(b) + cos(b) * (Vx + (Lx + Qx) * cos(c) - (Ly + Qy) * sin(c)) - Dx;
	double y = My + Vy + (Ly + Qy) * cos(c) + (Lx + Qx) * sin(c) - Dy;
	double z = Mz + (Lz + Qz + Vz) * cos(b) - sin(b) * (Vx + (Lx + Qx) * cos(c) - (Ly + Qy) * sin(c)) - (Dz - HL_);


	res_machineVal.info[0] = x;
	res_machineVal.info[1] = y;
	res_machineVal.info[2] = z;
	//res_machineVal.info[6] = a * 180 / PI + _workpieceVal.info[6];
	//res_machineVal.info[7] = b * 180 / PI + _workpieceVal.info[7];
	//res_machineVal.info[8] = c * 180 / PI + _workpieceVal.info[8];
	res_machineVal.info[6] = a * 180 / PI;
	res_machineVal.info[7] = b * 180 / PI;
	res_machineVal.info[8] = c * 180 / PI;

	return res_machineVal;
}