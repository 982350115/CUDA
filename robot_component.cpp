#include "stdafx.h"

#include "command.h"
#include "robot_composite_observer.h"
#include "robot_component.h"

robot_component::robot_component()
{
}

robot_component::~robot_component()
{
	// <<Effective C++ 第三版>>
	// 条款9：在构造和析构期间不要调用virtual函数，因为这类调用从不下降至derived class
}

void robot_component::set_tool_type(bool _type)
{
	is_tool_type_ = _type;
}

bool robot_component::get_tool_type()
{
	return is_tool_type_;
}

void robot_component::set_name(const std::string& _name)
{
	name_ = _name;
}

void robot_component::set_render_func(render_func _func)
{
	render_func_ = _func;
}

int robot_component::index_in_parent()
{
	if (parent_)
	{
		robot_component_composite* p = (robot_component_composite*)(parent_);
		if (p)
		{
			std::vector<robot_component_ptr>* c = &p->components_;
			auto ite1 = std::find(c->begin(), c->end(), shared_from_this());
			auto index1 = std::distance(std::begin(*c), ite1);
			return index1;
		}
	}
	return 0;
}

void robot_component::activate()
{
	// 禁止其它项
	// 本软件暂不支持激活功能
	if (parent_)
	{
		robot_component_composite* r = dynamic_cast<robot_component_composite*>(parent_);
		if (r)
		{
			for (auto p : r->components_)
			{
				p->deactivate();
			}
		}
	}
	// 激活自身
	is_active_ = true;
}

void robot_component::deactivate()
{
	is_active_ = false;
	// hide();
}

void robot_component::move_backward()
{
	if (parent_ && parent_->num_components() > 0)
	{
		if (robot_component_composite* r = static_cast<robot_component_composite*>(parent_))
		{
			int idx = index_in_parent();
			if (idx > 0)
			{
				auto p0 = parent_->component_n(idx - 1);
				auto p1 = parent_->component_n(idx);
				r->components_[idx - 1] = p1;
				r->components_[idx] = p0;
			}
		}
	}
}

void robot_component::move_forward()
{
	if (parent_ && parent_->num_components() > 0)
	{
		if (robot_component_composite* r = static_cast<robot_component_composite*>(parent_))
		{
			int idx = index_in_parent();
			if (idx + 1 < parent_->num_components())
			{
				auto p0 = parent_->component_n(idx + 1);
				auto p1 = parent_->component_n(idx);
				r->components_[idx + 1] = p1;
				r->components_[idx] = p0;
			}
		}
	}
}

void robot_component::set_show_sub_tree_item(bool _show)
{
	show_sub_tree_items_ = _show;
}

void robot_component::set_parent(robot_component* _ptr)
{
	parent_ = _ptr;
	if (command_)
	{
		command_->parent_ = this;
	}
}


void robot_component::on_context_menu()
{
	if (command_)
	{
		command_->execute_context_menu();
	}
}

void robot_component::on_mouse_press()
{
	if (command_)
	{
		command_->execute_mouse_press();
	}
}

void robot_component::on_double_click()
{
	if (command_)
	{
		command_->execute_double_click();
	}
}

void robot_component::set_command(command_ptr _ptr)
{
	command_ = _ptr;
}

void robot_component::set_menu(void* _ptr)
{
	if (command_)
	{
		command_->menu_ = _ptr;
	}
}

robot_component_composite::robot_component_composite()
{
	name_ = "robot_component_composite";
}

robot_component_composite::~robot_component_composite()
{
}

void robot_component_composite::set_tool_type(bool _type)
{
	robot_component::set_tool_type(_type);
	for (auto p : components_)
	{
		p->set_tool_type(_type);
	}
}

void robot_component_composite::init()
{
	for (auto p : components_)
	{
		p->init();
	}
}

void robot_component_composite::destroy()
{
	for (auto p : components_)	
	{
		p->destroy();
	}
}

void robot_component_composite::add_component(robot_component_ptr _ptr)
{
	if (_ptr)
	{
		components_.push_back(_ptr);
		_ptr->set_parent(this);
	}
}

void robot_component_composite::set_component(int _index, robot_component_ptr _ptr)
{
	if (0 <= _index && _index < components_.size())
	{
		components_[_index] = _ptr;
	}
}

void robot_component_composite::remove_component(robot_component_ptr _ptr)
{
	if (_ptr)
	{
		components_.erase(std::remove(components_.begin(), components_.end(), _ptr), components_.end());
	}
}

void robot_component_composite::remove_component(robot_component* _ptr)
{
	if (_ptr)
	{
		components_.erase(std::remove_if(components_.begin(), components_.end(),
			[_ptr](robot_component_ptr p)
			{
				auto p1 = p.get();
				auto p2 = _ptr;

				return (p.get() == _ptr);
			}), components_.end());
	}
}

void robot_component_composite::remove_component(int _position, int _count)
{
	robot_component::remove_component(_position, _count);
	if (0 <= _position && 0 <= _count && (_position + _count <= components_.size()))
	{
		components_.erase(components_.begin() + _position, components_.begin() + _position + _count);
	}
}

void robot_component_composite::clear()
{
	components_.clear();
}

void robot_component_composite::reverse()
{
	std::reverse(components_.begin(), components_.end());
}

int robot_component_composite::num_components() const
{
	return static_cast<int>(components_.size());
}

int robot_component_composite::num_sub_tree_items() const
{
	if (show_sub_tree_items_)
	{
		return num_components();
	}
	else
	{
		return 0;
	}
}

robot_component_ptr robot_component_composite::component_n(int _n) const
{
	return components_[_n];
}

robot_component_ptr robot_component_composite::get_active_child_component()
{
	auto p = std::find_if(components_.begin(), components_.end(), [](robot_component_ptr r) { return r->is_active_; });
	if (p != components_.end())
	{
		return (*p);
	}
	else
	{
		return nullptr;
	}
}

void robot_component_composite::insert_child(int pos, robot_component_ptr _child)
{
	if (pos <= components_.size())
	{
		components_.insert(components_.begin() + pos, _child);
	}
	populate_parent();
}

void robot_component_composite::populate_parent()
{
	robot_component::populate_parent();
	for (auto p : components_)
	{
		p->set_parent(this);
	}
	for (auto p : components_)
	{
		p->populate_parent();
	}
}

void robot_component_composite::set_parent(robot_component* _ptr)
{
	robot_component::set_parent(_ptr);
	for (auto p : components_)
	{
		p->set_parent(_ptr);
	}
}

void robot_component_composite::activate()
{
	robot_component::activate();
	for (auto p : components_)
	{
		p->activate();
	}
}

void robot_component_composite::deactivate()
{
	robot_component::deactivate();
	for (auto p : components_)
	{
		p->deactivate();
	}
}

void robot_component_composite::register_observer(robot_composite_observer* _observer)
{
	raw_observers_.push_back(_observer);
}

void robot_component_composite::clear_observers()
{
	raw_observers_.clear();
}

void robot_component_composite::notify_observers(int _event_id)
{
	int cnt = raw_observers_.size();
	for (auto i = raw_observers_.begin(); i != raw_observers_.end(); ++i)
	{
		if (*i)
		{
			(*i)->update(*this, _event_id);
		}
	}
}

void robot_component_composite::render()
{
	robot_component::render();
	for (auto com : components_)
	{
		if (auto r = get_renderer())
		{
			com->set_renderer(r);
			com->render();
		}
	}
}

void robot_component_composite::render_active()
{
	auto p = get_active_child_component();
	if (p && get_renderer())
	{
		auto r = get_renderer();
		p->set_renderer(r);
		p->render();
		r->GetRenderWindow()->Render();
	}
}

void robot_component_composite::hide()
{
	robot_component::hide();
	for (auto com : components_)
	{
		if (auto r = get_renderer())
		{
			com->set_renderer(r);
			com->hide();
		}
	}
}

void robot_component_composite::hide_child()
{
	if (auto r = get_renderer())
	{
		for (auto p : components_)
		{
			p->set_renderer(r);
			p->hide_child();
		}

		r->GetRenderWindow()->Render();
	}
}

void robot_component_composite::set_render_offset(bool _val)
{
	robot_component::set_render_offset(_val);
	for (auto p : components_)
	{
		p->set_render_offset(_val);
	}
}

void robot_component_composite::updateSubSystem()
{
	auto f = this->get_all_sub_components<robot_component_composite>();
	for (auto f1 : f)
	{
		f1->on_transform_update();
	}
}

void robot_component_composite::on_transform_update()
{
	robot_component::on_transform_update();
	for (auto p : components_)
	{
		p->on_transform_update();
	}
}

rc_iterator_ptr robot_component_composite::create_iterator() const
{
	auto p = std::make_shared<rc_vector_iterator>(components_);
	return p;
}

rc_iterator_ptr robot_component_composite::create_composite_iterator() const
{
	auto p = std::make_shared<rc_composite_iterator>(create_iterator());
	return p;
}

void robot_component_composite::accept(visitor_ptr _v)
{
	robot_component::accept(_v);
	for (auto& v : components_)
	{
		v->accept(_v);
	}
}

void robot_component::set_renderer(vtkRenderer* _render)
{
	renderer_ = _render;
}

vtkRenderer* robot_component::get_renderer() const
{
	if (renderer_)
	{
		return renderer_;
	}
	else
	{
		if (parent_)
		{
			return parent_->get_renderer();
		}
		else
		{
			return nullptr;
		}
	}
}

void robot_component::set_local_transform(transform_matrix_ptr _m)
{
	local_transform_ = _m;
}

void robot_component::set_inner_transform(transform_matrix_ptr _m)
{
	inner_transform_ = _m;
}

transform_matrix_ptr robot_component::get_local_transform() const
{
	return local_transform_;
}

transform_matrix_ptr robot_component::get_local_transform_inverse() const
{
	auto m = local_transform_->invert();
	return m;
}

// 返回内部变换矩阵
transform_matrix_ptr robot_component::get_inner_transform() const
{
	return inner_transform_;
}

transform_matrix_ptr robot_component::get_global_transform() const
{
	std::vector<transform_matrix_ptr> m;
	m.push_back(local_transform_);
	get_parent_transforms(m);

	std::reverse(m.begin(), m.end());

	transform_matrix_ptr m1 = std::make_shared<CRobotMatrix>();
	for (auto mm : m)
	{
		if (mm)
		{
			(*m1) = (*m1) * (*mm);
		}
	}

	//(*m1) = (*m1) * (*local_transform_);

	return m1;
}

transform_matrix_ptr robot_component::get_global_transform_end() const
{
	transform_matrix_ptr m1 = std::make_shared<CRobotMatrix>();
	
	transform_matrix_ptr pe = std::make_shared<CRobotMatrix>(); 
	if (parent_)
	{
		pe = parent_->get_global_transform_end();
	}
	
	(*m1) = (*pe) * (*local_transform_);
	(*m1) = (*m1) * (*inner_transform_);

	return m1;
}

void robot_component::get_parent_transforms(std::vector<transform_matrix_ptr>& _m_) const
{
	if (parent_)
	{
		_m_.push_back(parent_->get_local_transform());
#ifdef _DEBUG
		//		std::string str = parent_->get_local_transform()->to_string();
#endif
		parent_->get_parent_transforms(_m_);
	}
}

transform_matrix_ptr robot_component::convert_transformation(CRobotMatrix& _m) const
{
	transform_matrix_ptr m1 = std::make_shared<CRobotMatrix>(_m);

	return m1;
}

//void robot_component::handler_to_robot_target(robot_target_base_ptr _t)
//{
//	if (parent_)
//	{
//		parent_->handler_to_robot_target(_t);
//	}
//}

void robot_component::handler_set_transform_in_robot(transform_matrix_ptr _m)
{
	if (parent_)
	{
		parent_->handler_set_transform_in_robot(_m);
	}
}

void robot_component::handler_robot_update()
{
	if (parent_)
	{
		parent_->handler_robot_update();
	}
}

void robot_component::handler_to_message(const std::wstring& _msg) const
{
	if (parent_)
	{
		parent_->handler_to_message(_msg);
	}
}

void robot_component::handler_to_status_bar_value(int _status_bar_value) const
{
	if (parent_)
	{
		parent_->handler_to_status_bar_value(_status_bar_value);
	}
}


//lcg_face_list_base* robot_component::get_lcg_face_list()
//{
//	if (parent_)
//	{
//		return parent_->get_lcg_face_list();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//part_model_workpiece_face_list* robot_component::get_part_model_workpiece()
//{
//	if (parent_)
//	{
//		return ((robot_component*)parent_)->get_part_model_workpiece();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//part_model_tool* robot_component::get_part_model_tool()
//{
//	if (parent_)
//	{
//		return parent_->get_part_model_tool();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//robot_frange_composite* robot_component::get_robot_frange_composite()
//{
//	if (parent_)
//	{
//		return parent_->get_robot_frange_composite();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//robot_robroot_composite* robot_component::get_robot_robroot_composite()
//{
//	if (parent_)
//	{
//		return parent_->get_robot_robroot_composite();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//tool_path_generator_base* robot_component::get_tool_path_generator()
//{
//	if (auto p = get_parent())
//	{
//		return p->get_tool_path_generator();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//part_model_base* robot_component::get_part_model()
//{
//	if (parent_)
//	{
//		return parent_->get_part_model();
//	}
//	else
//	{
//		return nullptr;
//	}
//}

//robot* robot_component::get_robot()
//{
//	if (parent_)
//	{
//		return parent_->get_robot();
//	}
//	else
//	{
//		return nullptr;
//	}
//}