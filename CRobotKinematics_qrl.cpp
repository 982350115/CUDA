#include "stdafx.h"
#include "CRobotKinematics_qrl.h"
#include "CRobotDH_Database.h"

//const double PI = 3.1415926;

CRobotKinematics_qrl::CRobotKinematics_qrl()
{
	kiv = new CMathInverse(6, 6);
}

CRobotKinematics_qrl::~CRobotKinematics_qrl()
{
	delete kiv;
}

CRobotParaJoints CRobotKinematics_qrl::initialDH(CRobotDH _dh)
{
	m_dh_para = _dh;

	CRobotParaJoints res;

	res.set_initial_joint(m_dh_para.DH_Theta);

	initialMatrixes();

	return res;
}

void CRobotKinematics_qrl::initialMatrixes()
{
	m_Tinit.clear();
	m_Ttrans.clear();
	m_Tcurt.clear();

	for (int i = 0; i < 6; i++)
	{
		CRobotMatrixTransfer one_tm(m_dh_para.DH_A[i], m_dh_para.DH_Alf[i], m_dh_para.DH_D[i], 0);
		m_Ttrans.push_back(one_tm);

		CRobotMatrix one_m = one_tm.GetRobotMatrix_by_theta(m_dh_para.DH_Theta[i]);
		m_Tinit.push_back(one_m);
		m_Tcurt.push_back(one_m);
	}
}

void CRobotKinematics_qrl::set_base_matrix(CRobotMatrix _bm)
{
	m_Tbase = _bm;
}

void CRobotKinematics_qrl::set_hand_matrix(CRobotMatrix _hm)
{
	m_Trans_hand = _hm;
}

CRobotParaMatrixes CRobotKinematics_qrl::normal_solution(CRobotParaJoints _input_val)
{
	CRobotParaMatrixes res;

	CRobotMatrix curt_trans_m0 = m_Ttrans[0].GetRobotMatrix_by_theta(_input_val.joint[0]);
	CRobotMatrix curt_trans_m1 = m_Ttrans[1].GetRobotMatrix_by_theta(_input_val.joint[1]);
	CRobotMatrix curt_trans_m2 = m_Ttrans[2].GetRobotMatrix_by_theta(_input_val.joint[2]);
	CRobotMatrix curt_trans_m3 = m_Ttrans[3].GetRobotMatrix_by_theta(_input_val.joint[3]);
	CRobotMatrix curt_trans_m4 = m_Ttrans[4].GetRobotMatrix_by_theta(_input_val.joint[4]);
	CRobotMatrix curt_trans_m5 = m_Ttrans[5].GetRobotMatrix_by_theta(_input_val.joint[5]);

	m_Tcurt[0] = m_Tbase * curt_trans_m0;
	m_Tcurt[1] = m_Tcurt[0] * curt_trans_m1;
	m_Tcurt[2] = m_Tcurt[1] * curt_trans_m2;
	m_Tcurt[3] = m_Tcurt[2] * curt_trans_m3;
	m_Tcurt[4] = m_Tcurt[3] * curt_trans_m4;
	m_Tcurt[5] = m_Tcurt[4] * curt_trans_m5;

	CRobotMatrix end_tool = m_Tcurt[5] * m_Trans_hand;

	for (int i = 0; i < 6; i++)
	{
		res.mat[i] = m_Tcurt[i];
	}

	res.m_base = m_Tbase;
	res.m_hand = end_tool;

	return res;
}

bool CRobotKinematics_qrl::inverse_solution(CRobotMatrix _me, CRobotParaJoints _value_now, CRobotParaJoints& _value_out)
{
	bool res = true;

	CRobotMatrix _Trans_tool;

	_Trans_tool = m_Trans_hand;

	int    calcu_time = 0;                    // 记录是第几次循环
	double calcu_acurate = 10;				  // 记录当前精度
	double dx[6] = { 0 };                     // 由末端3轴线速度和3轴角速度组成的6维列向量
	double dq[6] = { 0 };                     // 一次迭代后的关节角增量
	double InverseJacbi[36] = { 0 };          // 雅克比矩阵的广义逆
	CRobotMatrix Tvir;                        // 当前迭代过程中的虚拟的末端位姿矩阵，初始值是根据当前实际关节角计算的，
	CRobotMatrix Taim = _me;

	for (int i = 0; i < 6; i++)               // 迭代过程中将每次迭代计算出的dq[]与当前虚拟关节角相加后在计算位姿。
	{
		_value_out.joint[i] = _value_now.joint[i];
	}

	while (calcu_acurate > acurate_m)
	{
		// 计算正解
		CRobotMatrix Ttrans1 = m_Ttrans[0].GetRobotMatrix_by_theta(_value_out.joint[0]);
		CRobotMatrix Ttrans2 = m_Ttrans[1].GetRobotMatrix_by_theta(_value_out.joint[1]);
		CRobotMatrix Ttrans3 = m_Ttrans[2].GetRobotMatrix_by_theta(_value_out.joint[2]);
		CRobotMatrix Ttrans4 = m_Ttrans[3].GetRobotMatrix_by_theta(_value_out.joint[3]);
		CRobotMatrix Ttrans5 = m_Ttrans[4].GetRobotMatrix_by_theta(_value_out.joint[4]);
		CRobotMatrix Ttrans6 = m_Ttrans[5].GetRobotMatrix_by_theta(_value_out.joint[5]);

		CRobotMatrix T1 = m_Tbase * Ttrans1;
		CRobotMatrix T2 = T1 * Ttrans2;
		CRobotMatrix T3 = T2 * Ttrans3;
		CRobotMatrix T4 = T3 * Ttrans4;
		CRobotMatrix T5 = T4 * Ttrans5;
		CRobotMatrix T6 = T5 * Ttrans6;
		Tvir = T6 * _Trans_tool;

		GetdT(Taim, Tvir, dx);

		GetJacobian6X6(Ttrans1, Ttrans2, Ttrans3, Ttrans4, Ttrans5, Ttrans6, _Trans_tool, T1, T2, T3, T4, T5, T6, Tvir);

		GeneralizedInverseMatrix(TJr_m, InverseJacbi);

		MultiJacbi(InverseJacbi, dx, dq);

		for (int i = 0; i < 6; i++)
		{
			double dvalue = dq[i] * 180 / PI;
			dq[i] = dvalue;
			_value_out.joint[i] = _value_out.joint[i] + dq[i];

			//限位计算
			if (_value_out.joint[i] < m_dh_para.DH_limit_Min[i])
				_value_out.joint[i] = m_dh_para.DH_limit_Min[i];
			if (_value_out.joint[i] > m_dh_para.DH_limit_Max[i])
				_value_out.joint[i] = m_dh_para.DH_limit_Max[i];

			while (_value_out.joint[i] > 360)
			{
				_value_out.joint[i] = _value_out.joint[i] - 360;
			}

			while (_value_out.joint[i] < -360)
			{
				_value_out.joint[i] = _value_out.joint[i] + 360;
			}
		}

		double temp = 0;
		for (int i = 0; i < 6; i++)
		{
			temp += dq[i] * dq[i];
		}
		calcu_acurate = sqrt(temp);

		calcu_time++;

		if (calcu_time > approachNum_m)
		{
			res = false;
			break;
		}

	}

	return res;
}

//微分运动向量D（6*1）
void CRobotKinematics_qrl::GetdT(CRobotMatrix& Taim, CRobotMatrix& Tvir, double D[6])
{
	double a1 = Taim.GetRobotMatrixPos().xCoord();
	double b1 = Tvir.GetRobotMatrixPos().xCoord();
	double a2 = Taim.GetRobotMatrixPos().yCoord();
	double b2 = Tvir.GetRobotMatrixPos().yCoord();
	double a3 = Taim.GetRobotMatrixPos().zCoord();
	double b3 = Tvir.GetRobotMatrixPos().zCoord();

	D[0] = a1 - b1;
	D[1] = a2 - b2;
	D[2] = a3 - b3;

	double x1 = Tvir.GetRobotMatrixVecX().y() * Taim.GetRobotMatrixVecX().z() - Tvir.GetRobotMatrixVecX().z() * Taim.GetRobotMatrixVecX().y();
	double y1 = Tvir.GetRobotMatrixVecX().z() * Taim.GetRobotMatrixVecX().x() - Tvir.GetRobotMatrixVecX().x() * Taim.GetRobotMatrixVecX().z();
	double z1 = Tvir.GetRobotMatrixVecX().x() * Taim.GetRobotMatrixVecX().y() - Tvir.GetRobotMatrixVecX().y() * Taim.GetRobotMatrixVecX().x();

	double x2 = Tvir.GetRobotMatrixVecY().y() * Taim.GetRobotMatrixVecY().z() - Tvir.GetRobotMatrixVecY().z() * Taim.GetRobotMatrixVecY().y();
	double y2 = Tvir.GetRobotMatrixVecY().z() * Taim.GetRobotMatrixVecY().x() - Tvir.GetRobotMatrixVecY().x() * Taim.GetRobotMatrixVecY().z();
	double z2 = Tvir.GetRobotMatrixVecY().x() * Taim.GetRobotMatrixVecY().y() - Tvir.GetRobotMatrixVecY().y() * Taim.GetRobotMatrixVecY().x();

	double x3 = Tvir.GetRobotMatrixVecZ().y() * Taim.GetRobotMatrixVecZ().z() - Tvir.GetRobotMatrixVecZ().z() * Taim.GetRobotMatrixVecZ().y();
	double y3 = Tvir.GetRobotMatrixVecZ().z() * Taim.GetRobotMatrixVecZ().x() - Tvir.GetRobotMatrixVecZ().x() * Taim.GetRobotMatrixVecZ().z();
	double z3 = Tvir.GetRobotMatrixVecZ().x() * Taim.GetRobotMatrixVecZ().y() - Tvir.GetRobotMatrixVecZ().y() * Taim.GetRobotMatrixVecZ().x();

	D[3] = 0.5 * (x1 + x2 + x3);
	D[4] = 0.5 * (y1 + y2 + y3);
	D[5] = 0.5 * (z1 + z2 + z3);
}

double* CRobotKinematics_qrl::GetJacobian6X6(CRobotMatrix& Trans1, CRobotMatrix& Trans2, CRobotMatrix& Trans3, CRobotMatrix& Trans4, CRobotMatrix& Trans5, CRobotMatrix& Trans6, CRobotMatrix& TransE, CRobotMatrix& T1, CRobotMatrix& T2, CRobotMatrix& T3, CRobotMatrix& T4, CRobotMatrix& T5, CRobotMatrix& T6, CRobotMatrix& Te)
{
	TJr_m[36] = { 0 };
	double  Jr[36] = { 0 };

	CRobotMatrix Ttrans[6] = { TransE, Trans6, Trans5, Trans4, Trans3, Trans2 };
	CRobotMatrix U;
	double* U_array;
	for (int i = 0; i <= 5; i++)
	{
		U = (Ttrans[i]) * U;
		U_array = U.GetRobotMatrix();

		Jr[5 - i] = U_array[4] * U_array[3] - U_array[0] * U_array[7];
		Jr[11 - i] = U_array[5] * U_array[3] - U_array[1] * U_array[7];
		Jr[17 - i] = U_array[6] * U_array[3] - U_array[2] * U_array[7];
		Jr[23 - i] = U_array[8];
		Jr[29 - i] = U_array[9];
		Jr[35 - i] = U_array[10];
	}

	//求J相对于基坐标系值,先求TR
	U = T1 * U;//2012.7.5 祁 完美修改

	double VM[36] = { 0 };
	VM[21] = VM[0] = U.GetRobotMatrixVecX().x();
	VM[27] = VM[6] = U.GetRobotMatrixVecX().y();
	VM[33] = VM[12] = U.GetRobotMatrixVecX().z();
	VM[22] = VM[1] = U.GetRobotMatrixVecY().x();
	VM[28] = VM[7] = U.GetRobotMatrixVecY().y();
	VM[34] = VM[13] = U.GetRobotMatrixVecY().z();
	VM[23] = VM[2] = U.GetRobotMatrixVecZ().x();
	VM[29] = VM[8] = U.GetRobotMatrixVecZ().y();
	VM[35] = VM[14] = U.GetRobotMatrixVecZ().z();

	Multi6X6(VM, Jr, TJr_m);

	return TJr_m;
}

void CRobotKinematics_qrl::Multi6X6(double a[36], double b[36], double result[36])
{
	int i, j, k;
	double temp[6] = { 0 };
	for (i = 0; i < 6; i++) {
		for (k = 0; k < 6; k++)
			temp[k] = 0;
		for (j = 0; j < 6; j++) {          //当前行的每个元素  
			for (k = 0; k < 6; k++) {
				temp[k] += a[i * 6 + j] * b[j * 6 + k];
			}
		}
		for (k = 0; k < 6; k++) {
			result[i * 6 + k] = temp[k];
		}
	}

}

void CRobotKinematics_qrl::GeneralizedInverseMatrix(double Jacbi[36], double InverseJacbi[36])
{
	CMathInverse* kiv = new CMathInverse(6, 6);
	kiv->inputData(Jacbi);
	kiv->a_ginv();
	kiv->outputData(InverseJacbi);//求解雅克比矩阵的逆矩阵
	delete kiv;
}

void CRobotKinematics_qrl::MultiJacbi(double JacNi[36], double dx[6], double result[6])
{
	int i, j;
	double temp[6] = { 0 };
	for (i = 0; i < 6; i++) {
		for (j = 0; j < 6; j++) {          //当前行的每个元素  
			temp[i] += JacNi[i * 6 + j] * dx[j];
		}
		result[i] = temp[i];
	}
}