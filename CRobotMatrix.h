#pragma once
#include "camtoolsqilib_global.h"
#include "CGeoPoint3D.h"
#include "CGeoVector3D.h"
#include <math.h>
#include "CMathInverse.h"
#include "CMathMatrix.h"
#include "CRobotParaEuler.h"
#include "CMathMatrix.h"

class CRobotMatrixTransfer;
class CRobotMatrix;
typedef std::shared_ptr<CRobotMatrix> transform_matrix_ptr;

class CAMTOOLSQILIB_EXPORT CRobotMatrix
{
public:
	CRobotMatrix(void);
	~CRobotMatrix(void);
protected:
	double M[16];
	CGeoPoint3D temppos;
	CGeoVector3D tempvec;
	std::shared_ptr<CMathInverse>       inv_tool = nullptr;

public:
	double  get_element(int _id);
	virtual transform_matrix_ptr invert();
	virtual CRobotMatrix get_inverse_matrix();
	virtual void SetRobotMatrix(double array[]);
	virtual void SetRobotMatrix(CRobotParaEuler _euler);
	virtual void SetRobotMatrix(double _x, double _y, double _z, double _rx, double _ry, double _rz);
	virtual void SetRobotMatrixbyAdd(double _x, double _y, double _z, double _yaw, double _pitch, double _roll);
	virtual void SetRobotMatrixPos(double _x, double _y, double _z);
	virtual void SetRobotMatrixVecX(double _x, double _y, double _z);
	virtual void SetRobotMatrixVecY(double _x, double _y, double _z);
	virtual void SetRobotMatrixVecZ(double _x, double _y, double _z);
	virtual double* GetRobotMatrix();
	virtual CGeoPoint3D GetRobotMatrixPos();
	virtual CGeoVector3D GetRobotMatrixPosVector();
	virtual CGeoVector3D GetRobotMatrixVecX();
	virtual CGeoVector3D GetRobotMatrixVecY();
	virtual CGeoVector3D GetRobotMatrixVecZ();
	virtual CRobotParaEuler GetRobotEuler();
	virtual double GetRobotMatrixCoordX();
	virtual double GetRobotMatrixCoordY();
	virtual double GetRobotMatrixCoordZ();
	virtual double GetRobotMatrixCoordYaw();
	virtual double GetRobotMatrixCoordPitch();
	virtual double GetRobotMatrixCoordRoll();
	virtual MathMatrix_ptr GetRotationMatrix();
	virtual CRobotMatrix   GetRobotRotationMatrix();
	virtual CRobotMatrix   GetRobotTranslateMatrix();
	friend CRobotMatrix operatorMulti(CRobotMatrix&, CRobotMatrix&);
	//friend CRobotMatrix operator*(CRobotMatrix&, CRobotMatrix&);
	friend CRobotMatrix operator*(CRobotMatrix, CRobotMatrix);
	friend CGeoPoint3D  operator*(CRobotMatrix&, CGeoPoint3D&);
	friend CGeoVector3D operator*(CRobotMatrix&, CGeoVector3D&);
	//friend CRobotMatrix operator*(CRobotMatrixTransfer&, CRobotMatrix&);
	//friend CRobotMatrix operator*(CRobotMatrix&, CRobotMatrixTransfer&);
	//friend CRobotMatrix operator*(CRobotMatrixTransfer&, CRobotMatrixTransfer&);
};

