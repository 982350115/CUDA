#pragma once

#include "rc_iterator.h"
#include "CRobotMatrix.h"
#include "CRobotParaEuler.h"
#include "CRobotParaJoints.h"
//#include "CFormInterfaceBase.h"
class CFormInterfaceBase;

using render_func = std::function<void()>;

class CAMTOOLSQILIB_EXPORT robot_component : public std::enable_shared_from_this<robot_component>
{
public:
	robot_component();
	virtual ~robot_component();

	//////////////////////////////////////////////////////////////////////////
	// 工具类型
	//////////////////////////////////////////////////////////////////////////
public:
	virtual void					set_tool_type(bool _type);
	bool							get_tool_type();
	bool							is_tool_type_ = true;		// true：工具型，false：工件型

	//////////////////////////////////////////////////////////////////////////
	// 初始化
	//////////////////////////////////////////////////////////////////////////
public:
	virtual void					init() {}
	virtual void					destroy() {}

	//////////////////////////////////////////////////////////////////////////
	// 示教器
	//////////////////////////////////////////////////////////////////////////
public:
	virtual void                    showDemonstrator() {}
	virtual void                    showDemonstrator(std::shared_ptr<CFormInterfaceBase> _dlg_ptr) {};
	virtual void                    setDemonstrator(std::shared_ptr<CFormInterfaceBase> _demon_controller) {}
	virtual void                    orderMove(CRobotParaJoints _order) {}
	virtual void                    orderMove(CRobotMatrix _order) {}
	virtual void                    orderMove(CRobotParaEuler _order) {}

	//////////////////////////////////////////////////////////////////////////
	// 序列化：Json
	//////////////////////////////////////////////////////////////////////////
public:
	virtual QJsonObject				output_Json() { QJsonObject json_value_; return json_value_; }
	virtual void					init_by_Json(QJsonObject _val) {}
	//QJsonObject                     json_value_;

	//////////////////////////////////////////////////////////////////////////
	// 名字
	//////////////////////////////////////////////////////////////////////////
public:
	virtual std::string				get_name() const { return name_; }
	virtual void					set_name(const std::string& _name);
	virtual std::string				to_string() { return name_; }
	std::string						name_ = "robot_component";
	std::string						type_name_ = "robot_component";
	virtual std::string				type_name() { return type_name_; }		// 类型名字
	std::string						icon_string_;									// 图标

	virtual void					translate(double _x, double _y, double _z) {}

	//////////////////////////////////////////////////////////////////////////
	// 避障与干涉检验
	//////////////////////////////////////////////////////////////////////////
public:


	//////////////////////////////////////////////////////////////////////////
	// 渲染
	//////////////////////////////////////////////////////////////////////////
public:
	void							set_renderer(vtkRenderer* _render);
	virtual void					render() { is_rendered_ = true; }
	virtual void					render_active() {}							// 只渲染激活基元
	virtual void					hide() { is_rendered_ = false; }
	virtual void					hide_child() {}
	bool							is_rendered_ = false;						// 是否渲染
	void							set_render_func(render_func _func);
	bool							render_offset_ = false;
	virtual void					set_render_offset(bool _val) { render_offset_ = _val; }

protected:
	render_func						render_func_;
	vtkRenderer* renderer_ = nullptr;							// 渲染器


	//////////////////////////////////////////////////////////////////////////
	// 变换矩阵
	//////////////////////////////////////////////////////////////////////////

public:
	virtual void						set_local_transform(transform_matrix_ptr _m);		// 设置局部变换矩阵
	virtual void						set_inner_transform(transform_matrix_ptr _m);		// 设置内部变换矩阵
	// 返回局部变换矩阵
	virtual transform_matrix_ptr	    get_local_transform() const;
	// 返回局部变换矩阵的逆矩阵
	virtual transform_matrix_ptr	    get_local_transform_inverse() const;
	// 返回全局变换矩阵——基元不保存全局变换矩阵，而是根据自身及所有父亲基元的变换矩阵计算而得
	virtual transform_matrix_ptr	    get_global_transform() const;
	// 返回末端变换矩阵——从父类法兰到局部变换、内部变换得到的
	virtual transform_matrix_ptr	    get_global_transform_end() const;
	// 返回内部变换矩阵
	virtual transform_matrix_ptr	    get_inner_transform() const;
	// 变换矩阵变化时，更新
	virtual void						on_transform_update() {}

	transform_matrix_ptr			    local_transform_ = std::make_shared<CRobotMatrix>();

	transform_matrix_ptr			    inner_transform_ = std::make_shared<CRobotMatrix>();

	// 辅助函数
	void								get_parent_transforms(std::vector<transform_matrix_ptr>& _m_) const;
	transform_matrix_ptr			    convert_transformation(CRobotMatrix& _m) const;

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：组合模式
	//////////////////////////////////////////////////////////////////////////
public:
	virtual void				add_component(robot_component_ptr) {}
	virtual void				set_component(int _index, robot_component_ptr _ptr) {}
	virtual int					num_components() const { return 0; }
	virtual int					num_sub_tree_items() const { return 0; }
	virtual robot_component_ptr	component_n(int _n) const { return nullptr; }
	virtual void				remove_component(robot_component_ptr) {}
	virtual void				remove_component(robot_component* _ptr) {}
	virtual void				remove_component(int _position, int _count) {}
	virtual void				clear() {}
	virtual void				reverse() {}
	virtual void				activate();										// 激活本基元
	virtual void				deactivate();										// 激活本基元
	virtual robot_component_ptr	get_active_child_component() { return nullptr; }
	int							index_in_parent();
	virtual void				insert_child(int pos, robot_component_ptr _child) {}
	virtual void				move_backward();
	virtual void				move_forward();
	void						set_show_sub_tree_item(bool _show);

protected:
	bool						show_sub_tree_items_ = true;

public:
	// 父对象
	void						set_parent(robot_component* _ptr);
	virtual robot_component*	get_parent() { return parent_; }
	virtual void				populate_parent() {}
	// 在类似树这种严格继承谱系式的数据结构中，子结点通常只被其父节点拥有，
	// 当父节点被析构后，子结点也应被析构。因此，从父节点到子节点的链接可以
	// 用std::unique_ptr 来表示，而由子节点到父节点的反向链接可以用裸指针
	// 安全实现，因为子节点的生存期不会比父节点的更长，所以不会出现子节点去
	// 提领父节点空悬指针的风险。《Effective Modern C++ 条款20》
	robot_component* parent_ = nullptr;
	bool						is_active_ = false;
	//vertex_t					graph_vertex_;

	//virtual void				write_graphviz(const std::wstring& _file_name);
	//virtual void				generator_graph(Graph& _g_);

	template<typename T>
	std::vector<std::shared_ptr<T>> get_all_sub_components();

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：职责链模式
	//////////////////////////////////////////////////////////////////////////
public:
	// 向机器人发送目标位置
	//virtual void						handler_to_robot_target(robot_target_base_ptr _t);
	// 向机器人发送变换矩阵
	virtual void						handler_set_transform_in_robot(transform_matrix_ptr _m);
	virtual void						handler_robot_update();
	// 向上层基元发送消息
	virtual void						handler_to_message(const std::wstring& _msg) const;
	virtual void						handler_to_status_bar_value(int _status_bar_value) const;
	// 返回对象指针
	//virtual lcg_face_list_base* get_lcg_face_list();
	//virtual part_model_base* get_part_model();
	//virtual part_model_workpiece_face_list* get_part_model_workpiece();		//	返回对象所在工件
	//virtual part_model_tool* get_part_model_tool();				//	返回对象所在工具
	//virtual robot* get_robot();						//  返回所在机器人
	//virtual robot_frange_composite* get_robot_frange_composite();		//	返回对象所在机器人法兰盘
	//virtual robot_robroot_composite* get_robot_robroot_composite();		//	返回对象所在机器人底座
	//virtual tool_path_generator_base* get_tool_path_generator();			//	返回对象所在加工路径
	virtual vtkRenderer* get_renderer() const;				//  返回vtkRenderer

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：迭代器模式
	//////////////////////////////////////////////////////////////////////////
public:
	virtual rc_iterator_ptr				create_iterator() const { return nullptr; }
	virtual rc_iterator_ptr				create_composite_iterator() const { return nullptr; }

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：命令模式
	//////////////////////////////////////////////////////////////////////////
	virtual void						on_context_menu();
	virtual void						on_mouse_press();
	virtual void						on_double_click();
	void								set_command(command_ptr _ptr);
	void								set_menu(void* _ptr);
private:
	command_ptr						    command_ = nullptr;

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：访问者模式
	//////////////////////////////////////////////////////////////////////////
public:
	virtual	void						accept(visitor_ptr _v) {}            // 选择功能相关，待研究
};

typedef std::shared_ptr<robot_component> PTR_robot_component;

template<typename T>
std::vector<std::shared_ptr<T>> robot_component::get_all_sub_components()
{
	std::vector<std::shared_ptr<T>> res;
	rc_iterator_ptr it_tool = create_composite_iterator();
	if (it_tool)
	{
		while (it_tool->has_next())
		{
			robot_component_ptr rc = it_tool->next();
			if (std::shared_ptr<T> p = std::dynamic_pointer_cast<T>(rc))
			{
				res.push_back(p);
			}
		}
	}
	return res;
}

//////////////////////////////////////////////////////////////////////////
// 类：组合
//////////////////////////////////////////////////////////////////////////
class CAMTOOLSQILIB_EXPORT robot_component_composite : public robot_component
{
public:
	robot_component_composite();
	virtual ~robot_component_composite();

	//virtual std::string				type_name() override { return "robot_component_composite"; }

	virtual void					set_tool_type(bool _type) override;

	// 初始化
	//////////////////////////////////////////////////////////////////////////
	virtual	void					init() override;
	virtual void					destroy() override;

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：组合模式
	//////////////////////////////////////////////////////////////////////////
	virtual void					add_component(robot_component_ptr _ptr) override;
	virtual void					set_component(int _index, robot_component_ptr _ptr) override;
	virtual void					remove_component(robot_component_ptr _ptr) override;
	virtual void					remove_component(robot_component* _ptr) override;
	virtual void					remove_component(int _position, int _count) override;
	virtual void					clear() override;
	virtual void					reverse() override;
	virtual int						num_components() const override;
	virtual int						num_sub_tree_items() const;
	virtual robot_component_ptr		component_n(int _n) const override;
	virtual robot_component_ptr		get_active_child_component();
	virtual void					insert_child(int pos, robot_component_ptr _child) override;
	virtual void					populate_parent() override;
	void							set_parent(robot_component* _ptr);
	virtual void					activate();											// 激活本基元
	virtual void					deactivate();										// 激活本基元
	//virtual void					write_graphviz(const std::wstring& _file_name);
	//virtual void					generator_graph(Graph& _g_) override;
	

	//////////////////////////////////////////////////////////////////////////
	// 观察模式：观察者模式
	//////////////////////////////////////////////////////////////////////////
	void			register_observer(robot_composite_observer* _observer);
	void			clear_observers();
	void			notify_observers(int _event_id = 0);
	std::list<robot_composite_observer*>	raw_observers_;

	//////////////////////////////////////////////////////////////////////////
	// 渲染
	//////////////////////////////////////////////////////////////////////////
	virtual void					render() override;
	virtual void					render_active() override;
	virtual void					hide() override;
	virtual void					hide_child() override;
	virtual void					set_render_offset(bool _val) override;

	//////////////////////////////////////////////////////////////////////////
	// 变换矩阵
	//////////////////////////////////////////////////////////////////////////
	virtual void					updateSubSystem();
	virtual void					on_transform_update() override;

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：迭代器模式
	//////////////////////////////////////////////////////////////////////////
	virtual rc_iterator_ptr			create_iterator() const override;
	virtual rc_iterator_ptr			create_composite_iterator() const override;

	//////////////////////////////////////////////////////////////////////////
	// 设计模式：访问者模式
	//////////////////////////////////////////////////////////////////////////
	virtual	void					accept(visitor_ptr _v) override;

	//////////////////////////////////////////////////////////////////////////
	// 支持c++11的for循环遍历
	//////////////////////////////////////////////////////////////////////////
	std::vector<robot_component_ptr>::iterator begin() {
		return components_.begin();
	}
	std::vector<robot_component_ptr>::iterator end() {
		return components_.end();
	}
	std::vector<robot_component_ptr>::const_iterator begin() const {
		return components_.begin();
	}
	std::vector<robot_component_ptr>::const_iterator end() const {
		return components_.end();
	}	


public:

	mutable std::vector<robot_component_ptr> components_;
};
