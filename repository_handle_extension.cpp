#include "stdafx.h"
#include "repository_handle_extension.h"
#include "repository_handles_extension.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "repository_machineNode_S.h"
#include "BufferSetting.h"

repository_handle_extension::repository_handle_extension()
{
	name_ = "加长杆";
	type_name_ = "nodePart";
	icon_string_ = TOOL_16_ICON;

	std::shared_ptr<command_handle_extension> c = std::make_shared<command_handle_extension>();
	set_command(c);
}

repository_handle_extension::~repository_handle_extension()
{

}

void repository_handle_extension::set_Move(InfoPosMachineTool _infos)
{
	//transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	//_inner_m->SetRobotMatrix(0, 0, 0, pos_a, 0, 0);
	//set_inner_transform(_inner_m);

	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr _inner_m = get_inner_transform();
	m_current_matrix = (*_current_m) * (*_inner_m);
	//update_stl_model(m_current_matrix);
	update_stl_model_without_refresh(m_current_matrix);
}


void repository_handle_extension::set_InitialState(InfoSetting _sets)
{
	_sets_part = _sets;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrix(0, 0, (_sets.handle_length - _sets.handle_stretch_length), 0, 0, 0);
	set_inner_transform(_inner_m);

	transform_matrix_ptr _local_m = std::make_shared<CRobotMatrix>();
	_local_m->SetRobotMatrix(0, 0, -1* _sets.handle_length, 0, 0, 0);
	set_local_transform(_local_m);

	_stl_path = _sets.model_path;

	// 更新显示
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	m_current_matrix = (*_current_m) * (*_inner_m);

	std::thread::id thisThread = std::this_thread::get_id();
	if (singleton<BufferSetting>::get_instance()->main_thread_id == thisThread)
		update_stl_model(m_current_matrix);
	else
		update_stl_model_without_refresh(m_current_matrix);
}

void repository_handle_extension::activate()
{
	//PTR_repository_handle_e this_ptr = std::static_pointer_cast<repository_handle_extension>(this->shared_from_this());
	singleton<repository_machineNode_S>::get_instance()->fix_handle_e(_sets_part);
}

QJsonObject repository_handle_extension::output_Json()
{
	QJsonObject rootObject;
	return rootObject;
}


//QJsonObject repository_handle_extension::output_Json()
//{
//	QJsonObject rootObject;
//
//	// 设置的相对上一个位姿
//	QJsonArray trans_from_last_eulerArray;// 定义[]对象
//	trans_from_last_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_last.x_));// 往数组中添加元素
//	trans_from_last_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_last.y_));
//	trans_from_last_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_last.z_));
//	trans_from_last_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_last.rx_));
//	trans_from_last_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_last.ry_));
//	trans_from_last_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_last.rz_));
//
//	QJsonArray trans_from_inner_eulerArray;// 定义[]对象
//	trans_from_inner_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_inner.x_));// 往数组中添加元素
//	trans_from_inner_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_inner.y_));
//	trans_from_inner_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_inner.z_));
//	trans_from_inner_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_inner.rx_));
//	trans_from_inner_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_inner.ry_));
//	trans_from_inner_eulerArray.append(QJsonValue::fromVariant(_sets_part.trans_from_inner.rz_));
//
//	// 根节点插入元素
//	rootObject.insert("name", QJsonValue::fromVariant(QString::fromUtf8(QByteArray::fromRawData(name_.c_str(), name_.size()))));// 名字 
//	rootObject.insert("trans_from_last_eulerArray", trans_from_last_eulerArray);
//	rootObject.insert("trans_from_inner_eulerArray", trans_from_inner_eulerArray);
//	rootObject.insert("curtPos", QJsonValue::fromVariant(_sets_part.current_pos));
//	rootObject.insert("limitPos", QJsonValue::fromVariant(_sets_part.limit_pos));
//	rootObject.insert("limitNeg", QJsonValue::fromVariant(_sets_part.limit_neg));
//
//	rootObject.insert("handleLength", QJsonValue::fromVariant(_sets_part.handle_length));
//	rootObject.insert("handleStretchLength", QJsonValue::fromVariant(_sets_part.handle_stretch_length));
//
//	rootObject.insert("modelName", QJsonValue::fromVariant(QString::fromUtf8(_sets_part.model_name)));
//	rootObject.insert("modelPath", QJsonValue::fromVariant(QString::fromUtf8(_sets_part.model_path)));
//
//	rootObject.insert("toolLength", QJsonValue::fromVariant(_sets_part.tool_length));
//	rootObject.insert("toolRadius", QJsonValue::fromVariant(_sets_part.tool_radius));
//	rootObject.insert("toolStretchLength", QJsonValue::fromVariant(_sets_part.tool_stretch_length));
//
//	rootObject.insert("toolType", QJsonValue::fromVariant(_sets_part.type));
//
//	rootObject.insert("colorR", QJsonValue::fromVariant(_sets_part.color.R));
//	rootObject.insert("colorG", QJsonValue::fromVariant(_sets_part.color.G));
//	rootObject.insert("colorB", QJsonValue::fromVariant(_sets_part.color.B));
//
//	// 增加子节点
//	QJsonArray nodeArray;
//	QJsonArray subpArray;
//
//	int num = this->num_components();
//	for (int i = 0; i < num; i++)
//	{
//		if (this->component_n(i)->type_name() == "nodePart")
//		{
//			PTR_repository_machineNode one_node = std::static_pointer_cast<repository_machineNode>(this->component_n(i));
//			QJsonObject nodeObject = one_node->output_Json();
//			nodeArray.append(nodeObject);
//		}
//
//		if (this->component_n(i)->type_name() == "subPart")
//		{
//			robot_module_ptr one_module = std::static_pointer_cast<robot_module>(this->component_n(i));
//			QJsonObject nodeObject = one_module->output_Json();
//			subpArray.append(nodeObject);
//		}
//	}
//
//	rootObject.insert("nodeParts", nodeArray);
//	rootObject.insert("subpArray", subpArray);
//
//	return rootObject;
//}
//
//void repository_handle_extension::init_by_Json(QJsonObject& rootObject)
//{
//	// 名字
//	CStringTranslator trans_tool;
//	QJsonValue nameValue = rootObject.value("name");
//	QString q_name = nameValue.toString();
//	name_ = trans_tool.QString_To_stdString(q_name);
//
//	InfoSetting _input_setting;
//	// 欧拉角
//	CRobotParaEuler last_euler;
//	QJsonValue trans_from_last_eulerValue = rootObject.value("trans_from_last_eulerArray");
//	if (trans_from_last_eulerValue.type() == QJsonValue::Array)
//	{
//		// 转换为QJsonArray类型
//		QJsonArray trans_from_last_eulerArray = trans_from_last_eulerValue.toArray();
//		QJsonValue v_x = trans_from_last_eulerArray.at(0);
//		QJsonValue v_y = trans_from_last_eulerArray.at(1);
//		QJsonValue v_z = trans_from_last_eulerArray.at(2);
//		QJsonValue v_rx = trans_from_last_eulerArray.at(3);
//		QJsonValue v_ry = trans_from_last_eulerArray.at(4);
//		QJsonValue v_rz = trans_from_last_eulerArray.at(5);
//		last_euler.x_ = v_x.toDouble();
//		last_euler.y_ = v_y.toDouble();
//		last_euler.z_ = v_z.toDouble();
//		last_euler.rx_ = v_rx.toDouble();
//		last_euler.ry_ = v_ry.toDouble();
//		last_euler.rz_ = v_rz.toDouble();
//	}
//	_input_setting.trans_from_last = last_euler;
//	//transform_matrix_ptr local_m = std::make_shared<CRobotMatrix>();
//	//local_m->SetRobotMatrix(last_euler);
//	//this->set_local_transform(local_m);
//
//	CRobotParaEuler inner_euler;
//	QJsonValue trans_from_inner_eulerValue = rootObject.value("trans_from_inner_eulerArray");
//	if (trans_from_inner_eulerValue.type() == QJsonValue::Array)
//	{
//		// 转换为QJsonArray类型
//		QJsonArray trans_from_inner_eulerArray = trans_from_inner_eulerValue.toArray();
//		QJsonValue v_x = trans_from_inner_eulerArray.at(0);
//		QJsonValue v_y = trans_from_inner_eulerArray.at(1);
//		QJsonValue v_z = trans_from_inner_eulerArray.at(2);
//		QJsonValue v_rx = trans_from_inner_eulerArray.at(3);
//		QJsonValue v_ry = trans_from_inner_eulerArray.at(4);
//		QJsonValue v_rz = trans_from_inner_eulerArray.at(5);
//		inner_euler.x_ = v_x.toDouble();
//		inner_euler.y_ = v_y.toDouble();
//		inner_euler.z_ = v_z.toDouble();
//		inner_euler.rx_ = v_rx.toDouble();
//		inner_euler.ry_ = v_ry.toDouble();
//		inner_euler.rz_ = v_rz.toDouble();
//	}
//	_input_setting.trans_from_inner = inner_euler;
//	//transform_matrix_ptr inner_m = std::make_shared<CRobotMatrix>();
//	//inner_m->SetRobotMatrix(inner_euler);
//	//this->set_inner_transform(inner_m);
//
//	// 参数
//	QJsonValue handleLengthValue = rootObject.value("handleLength");
//	QJsonValue handleStretchLengthValue = rootObject.value("handleStretchLength");
//	QJsonValue modelNameValue = rootObject.value("modelName");
//	QJsonValue modelPathValue = rootObject.value("modelPath");
//	QJsonValue toolLengthValue = rootObject.value("toolLength");
//	QJsonValue toolRadiusValue = rootObject.value("toolRadius");
//	QJsonValue toolStretchLengthValue = rootObject.value("toolStretchLength");
//	QJsonValue toolTypeValue = rootObject.value("toolType");
//	QJsonValue colorRValue = rootObject.value("colorR");
//	QJsonValue colorGValue = rootObject.value("colorG");
//	QJsonValue colorBValue = rootObject.value("colorB");
//	_input_setting.handle_length = handleLengthValue.toDouble();
//	_input_setting.handle_stretch_length = handleStretchLengthValue.toDouble();
//	_input_setting.model_name = trans_tool.QString_To_stdString(modelNameValue.toString());
//	_input_setting.model_path = trans_tool.QString_To_stdString(modelPathValue.toString());
//	_input_setting.tool_length = toolLengthValue.toDouble();
//	_input_setting.tool_radius = toolRadiusValue.toDouble();
//	_input_setting.handle_stretch_length = toolStretchLengthValue.toDouble();
//	_input_setting.type = toolTypeValue.toInt();
//	_input_setting.color.R = colorRValue.toDouble();
//	_input_setting.color.G = colorGValue.toDouble();
//	_input_setting.color.B = colorBValue.toDouble();
//
//	// 节点
//	QJsonValue nodesValue = rootObject.value("nodeParts");
//	if (nodesValue.type() == QJsonValue::Array)
//	{
//		QJsonArray nodesArray = nodesValue.toArray();
//		for (int j = 0; j < nodesArray.count(); j++)
//		{
//			// 处理一个节点
//			QJsonValue oneNodeVal = nodesArray.at(j);
//			if (oneNodeVal.type() == QJsonValue::Object)
//			{
//				QJsonObject oneObject = oneNodeVal.toObject();
//				QJsonValue node_name = oneObject.value("name");
//				QString q_name = node_name.toString();
//
//				PTR_repository_machineNode r = create_node(q_name);
//				this->add_component(r);
//				r->init_by_Json(oneObject);
//			}
//		}
//	}
//
//	QJsonValue subpsValue = rootObject.value("subpArray");
//	if (subpsValue.type() == QJsonValue::Array)
//	{
//		QJsonArray subpsArray = subpsValue.toArray();
//		for (int j = 0; j < subpsArray.count(); j++)
//		{
//			// 处理一个节点
//			QJsonValue onePartVal = subpsArray.at(j);
//			if (onePartVal.type() == QJsonValue::Object)
//			{
//				QJsonObject oneObject = onePartVal.toObject();
//				QJsonValue node_name = oneObject.value("name");
//				QString q_name = node_name.toString();
//
//				robot_module_ptr one_module = std::make_shared<robot_module>();
//				this->insert_child(0, one_module);
//				one_module->init_by_Json(oneObject);
//			}
//		}
//	}
//
//	m_current_pos = _input_setting.current_pos;
//	m_limit_pos = _input_setting.limit_pos;
//	m_limit_neg = _input_setting.limit_neg;
//	set_InitialState(_input_setting);
//}