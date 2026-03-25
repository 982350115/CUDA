#include "stdafx.h"

#include "command_concrete.h"
#include "visitor_concrete.h"
//#include "part_model_base.h"
//#include "part_frame.h"
//#include "robot_target_base.h"
//#include "robot_move_base.h"
//#include "robot.h"
//#include "tool_path_generator_base.h"

//void command_visitor::visit_part_model(part_model_base* _v)
//{
//	
//	visitor::visit_part_model(_v);
//	
//	std::shared_ptr<command_workpiece> c = std::make_shared<command_workpiece>();
//	_v->set_command(c);
//
//}
//
//void command_visitor::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	visitor::visit_part_model_workpiece(_v);
//
//	std::shared_ptr<command_workpiece> c = std::make_shared<command_workpiece>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_part_model_workpiece_point_cloud(part_model_workpiece_point_cloud* _v)
//{
//	visitor::visit_part_model_workpiece_point_cloud(_v);
//
//	std::shared_ptr<command_workpiece> c = std::make_shared<command_workpiece>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_part_model_workpiece_triangle_mesh(part_model_workpiece_triangle_mesh* _v)
//{
//	visitor::visit_part_model_workpiece_triangle_mesh(_v);
//
//	std::shared_ptr<command_workpiece> c = std::make_shared<command_workpiece>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_part_model_tool(part_model_tool* _v)
//{
//	visitor::visit_part_model(_v);
//
//	std::shared_ptr<command_tool> c = std::make_shared<command_tool>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_part_frame(part_frame* _v)
//{
//	visitor::visit_part_frame(_v);
//	std::shared_ptr<command_frame> c = std::make_shared<command_frame>(_v);
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_target_joint(robot_target_joint* _v)
//{
//	visitor::visit_robot_target_joint(_v);
//	std::shared_ptr<command_robot_target_joint> c = std::make_shared<command_robot_target_joint>(_v);
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_target_tcp(robot_target_tcp* _v)
//{
//	visitor::visit_robot_target_tcp(_v);
//	std::shared_ptr<command_robot_target_tcp> c = std::make_shared<command_robot_target_tcp>(_v);
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_move_lin(robot_move_lin* _v)
//{
//	visitor::visit_robot_move_lin(_v);
//	std::shared_ptr<command_robot_move_line> c = std::make_shared<command_robot_move_line>(_v);
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_move_joint(robot_move_joint* _v)
//{
//	visitor::visit_robot_move_joint(_v);
//	std::shared_ptr<command_robot_move_joint> c = std::make_shared<command_robot_move_joint>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_target_joint_composite(robot_target_joint_composite* _v)
//{
//	visitor::visit_robot_target_joint_composite(_v);
//	std::shared_ptr<command_robot_target_joint_composite> c = 
//		std::make_shared<command_robot_target_joint_composite>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_frange_composite(robot_frange_composite* _v)
//{
//	visitor::visit_robot_frange_composite(_v);
//	std::shared_ptr<command_robot_frange_composite> c =
//		std::make_shared<command_robot_frange_composite>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_frange_composite_linear_rail(robot_frange_composite_linear_rail* _v)
//{
//	visitor::visit_robot_frange_composite_linear_rail(_v);
//	std::shared_ptr<command_robot_frange_composite_linear_rail> c =
//		std::make_shared<command_robot_frange_composite_linear_rail>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_robroot_composite(robot_robroot_composite* _v)
//{
//	visitor::visit_robot_robroot_composite(_v);
//	std::shared_ptr<command_robot_robroot_composite> c =
//		std::make_shared<command_robot_robroot_composite>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_robot_robroot_composite_linear_rail(robot_robroot_composite_linear_rail* _v)
//{
//	visitor::visit_robot_robroot_composite_linear_rail(_v);
//	std::shared_ptr<command_robot_robroot_composite_linear_rail> c =
//		std::make_shared<command_robot_robroot_composite_linear_rail>();
//	_v->set_command(c);
//}
//
//void command_visitor::visit_tool_path_program(tool_path_program* _v)
//{
//	visitor::visit_tool_path_program(_v);
//	std::shared_ptr<command_tool_path_program> c =
//		std::make_shared<command_tool_path_program>(_v);
//	_v->set_command(c);
//}
//
//void command_visitor::visit_tool_path_generator(tool_path_generator_base* _v)
//{
//	visitor::visit_tool_path_generator(_v);
//	std::shared_ptr<command_tool_path_generator> c = std::make_shared<command_tool_path_generator>(_v);
//	_v->set_command(c);
//}
