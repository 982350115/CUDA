#include "stdafx.h"
#include "repository_machineNode_W.h"
#include "CAMToolsQiPlugin.h"
#include "BufferSetting.h"

repository_machineNode_W::repository_machineNode_W()
{
	type_name_ = "nodePart";
	name_ = "W";

	workpiece_  = std::make_shared<repository_workpiece>();
	fixture_    = std::make_shared<repository_fixture>();
	//coordFrame_ = std::make_shared<repository_frame>();

	this->add_component(fixture_);
	this->add_component(workpiece_);

	//coordFrame_->add_component(fixture_);

	//connect(this, SIGNAL(signal_updataTree()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdataTree()));
}

repository_machineNode_W::~repository_machineNode_W()
{

}

void repository_machineNode_W::set_Move(InfoPosMachineTool _infos)
{
	// 更新模型
	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;
	
	// 更新轨迹
	//CRobotMatrix global_m = m_current_matrix * get_frame_defPart_in_W();
	polyline_vtk.set_transfer_matrix(m_current_matrix);

	update_stl_model_without_refresh(m_current_matrix);
}

void repository_machineNode_W::fix_fixture(InfoSetting _infos)
{
	transform_matrix_ptr Mptr = std::make_shared<CRobotMatrix>(get_frame_fixture_in_W());
	fixture_->import_stl_model(QString::fromUtf8(_infos.model_path));
	fixture_->set_local_transform(Mptr);

	transform_matrix_ptr _current_m = get_global_transform_end();
	CRobotMatrix f_m = (*_current_m) * get_frame_fixture_in_W();
	update_stl_model(f_m);

	CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
}

void repository_machineNode_W::update_fixture(CRobotMatrix _infos)
{
	transform_matrix_ptr ptr = std::make_shared<CRobotMatrix>(_infos);
	fixture_->set_local_transform(ptr);
	
	CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
	update_stl_model(_infos);
}

void repository_machineNode_W::fix_workpiece(InfoSetting _infos)
{
	transform_matrix_ptr Mptr = std::make_shared<CRobotMatrix>(get_frame_defPart_in_W());
	workpiece_->import_stl_model(QString::fromUtf8(_infos.model_path));
	workpiece_->set_local_transform(Mptr);

	transform_matrix_ptr _current_m = get_global_transform_end();
	CRobotMatrix p_m = (*_current_m) * get_frame_defPart_in_W();
	update_stl_model(p_m);

	CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
}

void repository_machineNode_W::fix_path(std::vector<InfoPosMachineToolBlock_Tool>& _wp_path)
{
	CRobotMatrix T_def_in_M = singleton<BufferSetting>::get_instance()->get_default_Frame();

	path_wp_frame.clear();

	int num_path = _wp_path.size();
	for (int k = 0; k < num_path; k++)
	{
		InfoPosMachineToolBlock_Tool one_toolPath = _wp_path.at(k);

		int num_block = one_toolPath.one_tool_trace.size();
		for (int i = 0; i < num_block; i++)
		{
			InfoPosMachineToolBlock a_block = one_toolPath.one_tool_trace.at(i);

			int num = a_block.one_block.size();
			for (int j = 0; j < num; j++)
			{
				InfoPosMachineTool a_pt = a_block.one_block.at(j);
				
				// 轨迹上的点属于不同的坐标系，将轨迹点都映射到机床坐标系，m_pt是点的坐标系
				CRobotMatrix m_pt = singleton<BufferSetting>::get_instance()->get_frame_by_id(a_pt.G_frame_id);
				a_pt.transPos(m_pt);

				// 将所有点映射到平台坐标系
				a_pt.transPos(get_frame_M_in_W());

				_wp_path.at(k).one_tool_trace.at(i).one_block.at(j) = a_pt;
				path_wp_frame.push_back(a_pt);
			}

			// 如果是圆弧将圆弧的原点起始和终点也进行坐标变换
			if (a_block.Gcode_type == 2)
			{
				CRobotMatrix m_pt = singleton<BufferSetting>::get_instance()->get_frame_by_id(a_block.GCode_info.p_start.G_frame_id);
				_wp_path.at(k).one_tool_trace.at(i).GCode_info.p_start.trans(m_pt);
				_wp_path.at(k).one_tool_trace.at(i).GCode_info.p_start.trans(get_frame_M_in_W());

				_wp_path.at(k).one_tool_trace.at(i).GCode_info.p_end.trans(m_pt);
				_wp_path.at(k).one_tool_trace.at(i).GCode_info.p_end.trans(get_frame_M_in_W());

				_wp_path.at(k).one_tool_trace.at(i).GCode_info.p_center.trans(m_pt);
				_wp_path.at(k).one_tool_trace.at(i).GCode_info.p_center.trans(get_frame_M_in_W());
			}
		}
	}

	// 显示
	vtkRBG _col; _col.R = 0; _col.G = 255; _col.B = 0;
	polyline_actor = polyline_vtk.load_lines(path_wp_frame, _col);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(polyline_actor);
	CRobotMatrix global_m = (*get_global_transform_end());
	polyline_vtk.set_transfer_matrix(global_m);
	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
}

//void repository_machineNode_W::fix_frame(InfoSetting _infos)
//{
//	transform_matrix_ptr m_ptr =  std::make_shared<CRobotMatrix>();
//	m_ptr->SetRobotMatrix(_infos.trans_from_last);
//	coordFrame_->set_local_transform(m_ptr);
//
//	//CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
//
//	update_stl_model_without_refresh(*get_global_transform_end());
//}

//void repository_machineNode_W::fix_frame(CRobotMatrix _info_m)
//{
//	transform_matrix_ptr ptr = std::make_shared<CRobotMatrix>(_info_m);
//	coordFrame_->set_local_transform(ptr);
//	CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
//	update_stl_model_without_refresh(*get_global_transform_end());
//	
//}

//std::shared_ptr<repository_frame> repository_machineNode_W::get_frame()
//{
//	return std::static_pointer_cast<repository_frame>(coordFrame_->shared_from_this());
//}

std::shared_ptr<repository_workpiece> repository_machineNode_W::get_workpiece()
{
	return std::static_pointer_cast<repository_workpiece>(workpiece_->shared_from_this());
}

std::shared_ptr<repository_fixture>	repository_machineNode_W::get_fixture()
{
	return std::static_pointer_cast<repository_fixture>(fixture_->shared_from_this());
}

//CRobotMatrix repository_machineNode_W::get_local_matrix(int _id_M)
//{
//	CRobotMatrix res_m;
//	switch (_id_M)
//	{
//	case 0: // 向机床坐标系下参考点映射
//		res_m = frame_M_in_W;
//		break;
//	case 1: // 向G54映射
//		res_m = frame_G54_in_W;
//		break;
//	case 2: // 向G55映射
//		res_m = frame_G55_in_W;
//		break;
//	case 3: // 向G56映射
//		res_m = frame_G56_in_W;
//		break;
//	case 4: // 向G57映射
//		res_m = frame_G57_in_W;
//		break;
//	case 5: // 向G58映射
//		res_m = frame_G58_in_W;
//		break;
//	case 6: // 向G59映射
//		res_m = frame_G59_in_W;
//		break;
//	default: 
//		res_m = frame_M_in_W;
//		break;
//	}
//	return res_m;
//}

//void repository_machineNode_W::initial_frames()
//{
//	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
//
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	////                                确定夹具位置
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 得到缺省坐标系相对于机床坐标系的矩阵
//	CRobotMatrix T_def_in_M = singleton<BufferSetting>::get_instance()->get_default_Frame();
//	// 得到夹具坐标系相对于缺省坐标系的矩阵
//	CRobotMatrix T_F_in_def = singleton<BufferSetting>::get_instance()->get_frame_fixture_in_default();
//	CRobotMatrix T_F_in_M = T_def_in_M * T_F_in_def;
//	frame_fixture_in_W = _current_m->get_inverse_matrix() * T_F_in_M;
//
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	////                                确定工件位置
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	// 得到夹具坐标系相对于缺省坐标系的矩阵
//	frame_defPart_in_W = _current_m->get_inverse_matrix() * T_def_in_M;
//	
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	////                                确定编程位置
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	
//	// 计算工件坐标系相对于夹具坐标系的位置
//	CRobotMatrix TG54 = singleton<BufferSetting>::get_instance()->get_G54_Frame();
//	CRobotMatrix TG55 = singleton<BufferSetting>::get_instance()->get_G55_Frame();
//	CRobotMatrix TG56 = singleton<BufferSetting>::get_instance()->get_G56_Frame();
//	CRobotMatrix TG57 = singleton<BufferSetting>::get_instance()->get_G57_Frame();
//	CRobotMatrix TG58 = singleton<BufferSetting>::get_instance()->get_G58_Frame();
//	CRobotMatrix TG59 = singleton<BufferSetting>::get_instance()->get_G59_Frame();
//	frame_G54_in_W = _current_m->get_inverse_matrix() * TG54;
//	frame_G55_in_W = _current_m->get_inverse_matrix() * TG55;
//	frame_G56_in_W = _current_m->get_inverse_matrix() * TG56;
//	frame_G57_in_W = _current_m->get_inverse_matrix() * TG57;
//	frame_G58_in_W = _current_m->get_inverse_matrix() * TG58;
//	frame_G59_in_W = _current_m->get_inverse_matrix() * TG59;
//
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	////                                确定编程位置
//	///////////////////////////////////////////////////////////////////////////////////////////////////////
//	frame_M_in_W = _current_m->get_inverse_matrix();
//
//}

QJsonObject repository_machineNode_W::output_Json()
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

	return rootObject;
}

void repository_machineNode_W::init_by_Json(QJsonObject& rootObject)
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

	InfoSetting _input_setting;
	_input_setting.trans_from_last.setValue(euler.x_, euler.y_, euler.z_, euler.rx_, euler.ry_, euler.rz_);
	_input_setting.current_pos = m_current_pos;
	_input_setting.limit_pos = m_limit_pos;
	_input_setting.limit_neg = m_limit_neg;
	set_InitialState(_input_setting);
}

CRobotMatrix repository_machineNode_W::get_frame_fixture_in_W()
{
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	///////////////////////////////////////////////////////////////////////////////////////////////////////
	////                                确定夹具位置
	///////////////////////////////////////////////////////////////////////////////////////////////////////
	// 得到缺省坐标系相对于机床坐标系的矩阵
	CRobotMatrix T_def_in_M = singleton<BufferSetting>::get_instance()->get_default_Frame();
	// 得到夹具坐标系相对于缺省坐标系的矩阵
	CRobotMatrix T_F_in_def = singleton<BufferSetting>::get_instance()->get_frame_fixture_in_default();
	CRobotMatrix T_F_in_M = T_def_in_M * T_F_in_def;
	CRobotMatrix frame_fixture_in_W = _current_m->get_inverse_matrix() * T_F_in_M;

	return frame_fixture_in_W;
}

CRobotMatrix repository_machineNode_W::get_frame_defPart_in_W()
{
	///////////////////////////////////////////////////////////////////////////////////////////////////////
	////                                确定工件位置
	///////////////////////////////////////////////////////////////////////////////////////////////////////

	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	// 得到缺省坐标系相对于机床坐标系的矩阵
	CRobotMatrix T_def_in_M = singleton<BufferSetting>::get_instance()->get_default_Frame();
	// 得到夹具坐标系相对于缺省坐标系的矩阵
	CRobotMatrix frame_defPart_in_W = _current_m->get_inverse_matrix() * T_def_in_M;
	return frame_defPart_in_W;
}

CRobotMatrix repository_machineNode_W::get_frame_M_in_W()
{
	CRobotMatrix frame_M_in_W;

	if (this->get_parent() != nullptr)
	{
		transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
		frame_M_in_W = _current_m->get_inverse_matrix();
	}

	return frame_M_in_W;
}