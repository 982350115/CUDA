#include "stdafx.h"
#include "repository_machineNode.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "CStringTranslator.h"
#include "defines_qt.h"

#include "repository_machineNode_X.h"
#include "repository_machineNode_Y.h"
#include "repository_machineNode_Z.h"
#include "repository_machineNode_A.h"
#include "repository_machineNode_B.h"
#include "repository_machineNode_C.h"
#include "repository_machineNode_S.h"
#include "repository_machineNode_W.h"
#include "repository_fixture.h"

repository_machineNode::repository_machineNode()
{
	icon_string_ = STATION_16_ICON;
	std::shared_ptr<command_machine_node> c = std::make_shared<command_machine_node>();
	set_command(c);

	transform_matrix_ptr _zero_m = std::make_shared<CRobotMatrix>();
	set_local_transform(_zero_m);

	CRobotMatrix zero;
	frame_simu.init_frame(zero);
	//frame_simu_ptr = std::make_shared<VTK_Coord>();
}

repository_machineNode::~repository_machineNode()
{

}

void repository_machineNode::import_stl_model(QString _pathString)
{
	CStringTranslator trans_tool;
	QString fileName = QFileInfo(_pathString).fileName();

	robot_module_ptr one_module = std::make_shared<robot_module>();
	//one_module = std::make_shared<robot_module>();

	this->insert_child(0, one_module);
	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	one_module->load_robot_module_imp(trans_tool.QString_To_stdString(_pathString), _color);
	one_module->set_name(trans_tool.QString_To_stdString(fileName));
	one_module->update_module(); //多线程测试

}

vtkActor_ptr repository_machineNode::import_stl_model_without_refresh(QString _pathString)
{
	CStringTranslator trans_tool;
	QString fileName = QFileInfo(_pathString).fileName();

	robot_module_ptr one_module = std::make_shared<robot_module>();
	//one_module = std::make_shared<robot_module>();

	this->insert_child(0, one_module);
	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	vtkActor_ptr res_vtkPtr = one_module->load_robot_module_imp(trans_tool.QString_To_stdString(_pathString), _color);
	one_module->set_name(trans_tool.QString_To_stdString(fileName));

	return res_vtkPtr;
}

void repository_machineNode::unload_stl_model()
{
	std::vector<robot_module_ptr> stl_parts = this->getSubParts();

	for (int i = 0; i < stl_parts.size(); i++)
	{
		stl_parts.at(i)->unload_robot_module_stl();

		this->remove_component(stl_parts.at(i));
	}

}

void repository_machineNode::unload_stl_model_raw()
{
	std::vector<robot_module_ptr> stl_parts = this->getSubParts();

	for (int i = 0; i < stl_parts.size(); i++)
	{
		this->remove_component(stl_parts.at(i));
	}
}


void repository_machineNode::update_stl_model(CRobotMatrix _currentM)
{
	int num = this->num_components();

	for (int i = 0; i < num; i++)
	{
		if (this->component_n(i)->type_name() == "subPart")
		{
			robot_module_ptr one_module = std::static_pointer_cast<robot_module>(this->component_n(i));
			one_module->set_current_matrix(_currentM);
			one_module->update_module();//多线程测试
		}
		else if (this->component_n(i)->type_name() == "nodePart" || this->component_n(i)->type_name() == "handle" || this->component_n(i)->type_name() == "handle_e")
		{
			PTR_repository_machineNode thisNode = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
			thisNode->update_stl_model(_currentM);
		}
	}

	//std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	//int num = all_components.size();
	//for (int i = 0; i < num; i++)
	//{
	//	if (all_components.at(i)->type_name() == "subPart")
	//	{
	//		robot_module_ptr one_module = std::static_pointer_cast<robot_module>(all_components.at(i));
	//		one_module->set_current_matrix(_currentM);
	//	}
	//}

}

void repository_machineNode::update_stl_model_without_refresh(CRobotMatrix _currentM)
{
	int num = this->num_components();

	for (int i = 0; i < num; i++)
	{
		if (this->component_n(i)->type_name() == "subPart")
		{
			robot_module_ptr one_module = std::static_pointer_cast<robot_module>(this->component_n(i));
			one_module->set_current_matrix(_currentM);
			//one_module->update_module();//多线程测试
		}
		else if (this->component_n(i)->type_name() == "nodePart")
		{
			PTR_repository_machineNode thisNode = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
			thisNode->update_stl_model_without_refresh(_currentM);
		}
	}


}


void repository_machineNode::set_InitialState(InfoSetting _sets)
{
	transform_matrix_ptr _local_m = std::make_shared<CRobotMatrix>();
	_local_m->SetRobotMatrix(_sets.trans_from_last);
	set_local_transform(_local_m);

	m_initial_pos = _sets.current_pos;
	m_current_pos = _sets.current_pos;
	m_limit_pos = _sets.limit_pos;
	m_limit_neg = _sets.limit_neg;

	init_tree_nodes();
}

void repository_machineNode::set_InitialName(InfoSetting _sets)
{
	name_ = _sets.model_name;
}

void repository_machineNode::init_tree_nodes()
{
	// 更新自己
	transform_matrix_ptr matrix_ = get_global_transform();
	m_zero_matrix = *matrix_;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	(*_inner_m) = getInitialOffset();
	set_inner_transform(_inner_m);

	transform_matrix_ptr _current_m = get_global_transform_end();
	//CRobotMatrix  moff = getInitialOffset();
	//m_initial_matrix = m_zero_matrix * moff;
	//m_current_matrix = m_initial_matrix;

	m_initial_matrix = *_current_m;
	m_current_matrix = *_current_m;

	// 显示当前坐标系
	frame_simu.set_matrix(m_current_matrix);
	frame_simu.update();

	// 更新子节点
	int num = this->num_components();
	for (int i = 0; i < num; i++)
	{
		if (this->component_n(i)->type_name() == "nodePart")
		{
			PTR_repository_machineNode one_node = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
			one_node->init_tree_nodes();
		}

		if (this->component_n(i)->type_name() == "subPart")
		{
			robot_module_ptr one_module = std::static_pointer_cast<robot_module>(this->component_n(i));
			one_module->set_initial_matrix(m_initial_matrix);
		}
	}
}


void repository_machineNode::showDemonstrator()
{
	demon_tool_ptr->show();
}

void repository_machineNode::setDemonstrator(PTR_FormInterfaceBase _demon_controller)
{
	demon_tool_ptr = _demon_controller;
}

bool repository_machineNode::ifTreeHasABCAxis()
{
	bool res_if = false;

	std::string str = this->get_name();

	if (str == "A" || str == "B" || str == "C")
	{
		return true;
	}
	else
	{
		int num = this->num_components();
		for (int i = 0; i < num; i++)
		{
			res_if = std::static_pointer_cast<repository_machineNode>(this->component_n(i))->ifTreeHasABCAxis();

			if (res_if)
			{
				return true;
			}
		}
	}

	return res_if;
}

bool repository_machineNode::ifTreeHasAxis_A()
{
	bool res_if = false;

	std::string str = this->get_name();

	if (str == "A")
	{
		return true;
	}
	else
	{
		int num = this->num_components();
		for (int i = 0; i < num; i++)
		{
			res_if = std::static_pointer_cast<repository_machineNode>(this->component_n(i))->ifTreeHasAxis_A();

			if (res_if)
			{
				return true;
			}
		}
	}

	return res_if;
}

bool repository_machineNode::ifTreeHasAxis_B()
{
	bool res_if = false;

	std::string str = this->get_name();

	if (str == "B")
	{
		return true;
	}
	else
	{
		int num = this->num_components();
		for (int i = 0; i < num; i++)
		{
			res_if = std::static_pointer_cast<repository_machineNode>(this->component_n(i))->ifTreeHasAxis_B();

			if (res_if)
			{
				return true;
			}
		}
	}

	return res_if;
}

bool repository_machineNode::ifTreeHasAxis_C()
{
	bool res_if = false;

	std::string str = this->get_name();

	if (str == "C")
	{
		return true;
	}
	else
	{
		int num = this->num_components();
		for (int i = 0; i < num; i++)
		{
			res_if = std::static_pointer_cast<repository_machineNode>(this->component_n(i))->ifTreeHasAxis_C();

			if (res_if)
			{
				return true;
			}
		}
	}

	return res_if;
}

int repository_machineNode::num_subNodes()
{
	int res_num = 0;

	int num_base = this->num_components();
	for (int i = 0; i < num_base; i++)
	{
		PTR_robot_component _next_part = std::static_pointer_cast<robot_component>(this->component_n(i));
		if (_next_part->type_name() == "nodePart")
		{
			res_num++;
		}
	}

	return res_num;
}

PTR_repository_machineNode  repository_machineNode::getSubNode(int _id)
{
	PTR_repository_machineNode _res_part;

	int counter = 0;
	int num_base = this->num_components();
	for (int i = 0; i < num_base; i++)
	{
		PTR_robot_component _next_part = std::static_pointer_cast<robot_component>(this->component_n(i));
		if (_next_part->type_name() == "nodePart")
		{
			if (counter == _id)
			{
				_res_part = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
				break;
			}
			else
			{
				counter++;
			}
		}
	}

	return _res_part;
}

std::vector<robot_module_ptr> repository_machineNode::getSubParts()
{
	std::vector<robot_module_ptr> _res_parts;

	int num_base = this->num_components();
	for (int i = 0; i < num_base; i++)
	{
		PTR_robot_component _next_part = std::static_pointer_cast<robot_component>(this->component_n(i));
		if (_next_part->type_name() == "subPart")
		{
			robot_module_ptr _a_part = std::static_pointer_cast<robot_module>(this->component_n(i));
			_res_parts.push_back(_a_part);
		}
	}

	return _res_parts;
}

std::vector<std::string> repository_machineNode::getABCAxis()
{
	std::vector<std::string> res;

	std::string str = this->get_name();

	if (str == "A" || str == "B" || str == "C")
	{
		res.push_back(str);
	}
	//else
	//{
	//	int num = this->num_components();
	//	for (int i = 0; i < num; i++)
	//	{
	//		std::vector<std::string> res_local = std::static_pointer_cast<repository_machineNode>(this->component_n(i))->getABCAxis();

	//		int local_num = res_local.size();
	//		if (local_num > 0)
	//		{
	//			for (int j = 0; j < local_num; j++)
	//			{
	//				res_local.push_back(res_local[j]);
	//			}
	//		}
	//	}
	//}


	int num = this->num_components();
	for (int i = 0; i < num; i++)
	{
		std::vector<std::string> res_local = std::static_pointer_cast<repository_machineNode>(this->component_n(i))->getABCAxis();

		int local_num = res_local.size();
		if (local_num > 0)
		{
			for (int j = 0; j < local_num; j++)
			{
				res.push_back(res_local[j]);
			}
		}
	}


	return res;
}

PTR_repository_machineNode  repository_machineNode::getTreeFirstRotAxis()
{
	PTR_repository_machineNode _res_part = std::make_shared<repository_machineNode>();

	std::string str = this->get_name();
	if (str == "A" || str == "B" || str == "C")
	{
		//robot_component_ptr temp_p = std::shared_ptr<repository_machineNode>(this)->shared_from_this();
		//_res_part = std::static_pointer_cast<repository_machineNode>(temp_p);
		_res_part = std::static_pointer_cast<repository_machineNode>(this->shared_from_this()); //重要：参考shared_from_this
		return _res_part;
	}
	else
	{
		int num_base = this->num_components();
		if (num_base > 0)
		{
			PTR_repository_machineNode _next_part = std::static_pointer_cast<repository_machineNode>(this->component_n(0));
			_res_part = _next_part->getTreeFirstRotAxis();
		}
	}

	return _res_part;
}

PTR_repository_machineNode repository_machineNode::getTreeSecondRotAxis()
{
	PTR_repository_machineNode _res_part = getTreeFirstRotAxis();

	//int num_base = _res_part->num_components();
	int num_base = num_subNodes();
	if (num_base > 0)
	{
		//PTR_repository_machineNode _next_part = std::static_pointer_cast<repository_machineNode>(this->component_n(0));
		PTR_repository_machineNode _next_part = getSubNode(0);

		if (_next_part->ifTreeHasABCAxis())
		{
			_res_part = _next_part->getTreeFirstRotAxis();
		}
		
	}

	return _res_part;
}

bool repository_machineNode::getTreeSecondRotAxis(PTR_repository_machineNode& secPart_)
{
	bool res_if = false;

	PTR_repository_machineNode _first_part = getTreeFirstRotAxis();

	//int num_base = _first_part->num_components();
	//if (num_base > 0)
	//{
	//	PTR_repository_machineNode _next_part = std::static_pointer_cast<repository_machineNode>(_first_part->component_n(0));
	//	if (_next_part->ifTreeHasABCAxis())
	//	{
	//		secPart_ = _next_part->getTreeFirstRotAxis();
	//		res_if = true;
	//	}
	//}

	int num_base = num_subNodes();
	if (num_base > 0)
	{
		//PTR_repository_machineNode _next_part = std::static_pointer_cast<repository_machineNode>(this->component_n(0));
		PTR_repository_machineNode _next_part = getSubNode(0);

		if (_next_part->ifTreeHasABCAxis())
		{
			secPart_ = _next_part->getTreeFirstRotAxis();
		}

	}

	return res_if;
}

PTR_repository_machineNode  repository_machineNode::getTreeEndNode()
{
	PTR_repository_machineNode _res_part = std::make_shared<repository_machineNode>();

	_res_part = std::static_pointer_cast<repository_machineNode>(this->shared_from_this());

	int num_base = num_subNodes();
	if (num_base > 0)
	{
		_res_part = _res_part->getSubNode(0)->getTreeEndNode();
	}
	//for (int i = 0; i < num_base; i++)
	//{
	//	if (_res_part->getSubNode(i)->get_name() == "W")
	//	{
	//		_res_part = _res_part->getSubNode(i);
	//	}
	//	else
	//	{
	//		_res_part = _res_part->getSubNode(i)->getTreeEndNode();
	//	}
	//}

	return _res_part;
}

PTR_repository_machineNode repository_machineNode::getTreeTableEndNode()
{
	PTR_repository_machineNode _res_part = std::make_shared<repository_machineNode>();

	_res_part = std::static_pointer_cast<repository_machineNode>(this->shared_from_this());

	int num_base = num_subNodes();

	for (int i = 0; i < num_base; i++)
	{
		if (_res_part->getSubNode(i)->get_name() == "W")
		{
			_res_part = _res_part->getSubNode(i);
		}
		else
		{
			_res_part = _res_part->getSubNode(i)->getTreeTableEndNode();
		}
	}

	return _res_part;
}

CGeoPoint3D repository_machineNode::getTreeFirstVec()
{
	CGeoPoint3D res;

	PTR_repository_machineNode first_axis = getTreeFirstRotAxis();
	transform_matrix_ptr l_m = first_axis->get_global_transform();
	res = l_m->GetRobotMatrixPos();

	return res;
}

CGeoPoint3D repository_machineNode::getTreeSecondVec()
{
	CGeoPoint3D res;

	PTR_repository_machineNode first_axis = getTreeSecondRotAxis();
	transform_matrix_ptr l_m = first_axis->get_global_transform();
	res = l_m->GetRobotMatrixPos();

	return res;
}

CGeoPoint3D repository_machineNode::getTreeEndVec()
{
	CGeoPoint3D res;

	PTR_repository_machineNode end_axis = getTreeEndNode();
	//transform_matrix_ptr l_m = end_axis->get_global_transform();  // 祁改，为了计算刀柄末端9.24
	transform_matrix_ptr l_m = end_axis->get_global_transform_end();
	res = l_m->GetRobotMatrixPos();

	return res;
}

CGeoPoint3D repository_machineNode::getTreeTableEndVec()
{
	CGeoPoint3D res;

	PTR_repository_machineNode end_axis = getTreeTableEndNode();
	transform_matrix_ptr l_m = end_axis->get_global_transform_end();
	res = l_m->GetRobotMatrixPos();

	return res;
}

QJsonObject repository_machineNode::output_Json()
{
	QJsonObject rootObject;

	// 设置的相对上一个位姿
	transform_matrix_ptr l_m = this->get_local_transform();
	CRobotParaEuler euler = l_m->GetRobotEuler();

	QJsonArray eulerArray;// 定义[]对象
	eulerArray.append(QJsonValue::fromVariant(euler.x_));// 往数组中添加元素
	eulerArray.append(QJsonValue::fromVariant(euler.y_));
	eulerArray.append(QJsonValue::fromVariant(euler.z_));
	eulerArray.append(QJsonValue::fromVariant(euler.rx_));
	eulerArray.append(QJsonValue::fromVariant(euler.ry_));
	eulerArray.append(QJsonValue::fromVariant(euler.rz_));

	// 根节点插入元素
	rootObject.insert("name", QJsonValue::fromVariant(QString::fromUtf8(QByteArray::fromRawData(name_.c_str(), name_.size()))));// 名字 
	rootObject.insert("euler", eulerArray);
	rootObject.insert("initPos", QJsonValue::fromVariant(m_initial_pos));
	rootObject.insert("curtPos", QJsonValue::fromVariant(m_current_pos));
	rootObject.insert("limitPos", QJsonValue::fromVariant(m_limit_pos));
	rootObject.insert("limitNeg", QJsonValue::fromVariant(m_limit_neg));

	// 增加节点
	//int num = this->num_components();
	//for (int i = 0; i < num; i++)
	//{
	//	if (this->component_n(i)->type_name() == "nodePart")
	//	{
	//		PTR_repository_machineNode one_node = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
	//		QJsonObject nodeObject = one_node->output_Json();
	//		rootObject.insert("nodePart", nodeObject);
	//	}

	//	if (this->component_n(i)->type_name() == "subPart")
	//	{
	//		robot_module_ptr one_module = std::static_pointer_cast<robot_module>(this->component_n(i));
	//		QJsonObject nodeObject = one_module->output_Json();
	//		rootObject.insert("subPart", nodeObject);
	//	}
	//}

	QJsonArray nodeArray;
	QJsonArray subpArray;

	int num = this->num_components();
	for (int i = 0; i < num; i++)
	{
		if (this->component_n(i)->type_name() == "nodePart")
		{
			PTR_repository_machineNode one_node = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
			QJsonObject nodeObject = one_node->output_Json();
			nodeArray.append(nodeObject);
		}

		if (this->component_n(i)->type_name() == "subPart")
		{
			robot_module_ptr one_module = std::static_pointer_cast<robot_module>(this->component_n(i));
			QJsonObject nodeObject = one_module->output_Json();
			subpArray.append(nodeObject);
		}
	}

	rootObject.insert("nodeParts", nodeArray);
	rootObject.insert("subpArray", subpArray);

	return rootObject;
}

void repository_machineNode::init_by_Json(QJsonObject& rootObject)
{
	// 名字
	CStringTranslator trans_tool;
	QJsonValue nameValue = rootObject.value("name");
	QString q_name = nameValue.toString();
	name_ = trans_tool.QString_To_stdString(q_name);

	// 欧拉角
	CRobotParaEuler euler;
	QJsonValue eulerValue = rootObject.value("euler");
	if (eulerValue.type() == QJsonValue::Array)
	{
		// 转换为QJsonArray类型
		QJsonArray eulerArray = eulerValue.toArray();
		QJsonValue v_x = eulerArray.at(0);
		QJsonValue v_y = eulerArray.at(1);
		QJsonValue v_z = eulerArray.at(2);
		QJsonValue v_rx = eulerArray.at(3);
		QJsonValue v_ry = eulerArray.at(4);
		QJsonValue v_rz = eulerArray.at(5);
		euler.x_ = v_x.toDouble();
		euler.y_ = v_y.toDouble();
		euler.z_ = v_z.toDouble();
		euler.rx_ = v_rx.toDouble();
		euler.ry_ = v_ry.toDouble();
		euler.rz_ = v_rz.toDouble();
	}
	transform_matrix_ptr local_m = std::make_shared<CRobotMatrix>();
	local_m->SetRobotMatrix(euler);
	this->set_local_transform(local_m);

	// 参数
	QJsonValue initValue = rootObject.value("initPos");
	QJsonValue curtValue = rootObject.value("curtPos");
	QJsonValue lpValue = rootObject.value("limitPos");
	QJsonValue lnValue = rootObject.value("limitNeg");
	m_initial_pos = initValue.toDouble();
	m_current_pos = curtValue.toDouble();
	m_limit_pos = lpValue.toDouble();
	m_limit_neg = lnValue.toDouble();

	// 节点
	QJsonValue nodesValue = rootObject.value("nodeParts");
	if (nodesValue.type() == QJsonValue::Array)
	{
		QJsonArray nodesArray = nodesValue.toArray();
		for (int j = 0; j < nodesArray.count(); j++)
		{
			// 处理一个节点
			QJsonValue oneNodeVal = nodesArray.at(j);
			if (oneNodeVal.type() == QJsonValue::Object)
			{
				QJsonObject oneObject = oneNodeVal.toObject();
				QJsonValue node_name = oneObject.value("name");
				QString q_name = node_name.toString();

				PTR_repository_machineNode r = create_node(q_name);
				this->add_component(r);
				r->init_by_Json(oneObject);
			}
		}
	}

	QJsonValue subpsValue = rootObject.value("subpArray");
	if (subpsValue.type() == QJsonValue::Array)
	{
		QJsonArray subpsArray = subpsValue.toArray();
		for (int j = 0; j < subpsArray.count(); j++)
		{
			// 处理一个节点
			QJsonValue onePartVal = subpsArray.at(j);
			if (onePartVal.type() == QJsonValue::Object)
			{
				QJsonObject oneObject = onePartVal.toObject();
				QJsonValue node_name = oneObject.value("name");
				QString q_name = node_name.toString();

				robot_module_ptr one_module = std::make_shared<robot_module>();
				this->insert_child(0, one_module);
				one_module->init_by_Json(oneObject);
			}
		}
	}

	InfoSetting _input_setting;
	_input_setting.trans_from_last.setValue(euler.x_, euler.y_, euler.z_, euler.rx_, euler.ry_, euler.rz_);
	_input_setting.current_pos = m_current_pos;
	_input_setting.limit_pos = m_limit_pos;
	_input_setting.limit_neg = m_limit_neg;
	set_InitialState(_input_setting);
}

PTR_repository_machineNode repository_machineNode::create_node(QString _name)
{
	PTR_repository_machineNode res;

	if (_name == "A")
	{
		res = std::make_shared<repository_machineNode_A>();
	}
	else if (_name == "B")
	{
		res = std::make_shared<repository_machineNode_B>();
	}
	else if (_name == "C")
	{
		res = std::make_shared<repository_machineNode_C>();
	}
	else if (_name == "X")
	{
		res = std::make_shared<repository_machineNode_X>();
	}
	else if (_name == "Y")
	{
		res = std::make_shared<repository_machineNode_Y>();
	}
	else if (_name == "Z")
	{
		res = std::make_shared<repository_machineNode_Z>();
	}
	else if (_name == "S")
	{
		res = singleton<repository_machineNode_S>::get_instance();
	}
	else if (_name == "W")
	{
		res = singleton<repository_machineNode_W>::get_instance();
	}

	return res;
}