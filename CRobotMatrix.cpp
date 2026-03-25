#include "stdafx.h"
//#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include "CRobotMatrix.h"
#include "CRobotMatrixTransfer.h"
#include <omp.h>


CRobotMatrix::CRobotMatrix(void)
{
	M[0] = 1;
	M[1] = 0;
	M[2] = 0;
	M[3] = 0;
	M[4] = 0;
	M[5] = 1;
	M[6] = 0;
	M[7] = 0;
	M[8] = 0;
	M[9] = 0;
	M[10] = 1;
	M[11] = 0;
	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;

	temppos.SetCoord(0.0, 0.0, 0.0);
	tempvec.SetVector3D(0.0, 0.0, 0.0);

	inv_tool = std::make_shared<CMathInverse>(4, 4);
}

CRobotMatrix::~CRobotMatrix(void)
{
	/*_CrtDumpMemoryLeaks();*/
}

double  CRobotMatrix::get_element(int _id)
{
	if (_id > -1 && _id < 16)
	{
		return M[_id];
	} 
	else
	{
		return 0;
	}
	
}

transform_matrix_ptr CRobotMatrix::invert()
{
	double out_inv[16] = { 0 };
	inv_tool->inputData(M);
	inv_tool->a_ginv();
	inv_tool->outputData(out_inv);

	transform_matrix_ptr inv_M = std::make_shared<CRobotMatrix>();
	inv_M->SetRobotMatrix(out_inv);

	return inv_M;
}

CRobotMatrix CRobotMatrix::get_inverse_matrix()
{
	double out_inv[16] = { 0 };
	inv_tool->inputData(M);
	inv_tool->a_ginv();
	inv_tool->outputData(out_inv);

	CRobotMatrix inv_M;
	inv_M.SetRobotMatrix(out_inv);

	return inv_M;
}

void CRobotMatrix::SetRobotMatrix(double array[])
{
	for (int i = 0; i < 16; i++)
	{
		M[i] = array[i];
	}
}

void CRobotMatrix::SetRobotMatrix(CRobotParaEuler _euler)
{
	//0  1  2  3
	//4  5  6  7
	//8  9  10 11
	//12 13 14 15
	double a = _euler.rx_ / 180 * 3.14159265;
	double b = _euler.ry_ / 180 * 3.14159265;
	double c = _euler.rz_ / 180 * 3.14159265;
	double _x = _euler.x_;
	double _y = _euler.y_;
	double _z = _euler.z_;

	M[0] = cos(a) * cos(b);
	M[1] = cos(a) * sin(b) * sin(c) - sin(a) * cos(c);
	M[2] = cos(a) * sin(b) * cos(c) + sin(a) * sin(c);
	M[3] = _x;

	M[4] = sin(a) * cos(b);
	M[5] = sin(a) * sin(b) * sin(c) + cos(a) * cos(c);
	M[6] = sin(a) * sin(b) * cos(c) - cos(a) * sin(c);
	M[7] = _y;

	M[8] = (-1) * sin(b);
	M[9] = cos(b) * sin(c);
	M[10] = cos(b) * cos(c);
	M[11] = _z;

	M[12] = 0;
	M[13] = 0;
	M[14] = 0;
	M[15] = 1;
}

void CRobotMatrix::SetRobotMatrix(double _x, double _y, double _z, double _rx, double _ry, double _rz)
{
	//0  1  2  3
	//4  5  6  7
	//8  9  10 11
	//12 13 14 15
	double a= _rz/180*3.14159265;
	double b= _ry/180*3.14159265;
	double c= _rx/180*3.14159265;

	M[0]= cos(a)*cos(b);
	M[1]= cos(a)*sin(b)*sin(c)- sin(a)*cos(c);
	M[2]= cos(a)*sin(b)*cos(c)+ sin(a)*sin(c);
	M[3]= _x;

	M[4]= sin(a)*cos(b);
	M[5]= sin(a)*sin(b)*sin(c)+ cos(a)*cos(c);
	M[6]= sin(a)*sin(b)*cos(c)- cos(a)*sin(c);
	M[7]= _y;

	M[8]= (-1)*sin(b);
	M[9]= cos(b)*sin(c);
	M[10]= cos(b)*cos(c);
	M[11]= _z;

	M[12]= 0;
	M[13]= 0;
	M[14]= 0;
	M[15]= 1;

}

void CRobotMatrix::SetRobotMatrixbyAdd(double _x, double _y, double _z, double _yaw, double _pitch, double _roll)
{
	M[3]= M[3]+ _x;

	M[7]= M[7]+ _y;

	M[11]= M[11]+ _z;
}

void CRobotMatrix::SetRobotMatrixPos(double _x, double _y, double _z)
{
	M[3]= _x;
	M[7]= _y;
	M[11]= _z;
}

void CRobotMatrix::SetRobotMatrixVecX(double _x, double _y, double _z)
{
	M[0]= _x;
	M[4]= _y;
	M[8]= _z;
}

void CRobotMatrix::SetRobotMatrixVecY(double _x, double _y, double _z)
{
	M[1]= _x;
	M[5]= _y;
	M[9]= _z;
}

void CRobotMatrix::SetRobotMatrixVecZ(double _x, double _y, double _z)
{
	M[2]= _x;
	M[6]= _y;
	M[10]= _z;
}


double* CRobotMatrix::GetRobotMatrix()
{
	return M;
}

CGeoPoint3D CRobotMatrix::GetRobotMatrixPos()
{
	temppos.SetCoord(M[3], M[7], M[11]);
	return temppos;
}

CGeoVector3D CRobotMatrix::GetRobotMatrixPosVector()
{
	tempvec.SetVector3D(M[3], M[7], M[11]);
	return tempvec;
}

CGeoVector3D CRobotMatrix::GetRobotMatrixVecX()
{
	tempvec.SetVector3D(M[0], M[4], M[8]);
	return tempvec;
}

CGeoVector3D CRobotMatrix::GetRobotMatrixVecY()
{
	tempvec.SetVector3D(M[1], M[5], M[9]);
	return tempvec;
}

CGeoVector3D CRobotMatrix::GetRobotMatrixVecZ()
{
	tempvec.SetVector3D(M[2], M[6], M[10]);
	return tempvec;
}

CRobotParaEuler CRobotMatrix::GetRobotEuler()
{
	CRobotParaEuler res;

	res.x_ = GetRobotMatrixCoordX();
	res.y_ = GetRobotMatrixCoordY();
	res.z_ = GetRobotMatrixCoordZ();
	res.rx_ = GetRobotMatrixCoordRoll();
	res.ry_ = GetRobotMatrixCoordPitch();
	res.rz_ = GetRobotMatrixCoordYaw();

	return res;
}

double CRobotMatrix::GetRobotMatrixCoordX()
{
	if (fabs(M[3]) < 0.0001)
	{
		M[3] = 0;
	}

	return M[3];
}

double CRobotMatrix::GetRobotMatrixCoordY()
{
	if (fabs(M[7]) < 0.0001)
	{
		M[7] = 0;
	}

	return M[7];
}

double CRobotMatrix::GetRobotMatrixCoordZ()
{
	if (fabs(M[11]) < 0.0001)
	{
		M[11] = 0;
	}

	return M[11];
}

double CRobotMatrix::GetRobotMatrixCoordYaw()
{
	double temp= M[0]*M[0]+ M[4]*M[4];
	if (temp < 0.0001)
	{
		if (M[8]> 0 )
		{
			return atan2(M[1], M[5])*180/3.14159265;
		} 
		else if (M[8]= 0)
		{
			return 0;
		}
		else 
		{
			return (-1)*atan2(M[1], M[5])*180/3.14159265;
		}
	} 
	else
	{
		if ( fabs(M[10]) < 0.0001 )
		{
			if ( M[9]> 0 )
				return 90;
			else if (M[9]= 0)
				return 0;
			else
				return -90;
		}
		else
		{
			return atan2(M[9], M[10])*180/3.14159265;
		}
	}


}

double CRobotMatrix::GetRobotMatrixCoordPitch()
{
	double temp= M[0]*M[0]+ M[4]*M[4];
	if (temp < 0.0001)
	{
		if (M[8]> 0 )
		{
			return -90;
		} 
		else if (M[8]= 0)
		{
			return 0;
		}
		else 
		{
			return 90;
		}
	} 
	else
	{
		return atan2((-1)*M[8], sqrt(temp))*180/3.14159265;
	}
}

double CRobotMatrix::GetRobotMatrixCoordRoll()
{
	double temp= M[0]*M[0]+ M[4]*M[4];
	if (temp < 0.0001)
		return 0;
	else
	{
		if ( fabs(M[0]) < 0.0001 )
		{
			if ( M[4]> 0 )
				return 90;
			else if (M[4]= 0)
				return 0;
			else
				return -90;
		}
		else
		{
			return atan2(M[4], M[0])*180/3.14159265;
		}
	}
}

MathMatrix_ptr CRobotMatrix::GetRotationMatrix()
{
	MathMatrix_ptr res_p = std::make_shared<CMathMatrix>(3,3);

	double a[9] = { M[0], M[1], M[2], M[4], M[5], M[6], M[8], M[9], M[10] };

	res_p->SetMatrix(a);

	return res_p;
}

CRobotMatrix CRobotMatrix::GetRobotRotationMatrix()
{
	CRobotMatrix res_m;

	res_m.SetRobotMatrix(M);
	res_m.SetRobotMatrixPos(0, 0, 0);

	return res_m;
}

CRobotMatrix CRobotMatrix::GetRobotTranslateMatrix()
{
	CRobotMatrix res_m;

	res_m.SetRobotMatrixPos(M[3], M[7], M[11]);

	return res_m;
}

CRobotMatrix operatorMulti(CRobotMatrix& A_array, CRobotMatrix& B_array)
{
	CRobotMatrix C_array;

	//double* a= new double[16];
	//double* b= new double[16];
	//double* c= new double[16];
	double c[16] = {0};

	double* a= A_array.GetRobotMatrix();
	double* b= B_array.GetRobotMatrix();


	int i, j, k;  
	double temp[4] = {0};  
	for(i = 0; i < 4; i++){  
		for(k = 0; k < 4; k ++)  
			temp[k] = 0;  
		for(j = 0; j < 4; j++){//当前行的每个元素  
			for(k = 0; k < 4; k++){  
				temp[k] += a[i*4+j] * b[j*4+k];  
			}  
		}  
		for(k = 0; k < 4; k++){  
			c[i*4+k] = temp[k];  
		}  
	} 

	C_array.SetRobotMatrix(c);

	//delete[] c; 

	return C_array;
}

//CRobotMatrix operator*(CRobotMatrix& A_array, CRobotMatrix& B_array)
//{
//	CRobotMatrix C_array;
//
//	//double* c= new double[16];
//	double c[16] = {0};
//
//	double* a= A_array.GetRobotMatrix();
//	double* b= B_array.GetRobotMatrix();
//
//	int i, j, k;  
//	double temp[4] = {0};  
//	for(i = 0; i < 4; i++){  
//		for(k = 0; k < 4; k ++)  
//			temp[k] = 0;  
//		for(j = 0; j < 4; j++){//当前行的每个元素  
//			for(k = 0; k < 4; k++){  
//				temp[k] += a[i*4+j] * b[j*4+k];  
//			}  
//		}  
//		for(k = 0; k < 4; k++){  
//			c[i*4+k] = temp[k];  
//		}  
//	} 
//
//	C_array.SetRobotMatrix(c);
//
//	return C_array;
//}

CRobotMatrix operator*(CRobotMatrix A_array, CRobotMatrix B_array)
{
	CRobotMatrix C_array;

	//double* c= new double[16];
	double c[16] = { 0 };

	double* a = A_array.GetRobotMatrix();
	double* b = B_array.GetRobotMatrix();

	int i, j, k;
	double temp[4] = { 0 };
	for (i = 0; i < 4; i++) {
		for (k = 0; k < 4; k++)
			temp[k] = 0;
		for (j = 0; j < 4; j++) {//当前行的每个元素  
			for (k = 0; k < 4; k++) {
				temp[k] += a[i * 4 + j] * b[j * 4 + k];
			}
		}
		for (k = 0; k < 4; k++) {
			c[i * 4 + k] = temp[k];
		}
	}

	C_array.SetRobotMatrix(c);

	return C_array;
}

CGeoPoint3D operator*(CRobotMatrix& _M, CGeoPoint3D& P_array)
{
	CGeoPoint3D res;

	double c[4] = {0};

	double* a = _M.GetRobotMatrix();
	double b[4] = { P_array.xCoord(), P_array.yCoord(), P_array.zCoord(), 1};

	int i, j;
	double temp[4] = { 0 };
//#pragma omp parallel for
	for (i = 0; i < 4; i++){
		for (j = 0; j < 4; j++){
			c[i] += a[i * 4 + j] * b[j];
        }
	}

	res.SetCoord(c[0], c[1], c[2]);

	return res;
}

CGeoVector3D operator*(CRobotMatrix& _M, CGeoVector3D& V_array)
{
	CGeoVector3D res;

	double c[4] = {0};

	double* a = _M.GetRobotMatrix();
	double b[4] = { V_array.x(), V_array.y(), V_array.z(), 1 };

	int i, j;
	double temp[4] = { 0 };
	for (i = 0; i < 4; i++){
		for (j = 0; j < 4; j++){
			c[i] += a[i * 4 + j] * b[j];
		}
	}

	res.SetVector3D(c[0], c[1], c[2]);

	return res;
}

//CGeoPoint3D operator*(CRobotMatrix& _M, CGeoPoint3D& P_array)
//{
//	CGeoPoint3D res;
//
//	double c[4] = { 0 };
//
//	double* a = _M.GetRobotMatrix();
//	double b[4] = { P_array.xCoord(), P_array.yCoord(), P_array.zCoord(), 1 };
//
//	int i, j;
//	double temp[4] = { 0 };
//	for (i = 0; i < 4; i++) {
//		for (j = 0; j < 4; j++) {
//			c[i] += a[i * 4 + j] * b[j];
//		}
//	}
//
//	res.SetCoord(c[0], c[1], c[2]);
//
//	return res;
//}

//CRobotMatrix operator*(CRobotMatrixTransfer& A_array, CRobotMatrix& B_array)
//{
//	CRobotMatrix C_array;
//
//	//gsl_matrix_view A = gsl_matrix_view_array(A_array.M, 4, 4);
//	//gsl_matrix_view B = gsl_matrix_view_array(B_array.M, 4, 4);
//	//gsl_matrix_view C = gsl_matrix_view_array(C_array.M, 4, 4);
//
//	//gsl_blas_dgemm (CblasNoTrans, CblasNoTrans, 1.0, &A.matrix, &B.matrix, 0.0, &C.matrix);
//
//	//C_array.SetRobotMatrix(C[0]);
//
//	return C_array;
//}
//
//CRobotMatrix operator*(CRobotMatrix& B_array, CRobotMatrixTransfer& A_array)
//{
//	CRobotMatrix C_array;
//
//	//gsl_matrix_view A = gsl_matrix_view_array(A_array.M, 4, 4);
//	//gsl_matrix_view B = gsl_matrix_view_array(B_array.M, 4, 4);
//	//gsl_matrix_view C = gsl_matrix_view_array(C_array.M, 4, 4);
//
//	//gsl_blas_dgemm (CblasNoTrans, CblasNoTrans, 1.0, &A.matrix, &B.matrix, 0.0, &C.matrix);
//
//	//C_array.SetRobotMatrix(C[0]);
//
//	return C_array;
//}
//
//CRobotMatrix operator*(CRobotMatrixTransfer& B_array, CRobotMatrixTransfer& A_array)
//{
//	CRobotMatrix C_array;
//
//	//gsl_matrix_view A = gsl_matrix_view_array(A_array.M, 4, 4);
//	//gsl_matrix_view B = gsl_matrix_view_array(B_array.M, 4, 4);
//	//gsl_matrix_view C = gsl_matrix_view_array(C_array.M, 4, 4);
//
//	//gsl_blas_dgemm (CblasNoTrans, CblasNoTrans, 1.0, &A.matrix, &B.matrix, 0.0, &C.matrix);
//
//	//C_array.SetRobotMatrix(C[0]);
//
//	return C_array;
//}