#pragma once
#include "camtoolsqilib_global.h"
#include "CGeoPoint3D.h"
#include "CMathInverse.h"

class CAMTOOLSQILIB_EXPORT CMathMatrix
{
public:
	CMathMatrix(int raw, int col);
	CMathMatrix(std::vector<CGeoPoint3D>& _pts);
	~CMathMatrix();

	double* M;

	int     m_raw = 0;
	int     m_col = 0;

	std::shared_ptr<CMathInverse> invs_tool = nullptr;

	void   SetMatrix(double array[]);
	void   SetMatrixElement(int _raw, int _col, double _val);
	double GetMatrixElement(int _raw, int _col);

	void SetDiagonalElementForSquareMatrix(double _val);
	void SetLineUnderDiagonalElementForSquareMatrix(double _val);
	void SetLineAboveDiagonalElementForSquareMatrix(double _val);

	CMathMatrix GetInverseMatrix();
	CMathMatrix GetTransposedMatrix();

	std::vector<CGeoPoint3D> outputPoints();

	friend CMathMatrix operator*(CMathMatrix&, CMathMatrix&);
	friend CMathMatrix operator*(double&, CMathMatrix&);
	friend CMathMatrix operator*(CMathMatrix&, double&);

};

typedef std::shared_ptr<CMathMatrix> MathMatrix_ptr;



