#include "stdafx.h"
#include "repository_fixture.h"
#include "repository_fixtures.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "repository_machineNode_W.h"

repository_fixture::repository_fixture()
{
	type_name_ = "nodePart";
	name_ = "夹具";
	icon_string_ = MODEL_16_ICON;

	std::shared_ptr<command_fixture> c = std::make_shared<command_fixture>();
	set_command(c);
}

repository_fixture::~repository_fixture()
{

}

void repository_fixture::set_Move(InfoPosMachineTool _infos)
{
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	transform_matrix_ptr _local_m = get_local_transform();
	m_current_matrix = (*_current_m) * (*_local_m);

	update_stl_model_without_refresh(m_current_matrix);
}

void repository_fixture::set_InitialState(InfoSetting _sets)
{
	_sets_part = _sets;

	CRobotParaEuler para_inner_ = _sets.trans_from_inner;
	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrix(para_inner_);
	set_inner_transform(_inner_m);

	CRobotParaEuler para_local_ = _sets.trans_from_last;
	transform_matrix_ptr _local_m = std::make_shared<CRobotMatrix>();
	_local_m->SetRobotMatrix(para_local_);
	set_local_transform(_local_m);

	//_stl_path = _sets.model_path;

	// 更新显示
	transform_matrix_ptr _current_m = this->get_parent()->get_global_transform_end();
	m_current_matrix = (*_current_m) * (*_local_m);

	update_stl_model(m_current_matrix);
}

void repository_fixture::activate()
{
	singleton<repository_machineNode_W>::get_instance()->fix_fixture(_sets_part);
}