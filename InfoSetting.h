#pragma once
#include "CRobotParaEuler.h"
#include "defines_vtk.h"
#include "InfoTool.h"
#include "defines_enum.h"
#include "CStringTranslator.h"

class InfoSetting
{
public:
	InfoSetting() {}
	~InfoSetting() {}

	void				getInfo(std::vector<std::string> _info);
	InfoTool			getToolInfo();
	int					getShape(std::string _tool_name);

	CRobotParaEuler		trans_from_last;
	CRobotParaEuler		trans_from_inner;
	//CStringTranslator   trans_tool;

	double				current_pos = 0;
	double				limit_pos = DBL_MAX;
	double				limit_neg = DBL_MIN;


	////刀具信息
	std::string			model_name = "";
	std::string			model_path = "";
	int					tool_id = -1;
	int 				tool_type = cutter_end_milling_flat;				 //0:端刀; 1：球头刀; 2:钻头; 3:倒角刀
	double				tool_radius = 0;
	double				tool_angle = 0;										 //刀尖的角度
	double				tool_radius_nose = 0;								 //刀尖的半径
	double				tool_blade_length = 0;
	double				tool_radius_neck = 0;								 //刀颈的半径
	double				tool_length_neck = 0;								 //刀颈的长度
	double				tool_radius_handle = 0;								 //刀具把的半径
	double				tool_length = 0;
	double				tool_stretch_length = 0;

	////加长杆信息
	std::string			handle_stretch_name = "";
	double				handle_stretch_length = 0;
	double				handle_stretch_radius = 0;
	
	////夹持器信息
	std::string			handle_name = "";
	double				handle_length = 0;

	double				tool_length_compensation = 0; //刀具长度补偿值

	vtkRBG				color;
};

