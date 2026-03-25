#include "stdafx.h"
#include "repository_machineNode_A.h"

repository_machineNode_A::repository_machineNode_A()
{
	type_name_ = "nodePart";
	name_ = "A";
}

repository_machineNode_A::~repository_machineNode_A()
{

}

void repository_machineNode_A::set_Move(InfoPosMachineTool _infos)
{
	double pos_a = _infos.info[6];

	if (pos_a > m_limit_pos)
	{
		//pos_a = m_limit_pos;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过A轴正限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}
	if (pos_a < m_limit_neg)
	{
		//pos_a = m_limit_neg;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过A轴负限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}

	//CRobotMatrix _abs_posM;
	//_abs_posM.SetRobotMatrix(0, 0, 0, 0, 0, pos_a);
	//CRobotMatrix m_current_matrix = m_initial_matrix * _abs_posM;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrix(0, 0, 0, pos_a, 0, 0);
	set_inner_transform(_inner_m);

	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;

	//update_stl_model(m_current_matrix);
	update_stl_model_without_refresh(m_current_matrix);
}


CRobotMatrix repository_machineNode_A::getInitialOffset()
{
	CRobotMatrix res;

	res.SetRobotMatrix(0, 0, 0, m_initial_pos, 0, 0);

	return res;
}