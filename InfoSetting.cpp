#include "stdafx.h"
#include "InfoSetting.h"

void InfoSetting::getInfo(std::vector<std::string> _info)
{
	// 根据道具表格进行编写和调整
	model_name				  = _info.at(1);							// 第2列:刀具名
	tool_type				  = getShape(_info.at(2));					// 第3列:刀具类型
	tool_id					  = std::stoi(_info.at(3).c_str());			// 第4列:刀号
	tool_radius				  = std::stod(_info.at(4).c_str()) * 0.5;	// 第5列:刀刃半径
	tool_radius_nose		  = std::stod(_info.at(5).c_str());         // 第6列:刀尖半径
	tool_angle				  = std::stod(_info.at(6).c_str());         // 第7列:刀尖角度
	tool_blade_length		  = std::stod(_info.at(7).c_str());         // 第8列:刀刃长度
	tool_radius_neck		  = std::stod(_info.at(8).c_str()) * 0.5;   // 第9列:刀颈半径
	tool_length_neck		  = std::stod(_info.at(9).c_str());         // 第10列:刀颈长度
	tool_radius_handle		  = std::stod(_info.at(10).c_str()) * 0.5;  // 第11列:刀柄半径
	tool_length				  = std::stod(_info.at(11).c_str());		// 第12列:刀总长度
	tool_stretch_length		  = std::stod(_info.at(12).c_str());	    // 第13列:装夹露出长度

	handle_stretch_radius	  = std::stod(_info.at(13).c_str()) * 0.5;	// 第14列:加长杆半径
	handle_stretch_length	  = std::stod(_info.at(14).c_str());		// 第15列:加长杆长度

	handle_name				  = _info.at(15);                           // 第16列:夹持器名称

}

InfoTool InfoSetting::getToolInfo()
{
	InfoTool res_info;

	res_info.tool_type          = tool_type;
	res_info.tool_radius        = tool_radius;
	res_info.tool_nose_radius   = tool_radius_nose;
	res_info.tool_length	    = tool_length;
	res_info.tool_angle		    = tool_angle;
	res_info.tool_length_blade  = tool_blade_length;

	res_info.tool_radius_neck   = tool_radius_neck;   //刀颈的半径
	res_info.tool_length_neck   = tool_length_neck;   //刀颈的长度
	res_info.tool_radius_handle = tool_radius_handle; //刀具把的半径
	res_info.tool_length_handle = tool_length - tool_blade_length - tool_length_neck;					 

	return res_info;
}

int InfoSetting::getShape(std::string _tool_name)
{
	int res_shape;

	QString str = "端刀";
	std::string DUANDAO = std::string(str.toLocal8Bit());

	str = "球刀";
	std::string QIUTOUDAO = std::string(str.toLocal8Bit());

	str = "钻头";
	std::string ZUANTOU = std::string(str.toLocal8Bit());

	str = "倒角刀";
	std::string DAOJIAODAO = std::string(str.toLocal8Bit());

	str = "圆鼻刀";
	std::string YUANBIDAO = std::string(str.toLocal8Bit());

	str = "T";
	std::string T_shapeDao = std::string(str.toLocal8Bit());

	if (_tool_name == DUANDAO)
	{
		res_shape = cutter_end_milling_flat;
	}
	else if (_tool_name == QIUTOUDAO)
	{
		res_shape = cutter_end_milling_ball;
	}
	else if (_tool_name == ZUANTOU)
	{
		res_shape = cutter_drill;
	}
	else if (_tool_name == DAOJIAODAO)
	{
		res_shape = cutter_chamfer;
	}
	else if (_tool_name == YUANBIDAO)
	{
		res_shape = cutter_round_nose;
	}
	else if (_tool_name == T_shapeDao)
	{
		res_shape = cutter_T_shape;
	}
	else
	{
		res_shape = cutter_end_milling_flat;
	}

	return res_shape;
}

