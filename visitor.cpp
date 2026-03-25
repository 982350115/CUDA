#include "stdafx.h"

//#include "lcg_edge.h"
//#include "lcg_face.h"
//#include "part_model_base.h"
//#include "lcg_face_list_base.h"

#include "visitor.h"

visitor::visitor()
{
}


visitor::~visitor()
{
}

//void visitor_set_selected_face_by_vtk_id::set_ids(const std::vector<selected_face_id_ptr>& _ids)
//{
//	selected_face_ids_.clear();
//	std::copy(_ids.begin(), _ids.end(), std::back_inserter(selected_face_ids_));
//}
//
//void visitor_set_collision_face_by_vtk_id::set_ids(const std::vector<selected_face_id_ptr>& _ids)
//{
//	selected_face_ids_.clear();
//	std::copy(_ids.begin(), _ids.end(), std::back_inserter(selected_face_ids_));
//}
//
//void visitor_set_selected_face_by_vtk_id::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//
//	for (auto p : selected_face_ids_)
//	{
//		if (f && f->id_ == p->face_list_id_)
//		{
//			f->set_selected_face_cell_id(p->face_vtk_cell_id_);
//		}
//	}
//}
//
//void visitor_set_collision_face_by_vtk_id::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//
//	for (auto p : selected_face_ids_)
//	{
//		if (f && f->id_ == p->face_list_id_)
//		{
//			f->set_collision_face_cell_id(p->face_vtk_cell_id_);
//		}
//	}
//}
//
//void visitor_set_selected_face_by_pid::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//
//	for (auto p : selected_face_ids_)
//	{
//		if (f && f->id_ == p->face_list_id_)
//		{
//			f->set_selected_face_by_ids(selected_face_ids_);
//		}
//	}
//}
//
//void visitor_set_selected_face_by_pid::set_ids(const std::vector<selected_face_id_ptr>& _ids)
//{
//	selected_face_ids_.clear();
//	std::copy(_ids.begin(), _ids.end(), std::back_inserter(selected_face_ids_));
//}
//
//void visitor_deselect_all::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//
//	if (f)
//	{
//		f->deselect_all();
//		f->hide_highlight_edges();
//		f->get_highlight_edge_composite()->clear();
//	}
//}
//
//void visitor_get_face_list_by_vtk_actor::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	auto f = _v->get_face_list();
//	if (f && f->faces_vtk_actor_ == actor_)
//	{
//		face_list_id_ = f->id_;
//	}
//}
//
//void visitor_get_selected_faces::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	_v->get_face_list()->get_selected_faces(_faces_);
//	_v->get_face_list()->get_selected_face_ids(_face_ids_);
//}
//
//visitor_get_selected_edge_by_vtk_id::visitor_get_selected_edge_by_vtk_id() : 
//	edge_vtk_id_(std::make_shared<selected_edge_vtk_id>())
//{
//
//}
//
//std::wstring visitor_get_selected_edge_by_vtk_id::to_string()
//{
//	if (selected_edge_)
//	{
//		int pid = selected_edge_->edge_pid_;
//		
//		std::wstring str;
//		str += L"【pid = ";
//		auto pid_str = std::to_wstring(pid);
//		str += pid_str;
//
//		if (selected_edge_->sense_)
//		{
//			str += L", sense = true】";
//		}
//		else
//		{
//			str += L", sense = false】";
//		}
//		return str;
//	}
//	else
//	{
//		return L"null";
//	}
//}
//
//void visitor_get_selected_edge_by_vtk_id::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	auto f = _v->get_face_list();
//	if (f && f->edges_vtk_actor_ == edge_vtk_id_->edge_actor_)
//	{
//		lcg_edge_ptr e = nullptr;
//		f->get_selected_edge(edge_vtk_id_->edge_actor_, edge_vtk_id_->edge_cell_id, e);
//		if (e)
//		{
//			selected_edge_ = std::make_shared<selected_edge>();
//			selected_edge_->face_list_id_ = f->id_;
//			selected_edge_->edge_pid_ = e->get_edge_pid();
//			selected_edge_->sense_ = true;
//			selected_edge_->set_edge(e);
//		}
//	}
//}
//
//visitor_get_selected_edge_by_pid::visitor_get_selected_edge_by_pid()
//{
//
//}
//
//void visitor_get_selected_edge_by_pid::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//	if (f)
//	{
//		f->get_selected_edge(selected_edge_);
//	}
//}
//
//void visitor_get_collision_faces::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	_v->get_face_list()->get_collision_faces(collision_faces_);
//	_v->get_face_list()->get_collision_face_ids(collision_face_ids_);
//}
//
//void visitor_deselect_all_collision_faces::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//	if (f)
//	{
//		f->deselect_all_collision_faces();
//	}
//}
//
//void visitor_select_all::visit_part_model_workpiece(part_model_workpiece_face_list* _v)
//{
//	lcg_face_list_base_ptr f = _v->get_face_list();
//
//	if (f)
//	{
//		f->select_all();
//	}
//}
