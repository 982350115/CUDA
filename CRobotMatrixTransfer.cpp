#include "stdafx.h"
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>


#include "CRobotMatrixTransfer.h"

CRobotMatrixTransfer::CRobotMatrixTransfer(void)
	: m_a(0)
	, m_alf(0)
	, m_d(0)
	, m_sinalf(0)
	, m_cosalf(0)
	, m_dsinalf(0)
	, m_dcosalf(0)
	, m_theta(0)
{
	//tempMatrix = new CRobotMatrix();
}

CRobotMatrixTransfer::CRobotMatrixTransfer(double a, double alf, double d, double theta)
{
	m_a = a;
	m_alf = alf;
	m_d = d;
	m_sinalf = sin(alf * 3.14159365 / 180);
	m_cosalf = cos(alf * 3.14159365 / 180);
	m_dsinalf = d * m_sinalf;
	m_dcosalf = d * m_cosalf;
	m_theta = theta;
}

CRobotMatrixTransfer::~CRobotMatrixTransfer(void)
{
	//delete[] tempMatrix;
	//_CrtDumpMemoryLeaks();
}

void CRobotMatrixTransfer::SetRobotTransferMatrix(double a, double alf, double d, double theta)
{
	m_a = a;
	m_alf = alf;
	m_d = d;
	m_sinalf = sin(alf * 3.14159365 / 180);
	m_cosalf = cos(alf * 3.14159365 / 180);
	m_dsinalf = d * m_sinalf;
	m_dcosalf = d * m_cosalf;
	m_theta = theta;
}

double* CRobotMatrixTransfer::GetRobotMatrix4m4_by_theta(double theta)
{
	double sintheta = sin((m_theta + theta) * 3.14159265 / 180);
	double costheta = cos((m_theta + theta) * 3.14159265 / 180);
	M[0] = costheta;
	M[1] = sintheta * (-1);
	M[2] = 0;
	M[3] = m_a;
	M[4] = sintheta * m_cosalf;
	M[5] = costheta * m_cosalf;
	M[6] = m_sinalf * (-1);
	M[7] = m_dsinalf * (-1);
	M[8] = sintheta * m_sinalf;
	M[9] = costheta * m_sinalf;
	M[10] = m_cosalf;
	M[11] = m_dcosalf;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	return M;
}

CRobotMatrix CRobotMatrixTransfer::GetRobotMatrix_by_theta(double theta)
{
	double sintheta = sin((m_theta + theta) * 3.14159265 / 180);
	double costheta = cos((m_theta + theta) * 3.14159265 / 180);
	M[0] = costheta;
	M[1] = sintheta * (-1);
	M[2] = 0;
	M[3] = m_a;
	M[4] = sintheta * m_cosalf;
	M[5] = costheta * m_cosalf;
	M[6] = m_sinalf * (-1);
	M[7] = m_dsinalf * (-1);
	M[8] = sintheta * m_sinalf;
	M[9] = costheta * m_sinalf;
	M[10] = m_cosalf;
	M[11] = m_dcosalf;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	tempMatrix.SetRobotMatrix(M);

	return tempMatrix;
}

double* CRobotMatrixTransfer::GetRobotMatrix4m4_by_a(double a)
{
	double sintheta = sin(m_theta * 3.14159265 / 180);
	double costheta = cos(m_theta * 3.14159265 / 180);
	M[0] = costheta;
	M[1] = sintheta * (-1);
	M[2] = 0;
	M[3] = a;
	M[4] = sintheta * m_cosalf;
	M[5] = costheta * m_cosalf;
	M[6] = m_sinalf * (-1);
	M[7] = m_dsinalf * (-1);
	M[8] = sintheta * m_sinalf;
	M[9] = costheta * m_sinalf;
	M[10] = m_cosalf;
	M[11] = m_dcosalf;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	return M;
}

CRobotMatrix CRobotMatrixTransfer::GetRobotMatrix_by_a(double a)
{
	double sintheta = sin(m_theta * 3.14159265 / 180);
	double costheta = cos(m_theta * 3.14159265 / 180);
	M[0] = costheta;
	M[1] = sintheta * (-1);
	M[2] = 0;
	M[3] = a;
	M[4] = sintheta * m_cosalf;
	M[5] = costheta * m_cosalf;
	M[6] = m_sinalf * (-1);
	M[7] = m_dsinalf * (-1);
	M[8] = sintheta * m_sinalf;
	M[9] = costheta * m_sinalf;
	M[10] = m_cosalf;
	M[11] = m_dcosalf;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	tempMatrix.SetRobotMatrix(M);

	return tempMatrix;
}

double* CRobotMatrixTransfer::GetRobotMatrix4m4_by_d(double d)
{
	double sintheta = sin(m_theta * 3.14159265 / 180);
	double costheta = cos(m_theta * 3.14159265 / 180);
	M[0] = costheta;
	M[1] = sintheta * (-1);
	M[2] = 0;
	M[3] = m_a;
	M[4] = sintheta * m_cosalf;
	M[5] = costheta * m_cosalf;
	M[6] = m_sinalf * (-1);
	M[7] = d * m_sinalf * (-1);
	M[8] = sintheta * m_sinalf;
	M[9] = costheta * m_sinalf;
	M[10] = m_cosalf;
	M[11] = d * m_cosalf;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	return M;
}

CRobotMatrix CRobotMatrixTransfer::GetRobotMatrix_by_d(double d)
{
	double sintheta = sin(m_theta * 3.14159265 / 180);
	double costheta = cos(m_theta * 3.14159265 / 180);
	M[0] = costheta;
	M[1] = sintheta * (-1);
	M[2] = 0;
	M[3] = m_a;
	M[4] = sintheta * m_cosalf;
	M[5] = costheta * m_cosalf;
	M[6] = m_sinalf * (-1);
	M[7] = d * m_sinalf * (-1);
	M[8] = sintheta * m_sinalf;
	M[9] = costheta * m_sinalf;
	M[10] = m_cosalf;
	M[11] = d * m_cosalf;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	tempMatrix.SetRobotMatrix(M);

	return tempMatrix;
}

//CRobotMatrixTransfer operator*(CRobotMatrixTransfer& B_array, CRobotMatrixTransfer& A_array)
//{
//	CRobotMatrix C_array;
//	double* c = A_array.GetRobotMatrix();
//
//	gsl_matrix_view A = gsl_matrix_view_array(c, 4, 4);
//	gsl_matrix_view B = gsl_matrix_view_array(B_array.M, 4, 4);
//	gsl_matrix_view C = gsl_matrix_view_array(C_array.M, 4, 4);
//
//	gsl_blas_dgemm (CblasNoTrans, CblasNoTrans, 1.0, &A.matrix, &B.matrix, 0.0, &C.matrix);
//
//	//C_array.SetRobotMatrix(C[0]);
//
//	return C_array;
//}
