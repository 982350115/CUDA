#include "stdafx.h"
#include "repository_machineNode_X.h"

repository_machineNode_X::repository_machineNode_X()
{
	type_name_ = "nodePart";
	name_ = "X";
}

repository_machineNode_X::~repository_machineNode_X()
{

}

void repository_machineNode_X::set_Move(InfoPosMachineTool _infos)
{
	double pos_x = _infos.info[0];

	if (pos_x > m_limit_pos)
	{
		//pos_x = m_limit_pos;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过X轴正限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}
	if (pos_x < m_limit_neg)
	{
		//pos_x = m_limit_neg;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过X轴负限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}

	//CRobotMatrix _abs_posM;
	//_abs_posM.SetRobotMatrixPos(pos_x, 0, 0);
	//CRobotMatrix m_current_matrix = m_initial_matrix * _abs_posM;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrixPos(pos_x, 0, 0);
	set_inner_transform(_inner_m);

	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;

	//update_stl_model(m_current_matrix);
	update_stl_model_without_refresh(m_current_matrix);
}

CRobotMatrix  repository_machineNode_X::getInitialOffset()
{
	CRobotMatrix res;

	res.SetRobotMatrix(m_initial_pos, 0, 0, 0, 0, 0);

	return res;
}