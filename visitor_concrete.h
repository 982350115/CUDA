#pragma once


#include "visitor.h"

class CAMTOOLSQILIB_EXPORT command_visitor : public visitor
{

public:
	command_visitor() {}
	~command_visitor() {}

	//virtual void visit_part_model(part_model_base* _v) override;
	//virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
	//virtual void visit_part_model_workpiece_point_cloud(part_model_workpiece_point_cloud* _v) override;
	//virtual void visit_part_model_workpiece_triangle_mesh(part_model_workpiece_triangle_mesh* _v) override;
	//virtual void visit_part_model_tool(part_model_tool* _v) override;
	//virtual void visit_part_frame(part_frame* _v) override;
	//virtual void visit_robot_target_joint(robot_target_joint* _v) override;
	//virtual void visit_robot_target_tcp(robot_target_tcp* _v) override;
	//virtual void visit_robot_move_lin(robot_move_lin* _v) override;
	//virtual void visit_robot_move_joint(robot_move_joint* _v) override;
	//virtual void visit_robot_target_joint_composite(robot_target_joint_composite* _v) override;
	//virtual void visit_robot_frange_composite(robot_frange_composite* _v) override;
	//virtual void visit_robot_frange_composite_linear_rail(robot_frange_composite_linear_rail* _v) override;
	//virtual void visit_robot_robroot_composite(robot_robroot_composite* _v) override;
	//virtual void visit_robot_robroot_composite_linear_rail(robot_robroot_composite_linear_rail* _v) override;
	//virtual void visit_tool_path_program(tool_path_program* _v) override;
	//virtual void visit_tool_path_generator(tool_path_generator_base* _v) override;

};

