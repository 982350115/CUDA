#include "stdafx.h"
#include "repository_workpiece.h"
#include "CAMToolsQiPlugin.h"
#include "CStringTranslator.h"
#include "BufferSetting.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "VTK_Lines.h"

repository_workpiece::repository_workpiece()
{
	type_name_ = "nodePart";
	name_ = "工件";

	icon_string_ = MODEL_16_ICON;
	std::shared_ptr<command_workpiece> c = std::make_shared<command_workpiece>();
	set_command(c);

	dexel_model_p = std::make_shared<CTriDexel>();
	
}
repository_workpiece::~repository_workpiece()
{

}

void repository_workpiece::set_Move(InfoPosMachineTool _infos)
{
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr _local_m = get_local_transform();
	m_current_matrix = (*_current_m) * (*_local_m);
	update_stl_model_without_refresh(m_current_matrix);

	//CRobotMatrix global_m = get_wp_frame_in_global();
	//polyline_vtk.set_transfer_matrix(global_m);
}

void repository_workpiece::set_wp_frame(CRobotMatrix& _wp_frame)//输入工件局部坐标系相对于工件坐标系
{
	local_wp_frame = _wp_frame;
	get_wp_frame_in_global();
}

CRobotMatrix repository_workpiece::get_wp_frame()
{
	return local_wp_frame;
}

CRobotMatrix repository_workpiece::get_wp_frame_in_global()
{
	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;
	current_wp_frame_in_global = m_current_matrix * local_wp_frame;
	return m_current_matrix;
}

void repository_workpiece::set_wp_path(std::vector<InfoPosMachineToolBlock_Tool>& _wp_path)
{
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
				path_wp_frame.push_back(a_block.one_block.at(j));
			}
		}
	}

	//
	vtkRBG _col; _col.R = 0; _col.G = 255; _col.B = 0;
	
	path_actor = polyline_vtk.load_lines(path_wp_frame, _col);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(path_actor);

	CRobotMatrix global_m = get_wp_frame_in_global();

	polyline_vtk.set_transfer_matrix(global_m);

	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
}

std::vector<InfoPosMachineTool> repository_workpiece::get_wp_path()
{
	return path_wp_frame;
}

//void repository_workpiece::import_stl_model(QString _path)
//{
//	CStringTranslator trans_tool;
//	workpice_mesh = std::make_shared<CFCLObject>();
//	workpice_mesh->loadModel(trans_tool.QString_To_stdString(_path));
//	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
//	workpiece_actor = workpice_mesh->getVtkRender(_color);
//	CAMToolsQiPlugin::renderer_ptr_->AddActor(workpiece_actor);
//
//	dexel_model_p->creatDexelModel(workpice_mesh, 1.0);
//	BufferSetting::get_instance()->setActivePointer_triDexelWorkpiece(dexel_model_p);
//}

void repository_workpiece::import_stl_model(QString _path)
{
	CStringTranslator trans_tool;
	workpice_mesh = std::make_shared<CFCLObject>();
	std::string str = trans_tool.QString_To_stdString(_path);
	workpice_mesh->loadModel(str);
	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	workpiece_actor = workpice_mesh->getVtkRender(_color);
	dexel_model_p->creatDexelModel(workpice_mesh);
	BufferSetting::get_instance()->setActivePointer_triDexelWorkpiece(dexel_model_p);
}

std::shared_ptr<CTriDexel> repository_workpiece::getDexel()
{
	return dexel_model_p;
}

void repository_workpiece::set_InitialState(InfoSetting _sets)
{
	CRobotParaEuler para_inner_ = _sets.trans_from_inner;
	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrix(para_inner_);
	set_inner_transform(_inner_m);

	CRobotParaEuler para_local_ = _sets.trans_from_last;
	transform_matrix_ptr _local_m = std::make_shared<CRobotMatrix>();
	_local_m->SetRobotMatrix(para_local_);
	set_local_transform(_local_m);

	// 更新显示
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	m_current_matrix = (*_current_m) * (*_local_m);

	update_stl_model(m_current_matrix);
}

