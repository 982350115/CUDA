#include "stdafx.h"
#include "repository_machineNode_C.h"

repository_machineNode_C::repository_machineNode_C()
{
	type_name_ = "nodePart";
	name_ = "C";
}

repository_machineNode_C::~repository_machineNode_C()
{

}

void repository_machineNode_C::set_Move(InfoPosMachineTool _infos)
{
	double pos_c = _infos.info[8];

	if (pos_c > m_limit_pos)
	{
		//pos_c = m_limit_pos;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过C轴正限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}
	if (pos_c < m_limit_neg)
	{
		//pos_c = m_limit_neg;

		InfoWarning oneWarn; //oneWarn.Gcode_ID = _infos.Gcode_id; 
		oneWarn.warn_info = "超过C轴负限位";
		BufferWarning::get_instance()->push_info(oneWarn);
	}

	//CRobotMatrix _abs_posM;
	//_abs_posM.SetRobotMatrix(0, 0, 0, pos_c, 0, 0);
	//CRobotMatrix m_current_matrix = m_initial_matrix * _abs_posM;

	transform_matrix_ptr _inner_m = std::make_shared<CRobotMatrix>();
	_inner_m->SetRobotMatrix(0, 0, 0, 0, 0, pos_c);
	set_inner_transform(_inner_m);

	transform_matrix_ptr _current_m = get_global_transform_end();
	m_current_matrix = *_current_m;

	//update_stl_model(m_current_matrix);
	update_stl_model_without_refresh(m_current_matrix);
}

CRobotMatrix  repository_machineNode_C::getInitialOffset()
{
	CRobotMatrix res;

	res.SetRobotMatrix(0, 0, 0, 0, 0, m_initial_pos);

	return res;
}