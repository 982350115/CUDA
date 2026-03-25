#include "stdafx.h"
#include "InfoPosMachineTool.h"

void InfoPosMachineTool::transPos(CRobotMatrix _m)
{
	CGeoPoint3D p_(info[0], info[1], info[2]);
	CGeoPoint3D v_(info[3], info[4], info[5]);

	CGeoPoint3D p_t = _m * p_;

	_m.SetRobotMatrixPos(0, 0, 0);
	CGeoPoint3D v_t = _m * v_;

	info[0] = p_t.xCoord();
	info[1] = p_t.yCoord();
	info[2] = p_t.zCoord();
	info[3] = v_t.xCoord();
	info[4] = v_t.yCoord();
	info[5] = v_t.zCoord();

	for (int i = 0; i < 6; i++)
	{
		abs(info[i]) < 0.001? info[i] = 0 : info[i];
	}
}

double InfoPosMachineTool::length(InfoPosMachineTool _last_p)
{
	double x = abs(info[0] - _last_p.info[0]);
	double y = abs(info[1] - _last_p.info[1]);
	double z = abs(info[2] - _last_p.info[2]);

	double res = sqrt(x*x + y*y + z*z);

	return res;
}

void InfoPosMachineTool::setPos(CGPos6 _p)
{
	info[0] = _p.p[0];
	info[1] = _p.p[1];
	info[2] = _p.p[2];
	info[3] = _p.v[0];
	info[4] = _p.v[1];
	info[5] = _p.v[2];
	info[6] = _p.a;
	info[7] = _p.b;
	info[8] = _p.c;

	G_frame_id = _p.G_frame_id;
}

CGeoVector3D InfoPosMachineTool::getToolVector()
{
	CGeoVector3D resV(info[3], info[4], info[5]);
	resV.Normalize();

	return resV;
}

InfoPosMachineToolBlock InfoPosMachineToolBlock_Tool::get_block_by_id(int _id)
{
	InfoPosMachineToolBlock res_block;

	int num = one_tool_trace.size();
	for(int i = 0; i < num; i++)
	{
		if (one_tool_trace.at(i).Gcode_id == _id)
		{
			res_block = one_tool_trace.at(i);
			break;
		}
	}
		
	return res_block;
}

int InfoPosMachineToolBlock_Tool::get_start_lineID()
{
	int num = one_tool_trace.size();
	if (num > 0)
		return one_tool_trace.at(0).Gcode_id;
	else
		return 0;
}

int InfoPosMachineToolBlock_Tool::get_end_lineID()
{
	int num = one_tool_trace.size();
	if (num > 0)
		return one_tool_trace.at(num-1).Gcode_id;
	else
		return 0;
}

int InfoPosMachineToolBlock_Tool::number()
{
	return one_tool_trace.size();
}

InfoPosMachineTool InfoPosMachineToolBlock::get_point_by_id(int _id)
{
	return one_block.at(_id);
}

bool InfoPosMachineToolBlock::if_all_in_machineCoord()
{
	bool res = true;
	int num = one_block.size();
	for (int i = 0; i < num; i++)
	{
		if (one_block.at(i).G_frame_id == 0)
		{
			return false;
		}
	}

	return res;
}

void InfoPosMachineToolBlock::push_pos(InfoPosMachineToolBlock _newPos)
{
	int num = _newPos.number();
	for (int i = 1; i < num; i++)
	{
		one_block.push_back(_newPos.get_point_by_id(i));
	}
}