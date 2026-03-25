#pragma once
#include "camtoolsqilib_global.h"
#include "crobotmatrix.h"

class CAMTOOLSQILIB_EXPORT CRobotMatrixTransfer :
	public CRobotMatrix
{
public:
	CRobotMatrixTransfer(void);
	CRobotMatrixTransfer(double a, double alf, double d, double theta);
	~CRobotMatrixTransfer(void);
protected:
	double m_theta;
	double m_a;
	double m_alf;
	double m_d;
	double m_sinalf;
	double m_cosalf;
	double m_dsinalf;
	double m_dcosalf;
	//CRobotMatrix* tempMatrix;
	CRobotMatrix tempMatrix;//2012.5.16预防内存泄露
public:
	void SetRobotTransferMatrix(double a, double alf, double d, double theta);

	double* GetRobotMatrix4m4_by_theta(double theta);
	CRobotMatrix GetRobotMatrix_by_theta(double theta);

	double* GetRobotMatrix4m4_by_a(double a);
	CRobotMatrix GetRobotMatrix_by_a(double a);

	double* GetRobotMatrix4m4_by_d(double d);
	CRobotMatrix GetRobotMatrix_by_d(double d);

	//friend CRobotMatrixTransfer operator*(CRobotMatrixTransfer&, CRobotMatrixTransfer&);
};
