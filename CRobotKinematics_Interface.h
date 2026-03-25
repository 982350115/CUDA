#pragma once
#include "camtoolsqilib_global.h"
#include "CRobotDH.h"
#include "CRobotMatrix.h"
#include "CRobotMatrixTransfer.h"
#include "CRobotParaJoints.h"
#include "CRobotDH.h"
#include "CRobotParaMatrixes.h"

class CAMTOOLSQILIB_EXPORT CRobotKinematics_Interface
{
public:
	CRobotKinematics_Interface();
	~CRobotKinematics_Interface();

public:
	virtual CRobotParaJoints   initialDH(CRobotDH _dh);
	virtual void setBaseMatrix(CRobotMatrix _baseM);
	virtual void setToolMatrix(CRobotMatrix _toolM);
	virtual CRobotParaMatrixes normal_solution(CRobotParaJoints _input_val);
	virtual bool inverse_solution(CRobotMatrix _me, CRobotParaJoints _value_now, CRobotParaJoints& _value_out);

protected:
	CRobotDH     m_dh_para;
	CRobotMatrix m_Tbase;               // 基坐标系
	CRobotMatrix m_Ttool;               // 基坐标系
	CRobotMatrix m_Trans_hand;          // 工具1相对于末端坐标系的矩阵变换

	std::vector<CRobotMatrixTransfer> m_Ttrans;
	std::vector<CRobotMatrix>         m_Tinit;
	std::vector<CRobotMatrix>         m_Tcurt;
};

typedef std::shared_ptr<CRobotKinematics_Interface> PTR_RobotKinematics_Interface;
