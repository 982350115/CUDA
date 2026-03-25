#include "stdafx.h"
#include "CMachineToolKine_Interface.h"
#include "CGeoPoint3D.h"

CMachineToolKine_Interface::CMachineToolKine_Interface()
{

}

CMachineToolKine_Interface::~CMachineToolKine_Interface()
{

}

void CMachineToolKine_Interface::initialParas(machineStructParas& _para)
{
	TL_  = _para._TL;
	CGeoPoint3D _M = _para._M;
	CGeoPoint3D _V = _para._V;
	CGeoPoint3D _L = _para._L;
	CGeoPoint3D _D = _para._D;

	Mx = _M.xCoord();
	My = _M.yCoord();
	Mz = _M.zCoord();

	Vx = _V.xCoord();
	Vy = _V.yCoord();
	Vz = _V.zCoord();

	Lx = _L.xCoord();
	Ly = _L.yCoord();
	Lz = _L.zCoord();

	Dx = _D.xCoord();
	Dy = _D.yCoord();
	Dz = _D.zCoord();
}

void CMachineToolKine_Interface::initialParas(CGeoPoint3D& _M, CGeoPoint3D& _V, CGeoPoint3D& _L, CGeoPoint3D& _D, double& _TL)
{
	TL_ = _TL;

	Mx = _M.xCoord();
	My = _M.yCoord();
	Mz = _M.zCoord();

	Vx = _V.xCoord();
	Vy = _V.yCoord();
	Vz = _V.zCoord();

	Lx = _L.xCoord();
	Ly = _L.yCoord();
	Lz = _L.zCoord();

	Dx = _D.xCoord();
	Dy = _D.yCoord();
	Dz = _D.zCoord();
}

std::vector<InfoPosMachineTool> CMachineToolKine_Interface::normal_solution(std::vector<InfoPosMachineTool> _machineVals)
{
	std::vector<InfoPosMachineTool> res_workpiece_path;

	int num_machine_vals = _machineVals.size();
	for (int i = 0; i < num_machine_vals; i++)
	{
		InfoPosMachineTool one_pt= normal_solution(_machineVals.at(i));
		res_workpiece_path.push_back(one_pt);
	}
	
	return res_workpiece_path;
}

std::vector<InfoPosMachineTool> CMachineToolKine_Interface::inverse_solution(std::vector<InfoPosMachineTool> _workpieceVals, double HL_)
{
	std::vector<InfoPosMachineTool> res_machine_path;

	int num_workpiece_vals = _workpieceVals.size();
	for (int i = 0; i < num_workpiece_vals; i++)
	{
		InfoPosMachineTool one_pt = inverse_solution(_workpieceVals.at(i), HL_);
		res_machine_path.push_back(one_pt);
	}

	return res_machine_path;
}

std::vector<InfoPosMachineToolBlock> CMachineToolKine_Interface::normal_solution(std::vector<InfoPosMachineToolBlock> _machineVals)
{
	std::vector<InfoPosMachineToolBlock> res_blocks;

	for (int i = 0; i < _machineVals.size(); i++)
	{
		InfoPosMachineToolBlock block_;
		block_.one_block = normal_solution(_machineVals.at(i).one_block);
		res_blocks.push_back(block_);
	}

	return res_blocks;
}
std::vector<InfoPosMachineToolBlock> CMachineToolKine_Interface::inverse_solution(std::vector<InfoPosMachineToolBlock> _workpieceVals)
{
	std::vector<InfoPosMachineToolBlock> res_blocks;

	for (int i = 0; i < _workpieceVals.size(); i++)
	{
		InfoPosMachineToolBlock block_;
		block_.one_block  = inverse_solution(_workpieceVals.at(i).one_block, _workpieceVals.at(i).LenComp_val);
		block_.Gcode_id	  = _workpieceVals.at(i).Gcode_id;
		block_.Gcode_line = _workpieceVals.at(i).Gcode_line;
		res_blocks.push_back(block_);
	}

	return res_blocks;
}

double CMachineToolKine_Interface::regularZeroAndOne(double _val)
{
	double res_val = _val;

	abs(_val) < 0.001 ? res_val = 0 : _val;

	if (_val > 1)
		res_val = 1;
	else if (_val < -1)
		res_val = -1;

	return res_val;
}
