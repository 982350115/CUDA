#include "stdafx.h"
#include "CCloud_squareArray.h"

void CCloud_squareArray::clear()
{
	squareArray.clear();
}

void CCloud_squareArray::pushBack(std::vector<CGeoPoint3D>& _line)
{
	squareArray.push_back(_line);
}

CDelaunayMesh CCloud_squareArray::output_mesh(bool if_z_dir)
{
	CDelaunayMesh res_mesh;

	int num_line = squareArray.size();
	int num_pt = 0;
	for (int i = 0; i < num_line; i++)
	{
		std::vector<CGeoPoint3D> line1 = squareArray.at(i);
		num_pt = line1.size();
		for (int j = 0; j < num_pt; j++)
		{
			res_mesh.pushBack_point(line1.at(j));
		}
	}

	if (if_z_dir)
	{
//#pragma omp parallel for
		for (int i = 0; i < num_line - 1; i++)
		{
			for (int j = 0; j < num_pt - 1; j++)
			{
				res_mesh.pushBack_index(num_pt * i + j, num_pt * (i + 1) + j + 1, num_pt * (i + 1) + j);
				res_mesh.pushBack_index(num_pt * i + j, num_pt * i + j + 1, num_pt * (i + 1) + j + 1);
			}
		}
	} 
	else
	{
//#pragma omp parallel for
		for (int i = 0; i < num_line - 1; i++)
		{
			for (int j = 0; j < num_pt - 1; j++)
			{
				res_mesh.pushBack_index(num_pt * i + j, num_pt * (i + 1) + j, num_pt * (i + 1) + j + 1);
				res_mesh.pushBack_index(num_pt * i + j, num_pt * (i + 1) + j + 1, num_pt * i + j + 1);
			}
		}
	}

	return res_mesh;
}

std::vector<CGeoPoint3D> CCloud_squareArray::get_firstArray()
{
	std::vector<CGeoPoint3D> res;

	if (squareArray.size() > 0)
	{
		res = squareArray.at(0);
	}
	
	return res;
}

std::vector<CGeoPoint3D> CCloud_squareArray::get_lastArray()
{
	std::vector<CGeoPoint3D> res;

	int num = squareArray.size();
	if (num > 0)
	{
		res = squareArray.at(num-1);
	}

	return res;
}