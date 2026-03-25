#include "stdafx.h"
#include "repository_tool.h"
#include "repository_tools.h"
#include "CAMToolsQiPlugin.h"
#include "CStringTranslator.h"
#include "BufferSetting.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "repository_machineNode_S.h"
#include "CGAL_model_STL.h"  //CGAL临时移除

#include "InfoTool.h"
#include "CDelaunayToolFlat.h"
#include "CDelaunayToolBall.h"
#include "CDelaunayToolCone.h"
#include "CDelaunayToolConeArc.h"
#include "CDelaunayToolRoundNose.h"
#include "CDelaunayToolTShape.h"

repository_tool::repository_tool()
{
	name_ = "刀具";
	type_name_ = "nodePart";
	icon_string_ = TOOL_16_ICON;

	std::shared_ptr<command_tool> c = std::make_shared<command_tool>();
	set_command(c);

	tool_module = std::make_shared<robot_module>();
}
repository_tool::~repository_tool()
{
	//tool_end_frame.del_frame();
}

vtkActor_ptr repository_tool::import_stl_model_without_refresh(QString _pathString)
{
	CStringTranslator trans_tool;
	QString fileName = QFileInfo(_pathString).fileName();

	this->insert_child(0, tool_module);
	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	vtkActor_ptr res_vtkPtr = tool_module->load_robot_module_imp(trans_tool.QString_To_stdString(_pathString), _color);
	tool_module->set_name(trans_tool.QString_To_stdString(fileName));
	tool_mesh = tool_module->getCollisionObject();

	// 导入CGAL模型
	//import_cgal_model( _pathString);
	//cgal_tool->set_model(tool_mesh);

	return res_vtkPtr;
}

void repository_tool::set_Move(InfoPosMachineTool _infos)
{
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr _inner_m = get_inner_transform();
	m_current_matrix = (*_current_m) * (*_inner_m);
	update_stl_model_without_refresh(m_current_matrix);

	CRobotMatrix m_f = m_current_matrix * (*get_local_transform());
	tool_end_frame.set_matrix(m_f);
}

void repository_tool::set_InitialState(InfoSetting _sets)
{
	_sets_part = _sets;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrix(0, 0, (_sets.tool_length - _sets.tool_stretch_length), 0, 0, 0);
	set_inner_transform(_inner_m);

	transform_matrix_ptr _local_m = std::make_shared<CRobotMatrix>();
	_local_m->SetRobotMatrix(0, 0, -1* _sets.tool_length, 0, 0, 0);
	set_local_transform(_local_m);

	_stl_path = _sets.model_path;

	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	m_current_matrix = (*_current_m) * (*_inner_m);
	
	std::thread::id thisThread = std::this_thread::get_id();
	if (singleton<BufferSetting>::get_instance()->main_thread_id == thisThread)
		update_stl_model(m_current_matrix);
	else
		update_stl_model_without_refresh(m_current_matrix);

	// 处理末端小坐标系
	CRobotMatrix m_f = m_current_matrix * (*get_local_transform());
	tool_end_frame.set_arrow_length(100.0);
	tool_end_frame.set_arrow_width(2.0);
	tool_end_frame.init_frame(m_f);

	InfoTool tool_info = _sets_part.getToolInfo();
	create_Delaunay_tool(tool_info);
}

void repository_tool::activate()
{
	singleton<repository_machineNode_S>::get_instance()->fix_tool(_sets_part);
}

void repository_tool::create_tool(InfoSetting _sets_info)
{
	switch (_sets_info.tool_type)
	{
	case cutter_end_milling_flat:
		create_tool_flatEnd(_sets_info);
		break;
	case cutter_end_milling_ball:
		create_tool_ballEnd(_sets_info);
		break;
	case cutter_T_shape:
		create_tool_Tshape(_sets_info);
		break;
	default:
		create_tool_flatEnd(_sets_info);
		break;
	}
}

void repository_tool::create_tool_flatEnd(InfoSetting _sets_info)
{
	c_tool.creatTool_flatEnd(_sets_info.tool_radius, _sets_info.tool_length);
	c_tool.output_stlModel(_sets_info.model_path);

	singleton<repository_tools>::get_instance()->insert_tool(_sets_info);
}

void repository_tool::create_tool_ballEnd(InfoSetting _sets_info)
{
	c_tool.creatTool_ballEnd(_sets_info.tool_radius, _sets_info.tool_length);
	c_tool.output_stlModel(_sets_info.model_path);

	singleton<repository_tools>::get_instance()->insert_tool(_sets_info);
}

void repository_tool::create_tool_Tshape(InfoSetting _sets_info)
{
	_sets_info.tool_radius; 
	_sets_info.tool_length;
	c_tool.creatTool_Tshape(_sets_info.tool_radius, _sets_info.tool_blade_length, _sets_info.tool_radius_neck, _sets_info.tool_length_neck, _sets_info.tool_radius_handle, _sets_info.tool_length - _sets_info.tool_length_neck - _sets_info.tool_blade_length);
	c_tool.output_stlModel(_sets_info.model_path);

	singleton<repository_tools>::get_instance()->insert_tool(_sets_info);
}

std::shared_ptr<CTriDexel> repository_tool::create_tool_dexel()
{
	std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();

	res_dex->creatDexelModel(tool_mesh);

	return res_dex;
}

void repository_tool::create_Delaunay_tool(InfoTool& _info)
{
	switch (_info.tool_type)
	{
	case cutter_end_milling_flat:
		tool_Delaunay = std::make_shared<CDelaunayToolFlat>();
		break;
	case cutter_end_milling_ball:
		tool_Delaunay = std::make_shared<CDelaunayToolBall>();
		break;
	case cutter_drill:
		tool_Delaunay = std::make_shared<CDelaunayToolCone>();
		break;
	case cutter_chamfer:
		tool_Delaunay = std::make_shared<CDelaunayToolCone>();
		break;
	case cutter_round_nose:
		tool_Delaunay = std::make_shared<CDelaunayToolRoundNose>();
		break;
	case cutter_T_shape:
		tool_Delaunay = std::make_shared<CDelaunayToolTShape>();
		break;
	default:
		tool_Delaunay = std::make_shared<CDelaunayToolFlat>();
		break;
	}

	tool_Delaunay->inputToolInfo(_info, 0.1);
}

std::vector<std::shared_ptr<CTriDexel>> repository_tool::create_tool_sweep_dexeles(InfoPosMachineToolBlock& _infos)
{
	std::vector<std::shared_ptr<CTriDexel>> res_all;

	std::vector<CDelaunayMesh> sweep_meshes = tool_Delaunay->outputToolMeshes(_infos);

	int num_mesh = sweep_meshes.size();
	for (int i = 0; i < num_mesh; i++)
	{
		//sweep_meshes.at(i).output_stl_file();
		std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();
		res_dex->creatDexelModel2(sweep_meshes.at(i));
		//res_dex->GPU_creatDexelModel(sweep_meshes.at(i), 0.5);

		res_all.push_back(res_dex);
	}

	return res_all;
}

QJsonObject repository_tool::output_Json()
{
	QJsonObject rootObject;
	return rootObject;
}

//void repository_tool::import_cgal_model(QString _pathString)
//{
//	CStringTranslator trans_tool;
//	cgal_tool->read_stl(trans_tool.QString_To_stdString(_pathString)); //CGAL临时移除
//}

//void repository_tool::import_stl_model(QString _path)
//{
	// Dexel 功能测试
	//////////////////////////////////////////////////////////////////////////

	//CStringTranslator trans_tool;
	//tool_mesh = std::make_shared<CFCLObject>();
	//tool_mesh->loadModel(trans_tool.QString_To_stdString(_path));
	//vtkRBG _color; _color.R = 0.0; _color.G = 0.0; _color.B = 1.0;
	//tool_actor = tool_mesh->getVtkRender(_color);

	////CAMToolsQiPlugin::renderer_ptr_->AddActor(workpiece_actor);

	//dexel_model_p->creatDexelModel(tool_mesh, 1.0);
	//CRobotMatrix test1;
	//test1.SetRobotMatrixPos(10, 0, 0);
	//tool_mesh->transBVHModel_obj(test1);
	//CGeoPoint3D pp = tool_mesh->get_min_point();
	////BufferSetting::get_instance()->setActivePointer_triDexelTool(dexel_model_p);
//}

//std::shared_ptr<CTriDexel> repository_tool::create_tool_sweep_dexel(double _tool_len, InfoPosMachineToolBlock& _infos)
//{
//	std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();
//
//	//CGAL临时移除
//	Mesh sweep_mesh = cgal_tool->sweep_tool(_tool_len, _infos);
//	res_dex->creatDexelModel(sweep_mesh);
//
//	return res_dex;
//}

//std::shared_ptr<CTriDexel> repository_tool::create_tool_sweep_dexel(InfoPosMachineToolBlock& _infos)
//{
//	std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();
//	CDelaunayMesh sweep_mesh = tool_Delaunay->outputToolMesh(_infos);
//	sweep_mesh.output_stl_file();
//	//res_dex->creatDexelModel(sweep_mesh);
//	res_dex->creatDexelModel2(sweep_mesh);
//	return res_dex;
//}

//CGAL临时移除
//vtkActor_ptr repository_tool::create_tool_sweep_dexel(double _tool_len, InfoPosMachineToolBlock& _infos, std::shared_ptr<CTriDexel>& output_dexel)
//{
//	Mesh sweep_mesh = cgal_tool->sweep(_tool_len, _infos);
//	vtkActor_ptr res_actor = output_dexel->creatDexelModel(sweep_mesh);
//	return res_actor;
//}

//vtkActor_ptr repository_tool::create_tool_sweep_dexel(InfoPosMachineToolBlock& _infos, std::shared_ptr<CTriDexel>& output_dexel)
//{
//	//Mesh sweep_mesh = tool_Delaunay.sweep(_tool_len, _infos);
//	//InfoTool temp_info;
//	//temp_info.tool_radius = 5;
//	//temp_info.tool_length = 75;
//	//tool_Delaunay = std::make_shared<CDelaunayToolFlat>();
//	//tool_Delaunay->inputToolInfo(temp_info, 0.5);
//
//	CDelaunayMesh sweep_mesh = tool_Delaunay->outputToolMesh(_infos);
//	
//	//// 记录时间开始
//	//QDateTime startTime = QDateTime::currentDateTime();
//
//	vtkActor_ptr res_actor = output_dexel->creatDexelModel(sweep_mesh);
//
//	//// 记录时间终止
//	//QDateTime endTime = QDateTime::currentDateTime();
//	//// 计算时间差（毫秒）
//	//qint64 intervalTimeMS = startTime.msecsTo(endTime);
//	//// 显示时间
//	//QString time_interval = QString::number(intervalTimeMS);
//	//QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);
//	////sweep_mesh.output_stl_file();
//
//	return res_actor;
//}

