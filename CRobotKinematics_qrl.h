#pragma once
#include "camtoolsqilib_global.h"
#include "CRobotKinematics_Interface.h"
#include "CRobotMatrix.h"
#include "CRobotMatrixTransfer.h"
#include "CRobotParaMatrixes.h"
#include "CRobotParaJoints.h"
#include "CMathInverse.h"

class CAMTOOLSQILIB_EXPORT CRobotKinematics_qrl : public CRobotKinematics_Interface
{
public:
	CRobotKinematics_qrl();
	~CRobotKinematics_qrl();

public:
	virtual CRobotParaJoints initialDH(CRobotDH _dh);
	// 设置机械臂基座坐标系
	void set_base_matrix(CRobotMatrix _bm);
	void set_hand_matrix(CRobotMatrix _hm);

	// 正解
	virtual CRobotParaMatrixes normal_solution(CRobotParaJoints _input_val);

	// 逆解
	bool inverse_solution(CRobotMatrix _me, CRobotParaJoints _value_now, CRobotParaJoints& _value_out);

private:
	virtual void initialMatrixes();

private:
	CMathInverse* kiv;
	void GetdT(CRobotMatrix& Taim, CRobotMatrix& Tvir, double D[6]);
	double* GetJacobian6X6(CRobotMatrix& Trans1, CRobotMatrix& Trans2, CRobotMatrix& Trans3, CRobotMatrix& Trans4, CRobotMatrix& Trans5, CRobotMatrix& Trans6, CRobotMatrix& TransE, CRobotMatrix& T1, CRobotMatrix& T2, CRobotMatrix& T3, CRobotMatrix& T4, CRobotMatrix& T5, CRobotMatrix& T6, CRobotMatrix& Te);
	void Multi6X6(double a[36], double b[36], double result[36]);
	void GeneralizedInverseMatrix(double Jacbi[36], double InverseJacbi[36]);
	void MultiJacbi(double JacNi[36], double dx[6], double result[6]);

	int    approachNum_m = 20;
	double acurate_m = 0.01;
	double TJr_m[36] = { 0 };                                        //存放雅克比矩阵
};

typedef std::shared_ptr<CRobotKinematics_qrl> PTR_RobotKinematics_qrl;



