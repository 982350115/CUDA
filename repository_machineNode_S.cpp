#include "stdafx.h"
#include "repository_machineNode_S.h"
#include "CAMToolsQiPlugin.h"

#include "repository_handles.h"
#include "repository_handles_extension.h"
#include "repository_tools.h"

#include "BufferSetting.h"

repository_machineNode_S::repository_machineNode_S()
{
	type_name_ = "nodePart";
	name_ = "S";

	tool_ = std::make_shared<repository_tool>();
	handle_ = std::make_shared<repository_handle>();
	handle_e_ = std::make_shared<repository_handle_extension>();

	this->add_component(handle_);
	handle_->add_component(handle_e_);
	handle_e_->add_component(tool_);

	connect(this, SIGNAL(signal_updataTree()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdataTree()));
	connect(this, SIGNAL(signal_unloadTool()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotRemoveTool()));
	connect(this, SIGNAL(signal_unloadHandle()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotRemoveHandle()));
	connect(this, SIGNAL(signal_unloadHandleE()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotRemoveHandleE()));
	//handle_->hide();

	name_handle_now = " ";
	name_handleE_now = " ";
	name_tool_now = " ";
}

repository_machineNode_S::~repository_machineNode_S()
{

}

void repository_machineNode_S::set_Move(InfoPosMachineTool _infos)
{
	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;

	//update_stl_model(m_current_matrix);
	update_stl_model_without_refresh(m_current_matrix);
}

void repository_machineNode_S::update_tool_sys(InfoSetting _info_toolSys)
{
	// 根据刀柄名称查找刀柄信息

	
	singleton<repository_handles_extension>::get_instance();
	singleton<repository_tools>::get_instance();

	if (_info_toolSys.handle_name != "" && _info_toolSys.handle_name != name_handle_now)
	{
		unload_handle();

		InfoSetting handle_setting = singleton<repository_handles>::get_instance()->get_handle(_info_toolSys.handle_name)->get_info();
		if (handle_setting.model_name != "")
		{
			name_handle_now = handle_setting.model_name;
			handle_->import_stl_model(QString::fromUtf8(handle_setting.model_path));
			handle_->set_InitialState(handle_setting);
		}
	}

	if (_info_toolSys.handle_stretch_name != "" && _info_toolSys.handle_stretch_name != name_handleE_now)
	{
		unload_handle_e();

		InfoSetting handle_setting_e = singleton<repository_handles>::get_instance()->get_handle(_info_toolSys.handle_name)->get_info();
		if (handle_setting_e.model_name != "")
		{
			name_handleE_now = handle_setting_e.model_name;
			handle_e_->import_stl_model(QString::fromUtf8(handle_setting_e.model_path));
			handle_e_->set_InitialState(handle_setting_e);
		}
	}

	if (_info_toolSys.model_name != "" && _info_toolSys.model_name != name_tool_now)
	{
		unload_tool();

		tool_->import_stl_model(QString::fromUtf8(_info_toolSys.model_path));
		tool_->set_InitialState(_info_toolSys);
	}

	CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();

	//emit signal_updataToolDone();
}

void repository_machineNode_S::fix_handle(InfoSetting _info_handle)
{
	if (_info_handle.handle_name != "")
	{
		unload_handle();

		handle_->import_stl_model(QString::fromUtf8(_info_handle.model_path));
		handle_->set_InitialState(_info_handle);

		CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
	}
}

void repository_machineNode_S::fix_handle_e(InfoSetting _info_handle_e)
{
	if (_info_handle_e.handle_stretch_name != "")
	{
		unload_handle_e();

		handle_e_->import_stl_model(QString::fromUtf8(_info_handle_e.model_path));
		handle_e_->set_InitialState(_info_handle_e);

		CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();
	}

}

void repository_machineNode_S::fix_tool(InfoSetting _info_tool)
{
	if (_info_tool.model_name != "")
	{
		unload_tool();

		tool_->import_stl_model(QString::fromUtf8(_info_tool.model_path));
		tool_->set_InitialState(_info_tool);

		CAMToolsQiPlugin::camtools_plugin_ptr_->slotUpdataTree();

		emit signal_updataToolDone();
	}

}

void repository_machineNode_S::unload_handle()
{
	handle_->unload_stl_model_raw();
	emit signal_unloadHandle();
}

void repository_machineNode_S::unload_handle_e()
{
	handle_e_->unload_stl_model_raw();
	emit signal_unloadHandleE();
}

void repository_machineNode_S::unload_tool()
{
	tool_->unload_stl_model_raw();
	emit signal_unloadTool();
}

QJsonObject repository_machineNode_S::output_Json()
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

void repository_machineNode_S::init_by_Json(QJsonObject& rootObject)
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

void repository_machineNode_S::update_tool_sys_raw(InfoSetting _info_toolSys)
{
	if (_info_toolSys.handle_name != "" && _info_toolSys.handle_name != name_handle_now)
	{
		unload_handle();

		QThread::msleep(100);

		InfoSetting handle_setting = singleton<repository_handles>::get_instance()->get_handle(_info_toolSys.handle_name)->get_info();
		if (handle_setting.model_name != "")
		{
			name_handle_now = handle_setting.model_name;
			vtkActor_ptr handle_vtkptr = handle_->import_stl_model_without_refresh(QString::fromUtf8(handle_setting.model_path));
			handle_->set_InitialState(handle_setting);

			singleton<repository_machineNode_S_Buffer>::get_instance()->setCurrentActorHandle(handle_vtkptr);
		}
	}


	if (_info_toolSys.handle_stretch_name != "" && _info_toolSys.handle_stretch_name != name_handleE_now)
	{
		unload_handle_e();

		QThread::msleep(100);

		InfoSetting handle_setting_e = singleton<repository_handles>::get_instance()->get_handle(_info_toolSys.handle_name)->get_info();
		if (handle_setting_e.model_name != "")
		{
			name_handleE_now = handle_setting_e.model_name;
			vtkActor_ptr handleE_vtkptr = handle_e_->import_stl_model_without_refresh(QString::fromUtf8(handle_setting_e.model_path));
			handle_e_->set_InitialState(handle_setting_e);

			singleton<repository_machineNode_S_Buffer>::get_instance()->setCurrentActorHandleE(handleE_vtkptr);
		}
	}

	if (_info_toolSys.model_name != "" && _info_toolSys.model_name != name_tool_now)
	{
		unload_tool();

		QThread::msleep(100);

		vtkActor_ptr tool_vtkptr = tool_->import_stl_model_without_refresh(QString::fromUtf8(_info_toolSys.model_path));
		tool_->set_InitialState(_info_toolSys);

		singleton<repository_machineNode_S_Buffer>::get_instance()->setCurrentActorTool(tool_vtkptr);
	}

	m_total_length = calcu_total_length();
}

void repository_machineNode_S::unload_tool_sys_raw()
{
	unload_handle();
	unload_handle_e();
	unload_tool();
}

void repository_machineNode_S::set_Move_by_clp(InfoPosMachineTool _infos)
{
	double a = 180 / PI * atan2(regularZeroAndOne(-1 * _infos.info[4]), regularZeroAndOne(_infos.info[5]));
	double b = 180 / PI * asin(regularZeroAndOne(_infos.info[3]));
	double c = 180 / PI * 0;

	double x = _infos.info[0];
	double y = _infos.info[1];
	double z = _infos.info[2];

	double len = calcu_total_length();
	CRobotMatrix _add_matrix;
	_add_matrix.SetRobotMatrixPos(0, 0, len);

	CRobotMatrix _current_matrix;
	_current_matrix.SetRobotMatrix(x, y, z, a, b, c);
	_current_matrix = _current_matrix * _add_matrix;

	set_local_transform(std::make_shared<CRobotMatrix>(_current_matrix));
	handle_->set_Move(_infos);
	handle_e_->set_Move(_infos);
	tool_->set_Move(_infos);
	
	
}

double repository_machineNode_S::calcu_total_length()
{
	InfoSetting _sets_handle = handle_->get_info(); //._sets.handle_length - _sets.handle_stretch_length;
	InfoSetting _sets_extend = handle_e_->get_info();
	InfoSetting _sets_tool   = tool_->get_info();

	double _len_handle = _sets_handle.handle_stretch_length;
	double _len_extend =  _sets_extend.handle_stretch_length;
	double _len_tool   = _sets_tool.tool_stretch_length;

	m_total_length = _len_handle + _len_extend + _len_tool;

	return m_total_length;
}

double repository_machineNode_S::get_tool_length()
{
	InfoSetting _sets_tool = tool_->get_info();

	double _len_tool = _sets_tool.tool_length;

	return m_total_length;
}

double repository_machineNode_S::regularZeroAndOne(double _val)
{
	double res_val = _val;

	abs(_val) < 0.001 ? res_val = 0 : _val;

	if (_val > 1)
		res_val = 1;
	else if (_val < -1)
		res_val = -1;

	return res_val;
}


std::vector<std::shared_ptr<CTriDexel>> repository_machineNode_S::create_tool_dexeles(InfoPosMachineToolBlock& _infos)
{
	std::vector<std::shared_ptr<CTriDexel>> res_dexel = tool_->create_tool_sweep_dexeles(_infos);
	return res_dexel;
}

std::shared_ptr<CTriDexel> repository_machineNode_S::create_tool_dexel(InfoPosMachineToolBlock& _infos)
{
	std::shared_ptr<CTriDexel> res_dexel;
	std::vector<std::shared_ptr<CTriDexel>> dexels_ = tool_->create_tool_sweep_dexeles(_infos);
	int num = dexels_.size();
	if (num > 0)
	{
		res_dexel = dexels_[0];
		for (int i = 1; i < num; i++)
		{
			res_dexel->addAnotherTriDexel(dexels_[i]);
		}
	}

	return res_dexel;
}


//////////////////////////////////////////////////////////////////////////////////////////////////
////                          repository_machineNode_S_Buffer
//////////////////////////////////////////////////////////////////////////////////////////////////

std::shared_ptr<repository_machineNode_S_Buffer> repository_machineNode_S_Buffer::uniqueInstance;
std::mutex s_buffer_mutex;

repository_machineNode_S_Buffer::repository_machineNode_S_Buffer()
{

}

repository_machineNode_S_Buffer::~repository_machineNode_S_Buffer()
{

}

std::shared_ptr<repository_machineNode_S_Buffer> repository_machineNode_S_Buffer::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		s_buffer_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<repository_machineNode_S_Buffer> p(new repository_machineNode_S_Buffer);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		s_buffer_mutex.unlock();
	}

	return uniqueInstance;
}

void repository_machineNode_S_Buffer::initial()
{
	current_actor_tool = vtkSmartPointer<vtkActor>::New();
	current_actor_handle = vtkSmartPointer<vtkActor>::New();
	current_actor_handleE = vtkSmartPointer<vtkActor>::New();
}

void repository_machineNode_S_Buffer::setCurrentActorTool(vtkActor_ptr _actor)
{
	current_actor_tool = _actor;
}

void repository_machineNode_S_Buffer::setCurrentActorHandle(vtkActor_ptr _actor)
{
	current_actor_handle = _actor;
}

void repository_machineNode_S_Buffer::setCurrentActorHandleE(vtkActor_ptr _actor)
{
	current_actor_handleE = _actor;
}

vtkActor_ptr repository_machineNode_S_Buffer::getCurrentActorTool()
{
	return current_actor_tool;
}

vtkActor_ptr repository_machineNode_S_Buffer::getCurrentActorHandle()
{
	return current_actor_handle;
}

vtkActor_ptr repository_machineNode_S_Buffer::getCurrentActorHandleE()
{
	return current_actor_handleE;
}


//std::shared_ptr<CTriDexel> repository_machineNode_S::create_tool_dexel()
//{
//	//std::shared_ptr<CTriDexel> res_dexel = std::make_shared<CTriDexel>();
//
//	std::shared_ptr<CTriDexel> res_dexel = tool_->create_tool_dexel();
//
//	return res_dexel;
//}

//std::shared_ptr<CTriDexel> repository_machineNode_S::create_tool_dexel(std::vector<InfoPosMachineTool>& _infos)
//{
//	double len = abs(get_tool_length());
//
//	std::shared_ptr<CTriDexel> res_dexel = tool_->create_tool_sweep_dexel(len, _infos);
//
//	return res_dexel;
//}

//std::shared_ptr<CTriDexel> repository_machineNode_S::create_tool_dexel(InfoPosMachineToolBlock& _infos)
//{
//	//double len = 75;//abs(get_tool_length());
//	//std::shared_ptr<CTriDexel> res_dexel = tool_->create_tool_sweep_dexel(len, _infos);
//
//	std::shared_ptr<CTriDexel> res_dexel = tool_->create_tool_sweep_dexel(_infos);
//	return res_dexel;
//}