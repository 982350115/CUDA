#include "stdafx.h"
#include "CRobotKinematics_Interface.h"

CRobotKinematics_Interface::CRobotKinematics_Interface()
{

}

CRobotKinematics_Interface::~CRobotKinematics_Interface()
{

}

CRobotParaJoints CRobotKinematics_Interface::initialDH(CRobotDH _dh)
{
	CRobotParaJoints init_angles;

	return init_angles;
}

void CRobotKinematics_Interface::setBaseMatrix(CRobotMatrix _baseM)
{
	m_Tbase = _baseM;
}

void CRobotKinematics_Interface::setToolMatrix(CRobotMatrix _toolM)
{
	m_Ttool = _toolM;
}

CRobotParaMatrixes CRobotKinematics_Interface::normal_solution(CRobotParaJoints _input_val)
{
	CRobotParaMatrixes res;
	return res;
}

bool CRobotKinematics_Interface::inverse_solution(CRobotMatrix _me, CRobotParaJoints _value_now, CRobotParaJoints& _value_out)
{
	return false;
}