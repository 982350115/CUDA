#pragma once
#include "camtoolsqilib_global.h"
//////////////////////////////////////////////////////////////////////////
// 设计模式——访问者
//////////////////////////////////////////////////////////////////////////

class CAMTOOLSQILIB_EXPORT visitor
{
public:
	visitor();
	~visitor();

	virtual void visit_robot_component(robot_component* _v) {}
	virtual void visit_robot_component_composite(robot_component_composite* _v) {}
	//virtual void visit_part_model(part_model_base* _v){}
	//virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v){}
	//virtual void visit_part_model_workpiece_point_cloud(part_model_workpiece_point_cloud* _v) {}
	//virtual void visit_part_model_workpiece_triangle_mesh(part_model_workpiece_triangle_mesh* _v) {}
	//virtual void visit_part_model_tool(part_model_tool* _v){}
	//virtual void visit_part_model_environment(part_model_environment* _v){}
	//virtual void visit_part_frame(part_frame* _v){}
	//virtual void visit_robot_target_joint(robot_target_joint* _v){}
	//virtual void visit_robot_target_tcp(robot_target_tcp* _v){}
	//virtual void visit_robot_move_lin(robot_move_lin* _v){}
	//virtual void visit_robot_move_joint(robot_move_joint* _v){}
	//virtual void visit_robot_target_joint_composite(robot_target_joint_composite* _v){}
	//virtual void visit_robot_frange_composite(robot_frange_composite* _v){}
	//virtual void visit_robot_frange_composite_linear_rail(robot_frange_composite_linear_rail* _v){}
	//virtual void visit_robot_robroot_composite(robot_robroot_composite* _v){}
	//virtual void visit_robot_robroot_composite_linear_rail(robot_robroot_composite_linear_rail* _v){}
	//virtual void visit_tool_path_program(tool_path_program* _v){}
	//virtual void visit_tool_path_generator(tool_path_generator_base* _v){}
};


//// 根据VTK_CELL_ID设置选择曲面
//class CAMTOOLSQILIB_EXPORT visitor_set_selected_face_by_vtk_id : public visitor
//{
//public:
//	visitor_set_selected_face_by_vtk_id(){}
//	~visitor_set_selected_face_by_vtk_id(){}
//
//	void set_ids(const std::vector<selected_face_id_ptr>& _ids);
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//	std::vector<selected_face_id_ptr> selected_face_ids_;
//};
//
//class CAMTOOLSQILIB_EXPORT visitor_set_collision_face_by_vtk_id : public visitor
//{
//public:
//	visitor_set_collision_face_by_vtk_id(){}
//	~visitor_set_collision_face_by_vtk_id(){}
//
//	void set_ids(const std::vector<selected_face_id_ptr>& _ids);
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//	std::vector<selected_face_id_ptr> selected_face_ids_;
//};
//
//// 根据PID设置选择曲面
//class CAMTOOLSQILIB_EXPORT visitor_set_selected_face_by_pid : public visitor
//{
//public:
//	visitor_set_selected_face_by_pid() {}
//	~visitor_set_selected_face_by_pid() {}
//
//	void set_ids(const std::vector<selected_face_id_ptr>& _ids);
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//	std::vector<selected_face_id_ptr> selected_face_ids_;
//};
//
//// 取消所有选择
//class CAMTOOLSQILIB_EXPORT visitor_select_all : public visitor
//{
//public:
//	visitor_select_all() {}
//	~visitor_select_all() {}
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//};
//
//// 取消所有选择
//class CAMTOOLSQILIB_EXPORT visitor_deselect_all : public visitor
//{
//public:
//	visitor_deselect_all() {}
//	~visitor_deselect_all() {}
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//};
//
//// 取消所有选择
//class CAMTOOLSQILIB_EXPORT visitor_deselect_all_collision_faces : public visitor
//{
//public:
//	visitor_deselect_all_collision_faces() {}
//	~visitor_deselect_all_collision_faces() {}
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//};
//
//// 根据VTK_ACTOR获得face_list_id
//class CAMTOOLSQILIB_EXPORT visitor_get_face_list_by_vtk_actor : public visitor
//{
//public:
//	visitor_get_face_list_by_vtk_actor() {}
//	~visitor_get_face_list_by_vtk_actor() {}
//
//	// 输入
//	vtkActor* actor_ = nullptr;
//	// 输出
//	int face_list_id_ = -1;
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//};
//
//
//// 获得当前所有选择曲面
//class CAMTOOLSQILIB_EXPORT visitor_get_selected_faces : public visitor
//{
//public:
//	visitor_get_selected_faces() {}
//	~visitor_get_selected_faces() {}
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//
//	std::vector<lcg_face_ptr>			_faces_;
//	std::vector<selected_face_id_ptr>	_face_ids_;
//};
//
//class CAMTOOLSQILIB_EXPORT visitor_get_collision_faces : public visitor
//{
//public:
//	visitor_get_collision_faces() {}
//	~visitor_get_collision_faces() {}
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//
//	std::vector<lcg_face_ptr>			collision_faces_;
//	std::vector<selected_face_id_ptr>	collision_face_ids_;
//};
//
//
//// 根据 VTK_ID 获得选择曲线
//class CAMTOOLSQILIB_EXPORT visitor_get_selected_edge_by_vtk_id : public visitor
//{
//public:
//	visitor_get_selected_edge_by_vtk_id();
//	~visitor_get_selected_edge_by_vtk_id() {}
//
//	// 输入
//	selecte_edge_vtk_id_ptr edge_vtk_id_ = nullptr;
//	// 输出
//	selected_edge_ptr selected_edge_ = nullptr;
//
//	std::wstring to_string();
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//};
//
//// 根据 VTK_ID 获得选择曲线
//class CAMTOOLSQILIB_EXPORT visitor_get_selected_edge_by_pid : public visitor
//{
//public:
//	visitor_get_selected_edge_by_pid();
//	~visitor_get_selected_edge_by_pid() {}
//
//	// 输入、输出
//	selected_edge_ptr selected_edge_ = nullptr;
//
//	virtual void visit_part_model_workpiece(part_model_workpiece_face_list* _v) override;
//};