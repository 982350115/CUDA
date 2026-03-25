#pragma once

//const QPoint widget_pos = QPoint(100, 150);
//#include "visitor.h"
class visitor;
typedef std::shared_ptr<visitor> visitor_ptr;

#pragma region 设计模式：组合模式

class robot_component;
typedef std::shared_ptr<robot_component> robot_component_ptr;

class robot_component_composite;
typedef std::shared_ptr<robot_component_composite> robot_component_composite_ptr;

class lcg_face_composite;
typedef std::shared_ptr<lcg_face_composite> lcg_face_composite_ptr;

class lcg_edge_composite;
typedef std::shared_ptr<lcg_edge_composite> lcg_edge_composite_ptr;

class robot_target_joint_composite;
typedef std::shared_ptr<robot_target_joint_composite> robot_target_joint_composite_ptr;

class robot_composite_observer;
typedef std::shared_ptr<robot_composite_observer> tool_path_generator_observer_ptr;

#pragma endregion


#pragma region 设计模式：迭代器模式

class rc_iterator;
typedef std::shared_ptr<rc_iterator> rc_iterator_ptr;

#pragma endregion


#pragma region 设计模式：命令模式

class command;
typedef std::shared_ptr<command> command_ptr;

class command_model_repository_workpiece;
typedef std::shared_ptr<command_model_repository_workpiece> command_model_repository_workpiece_ptr;

#pragma endregion


struct Vertex3d {
	float x, y, z;
};

// 三角形数据结构
struct Triangle {
	unsigned int v0, v1, v2;
};

//struct InfoPosMachineTool
//{
//	//int    Gcode_id = 0;
//	double info[9] = {0, 0, 0, 0, 0, 1, 0, 0, 0}; // 按照x、y、z、i、j、k、a、b、c顺序
//};

//class CRobotMatrix;
//class InfoPosMachineTool
//{
//public:
//	InfoPosMachineTool() {}
//	~InfoPosMachineTool() {}
//
//	void transPos(CRobotMatrix _m);
//
//	double info[9] = { 0, 0, 0, 0, 0, 1, 0, 0, 0 }; // 按照x、y、z、i、j、k、a、b、c顺序
//};

#include "InfoPosMachineTool.h"

//struct InfoPosMachineToolBlock
//{
//	int				Gcode_id = 0;
//	std::string		Gcode_line = "";
//	double          LenComp_val = 0;
//	std::vector<InfoPosMachineTool> one_block;
//};

//struct InfoPosMachineToolBlock_Tool
//{
//	int 		tool_id = -1;
//	std::vector<InfoPosMachineToolBlock> one_tool_trace;
//};

struct InfoWarning
{
	int Gcode_ID = 0;
	std::string Gcode_line = "";
	std::string warn_info = "";
};

struct InfoGCodes
{
	int Gcode_ID = 0;
	QString Gcode_line;
};


