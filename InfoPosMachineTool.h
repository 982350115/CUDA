#pragma once
#include "defines_typedef.h"
#include "CRobotMatrix.h"
#include "CGCommonFunc.h"

struct InfoGArc
{
	int    planeID = 2;
	double radius = 0.0;
	bool   ifAcw = false;
	double ang_start = 0.0;
	double ang_move = 0.0;
	CGPos6 p_start;
	CGPos6 p_end;
	CGPos3 p_center;
};

class InfoPosMachineTool
{
	public:
	InfoPosMachineTool() {}
	~InfoPosMachineTool() {}

	void transPos(CRobotMatrix _m);

	double length(InfoPosMachineTool _last_p);

	void setPos(CGPos6 _p);

	CGeoVector3D getToolVector();

	double info[9] = { 0, 0, 0, 0, 0, 1, 0, 0, 0 }; // 按照x、y、z、i、j、k、a、b、c顺序

	int  G_frame_id = 0;
};

class InfoPosMachineToolBlock
{
public:
	InfoPosMachineToolBlock() {}
	~InfoPosMachineToolBlock() {}

	int					number() { return one_block.size(); }
	InfoPosMachineTool  get_point_by_id(int _id);
	bool                if_all_in_machineCoord();
	void                push_pos(InfoPosMachineToolBlock _newPos);

	int					Gcode_type = 0;        // 0：快速进给，1：直线加工，2：圆弧加工，3：非运动指令
	InfoGArc			GCode_info;

	int					Gcode_id = 0;
	std::string			Gcode_line = "";
	double				LenComp_val = 0;
	std::vector<InfoPosMachineTool> one_block; // 实际变换后加工工件坐标系下的点
};

class InfoPosMachineToolBlock_Tool
{
public:
	InfoPosMachineToolBlock_Tool() {}
	~InfoPosMachineToolBlock_Tool() {}

	int 		tool_id = -1;
	std::vector<InfoPosMachineToolBlock> one_tool_trace;

	InfoPosMachineToolBlock get_block_by_id(int _id);
	int						get_start_lineID();
	int						get_end_lineID();
	int                     number();
};



