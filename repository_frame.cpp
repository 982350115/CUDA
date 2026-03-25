#include "stdafx.h"
#include "defines_icon.h"
#include "repository_frame.h"
#include "command_concrete.h"
#include "CFormFrameSet.h"
#include "CAMToolsQiPlugin.h"

repository_frame::repository_frame()
{
	name_ = "新坐标系";
	type_name_ = "nodePart";
	icon_string_ = FRAME_16_ICON;

	std::shared_ptr<command_frame> c = std::make_shared<command_frame>();
	set_command(c);

	showFrame();
}

repository_frame::~repository_frame()
{
	hideFrame();
}

void repository_frame::destroy()
{
	hideFrame();
}

void repository_frame::on_transform_update()
{
	transform_matrix_ptr father_f = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr l_f = std::make_shared<CRobotMatrix>();
	l_f = this->get_local_transform();

	m_frame_current_matrix = (*father_f)* (*l_f);
	frame_simu_ptr->set_matrix(m_frame_current_matrix);

	this->updateSubSystem();

	//CAMToolsQiPlugin::renderer_ptr_->GetVTKWindow()->Render();
}

void repository_frame::showFrame()
{
	transform_matrix_ptr current_f = std::make_shared<CRobotMatrix>();
	current_f = get_global_transform();
	frame_simu_ptr = std::make_shared<VTK_Coord>();
	frame_simu_ptr->init_frame(*current_f);

	frame_simu_ptr = std::make_shared<VTK_Coord>();
	frame_simu_ptr->init_frame(m_frame_current_matrix);

	//CAMToolsQiPlugin::renderer_ptr_->GetVTKWindow()->Render();
}

void repository_frame::hideFrame()
{
	frame_simu_ptr->del_frame();

	//CAMToolsQiPlugin::renderer_ptr_->GetVTKWindow()->Render();
}

void repository_frame::showDemonstrator()
{
	//frameSet_tool_ptr->show();
	PTR_FormFrameSet frameSet_dlg_ptr = std::make_shared<CFormFrameSet>(nullptr, this);
	interDlg_ptr = frameSet_dlg_ptr;
	interDlg_ptr->show();
}

void repository_frame::showDemonstrator(std::shared_ptr<CFormInterfaceBase> _dlg_ptr)
{
	interDlg_ptr = _dlg_ptr;
	interDlg_ptr->show();
}

void repository_frame::set_frame_matrix(transform_matrix_ptr _m)
{
	transform_matrix_ptr father_f = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr l_f = std::make_shared<CRobotMatrix>();
	(*l_f) = father_f->get_inverse_matrix() * (*_m);
	set_local_transform(l_f);
	m_frame_current_matrix = *_m;
	frame_simu_ptr->set_matrix(m_frame_current_matrix);

	on_transform_update();

	CAMToolsQiPlugin::renderer_ptr_->GetVTKWindow()->Render();
}