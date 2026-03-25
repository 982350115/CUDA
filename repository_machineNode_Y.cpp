#include "stdafx.h"
#include "repository_machineNode_Y.h"

repository_machineNode_Y::repository_machineNode_Y()
{
	type_name_ = "nodePart";
	name_ = "Y";
}

repository_machineNode_Y::~repository_machineNode_Y()
{

}

void repository_machineNode_Y::set_Move(InfoPosMachineTool _infos)
{
	double pos_y = _infos.info[1];

	if (pos_y > m_limit_pos)
	{
		//pos_y = m_limit_pos;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过y轴正限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}
	if (pos_y < m_limit_neg)
	{
		//pos_y = m_limit_neg;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过y轴负限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}

	//CRobotMatrix _abs_posM;
	//_abs_posM.SetRobotMatrixPos(0, pos_y, 0);

	//CRobotMatrix m_current_matrix = m_initial_matrix * _abs_posM;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrixPos(0, pos_y, 0);
	set_inner_transform(_inner_m);

	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;

	//update_stl_model(m_current_matrix);
	update_stl_model_without_refresh(m_current_matrix);
}

CRobotMatrix  repository_machineNode_Y::getInitialOffset()
{
	CRobotMatrix res;

	res.SetRobotMatrix( 0, m_initial_pos, 0, 0, 0, 0);

	return res;
}
