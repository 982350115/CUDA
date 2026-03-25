#pragma once
#include "defines_enum.h"

class InfoTool
{
public:
	InfoTool();
	~InfoTool();

public:
	int           tool_type = cutter_end_milling_flat;		// 0：平底刀；1：球头刀；2：圆鼻刀
	double		  tool_length;								// 刀具总长度

	double		  tool_radius;								// 刀具刀刃半径
	double		  tool_length_blade;                        // 刀具刀刃长度
	double		  tool_angle;								// 刀具尖角
	double		  tool_nose_radius;							// 环形刀鼻子半径

	double		  tool_length_neck;							// 刀具颈部长度
	double		  tool_radius_neck;							// 刀具颈部半径

	double		  tool_length_handle;						// 刀具颈部长度
	double		  tool_radius_handle;						// 刀具颈部半径
};

