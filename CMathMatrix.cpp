#include "stdafx.h"
#include "camtoolsqilib_global.h"
#include "CMathMatrix.h"
#include "CMathInverse.h"

CMathMatrix::CMathMatrix(int raw, int col)
{
	m_raw = raw;
	m_col = col;
	invs_tool = std::make_shared<CMathInverse>(raw, col);

	M = new double[raw * col];

	for (int i = 0; i < m_raw * m_col; i++)
	{
		M[i] = 0;
	}
}

CMathMatrix::CMathMatrix(std::vector<CGeoPoint3D>& _pts)
{
	m_raw = _pts.size();
	m_col = 3;

	M = new double[m_raw * m_col];

	for (int i = 0; i < m_raw; i++)
	{
		M[m_col * i] = _pts[i].xCoord();
		M[m_col * i + 1] = _pts[i].yCoord();
		M[m_col * i + 2] = _pts[i].zCoord();
	}

	invs_tool = std::make_shared<CMathInverse>(m_raw, m_col);
}

CMathMatrix::~CMathMatrix()
{

}

CMathMatrix CMathMatrix::GetInverseMatrix()
{
	CMathMatrix res_m(m_col, m_raw);

	invs_tool->inputData(M);
	invs_tool->a_ginv();
	invs_tool->outputData(res_m.M);

	return res_m;
}

CMathMatrix CMathMatrix::GetTransposedMatrix()
{
	CMathMatrix res_m(m_col, m_raw);

	for (int i = 0; i < m_col; i++)
	{
		for (int j = 0; j < m_raw; j++)
		{
			res_m.SetMatrixElement(i, j, M[j * m_raw + i]);
		}
	}

	return res_m;
}

std::vector<CGeoPoint3D> CMathMatrix::outputPoints()
{
	std::vector<CGeoPoint3D> res_pts;

	if (m_col == 3)
	{
		for (int i = 0; i < m_raw; i++)
		{
			CGeoPoint3D one_p(M[i * m_col], M[i * m_col + 1], M[i * m_col + 2]);
			res_pts.push_back(one_p);
		}
	}

	return res_pts;
}

void CMathMatrix::SetMatrix(double array[])
{
	for (int i = 0; i < m_raw * m_col; i++)
	{
		M[i] = array[i];
	}
}

void CMathMatrix::SetMatrixElement(int _raw, int _col, double _val)
{
	M[_raw * m_col + _col] = _val;
}

double CMathMatrix::GetMatrixElement(int _raw, int _col)
{
	return M[_raw * m_col + _col];
}

void CMathMatrix::SetDiagonalElementForSquareMatrix(double _val)
{
	if (m_raw == m_col)
	{
		for (int i = 0; i < m_raw; i++)
		{
			for (int j = 0; j < m_col; j++)
			{
				if (i != j)
				{
					M[i * m_col + j] = 0;
				}
				else
				{
					M[i * m_col + j] = _val;
				}
			}
		}
	}

}

void CMathMatrix::SetLineUnderDiagonalElementForSquareMatrix(double _val)
{
	if (m_raw == m_col)
	{
		for (int i = 0; i < m_raw; i++)
		{
			for (int j = 0; j < m_col; j++)
			{
				if ((i - j) == 1)
				{
					M[i * m_col + j] = _val;
				}
			}
		}
	}
}

void CMathMatrix::SetLineAboveDiagonalElementForSquareMatrix(double _val)
{
	if (m_raw == m_col)
	{
		for (int i = 0; i < m_raw; i++)
		{
			for (int j = 0; j < m_col; j++)
			{
				if ((j - i) == 1)
				{
					M[i * m_col + j] = _val;
				}
			}
		}
	}
}

CMathMatrix operator*(CMathMatrix& A_array, CMathMatrix& B_array)
{
	int raw1 = A_array.m_raw;
	int col1 = A_array.m_col;
	int raw2 = B_array.m_raw;
	int col2 = B_array.m_col;

	CMathMatrix C_array(raw1, col2);

	int i, j, k;
	double* temp = new double[col1];
	for (int i = 0; i < col1; i++)
	{
		temp[i] = 0;
	}

	double a, b, t;

	for (i = 0; i < raw1; i++) {
		for (j = 0; j < col1; j++)
			temp[j] = 0;
		for (k = 0; k < col2; k++) {
			for (j = 0; j < col1; j++) {
				a = A_array.M[i * col1 + j];
				b = B_array.M[j * col2 + k];
				temp[k] += A_array.M[i * col1 + j] * B_array.M[j * col2 + k];
				t = temp[k];
			}
		}
		for (k = 0; k < col2; k++) {
			C_array.M[i * col2 + k] = temp[k];
		}
	}
	delete[] temp;

	return C_array;
}

CMathMatrix operator*(double& b, CMathMatrix& A_array)
{
	int raw1 = A_array.m_raw;
	int col1 = A_array.m_col;

	CMathMatrix C_array(raw1, col1);

	for (int i = 0; i < col1 * raw1; i++)
	{
		C_array.M[i] = A_array.M[i] * b;
	}

	return C_array;
}

CMathMatrix operator*(CMathMatrix& A_array, double& b)
{
	int raw1 = A_array.m_raw;
	int col1 = A_array.m_col;

	CMathMatrix C_array(raw1, col1);

	for (int i = 0; i < col1 * raw1; i++)
	{
		C_array.M[i] = A_array.M[i] * b;
	}

	return C_array;
}
