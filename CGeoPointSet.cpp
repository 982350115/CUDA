#include "stdafx.h"
#include "CGeoPointSet.h"
#include "CGeoVector3D.h"
#include "CGeoPoint3D.h"
#include "defines_cgal.h"

//CGeoPointSet CGeoPointSet::transform(CRobotMatrix _M_input)
//{
//	CGeoPointSet res_pts;
//
//	int num = pt_sets.size();
//	for (int i = 0; i < num; i++)
//	{
//		CGeoPoint3D onePt = _M_input * pt_sets.at(i);
//		res_pts.pushBack(onePt);
//	}
//
//	return res_pts;
//}

CGeoPointSet CGeoPointSet::transform(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input, CGeoVector3D& dir_move)
{
	CGeoPointSet res_pts;

	CGeoVector3D v_z(_M_input.info[3], _M_input.info[4], _M_input.info[5]);
	CGeoVector3D v_x = dir_move;
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_M_input.info[0], _M_input.info[1], _M_input.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	CRobotMatrix _add_matrix;
	_add_matrix.SetRobotMatrixPos(0, 0, _dis_clp_to_toolCooerd);
	_M = _M * _add_matrix;

	int num = pt_sets.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D onePt = _M * pt_sets.at(i);
		res_pts.pushBack(onePt);
	}

	return res_pts;
}

CGeoPointSet CGeoPointSet::transform(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input)
{
	CGeoPointSet res_pts;

	CGeoVector3D v_z(_M_input.info[3], _M_input.info[4], _M_input.info[5]);
	CGeoVector3D v_x(1, 0, 0);
	CGeoVector3D v_y = v_z.Cross(v_x);
	v_x = v_y.Cross(v_z);
	CRobotMatrix _M;
	_M.SetRobotMatrixPos(_M_input.info[0], _M_input.info[1], _M_input.info[2]);
	_M.SetRobotMatrixVecX(v_x.x(), v_x.y(), v_x.z());
	_M.SetRobotMatrixVecY(v_y.x(), v_y.y(), v_y.z());
	_M.SetRobotMatrixVecZ(v_z.x(), v_z.y(), v_z.z());

	CRobotMatrix _add_matrix;
	_add_matrix.SetRobotMatrixPos(0, 0, _dis_clp_to_toolCooerd);
	_M = _M * _add_matrix;

	int num = pt_sets.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D onePt = _M * pt_sets.at(i);
		res_pts.pushBack(onePt);
	}

	return res_pts;
}

int CGeoPointSet::size()
{
	return pt_sets.size();
}

void CGeoPointSet::clear()
{
	pt_sets.clear();
}

void CGeoPointSet::pushBack(CGeoPoint3D _pt)
{
	pt_sets.push_back(_pt);
}

void CGeoPointSet::pushBack(CGeoPointSet _pts)
{
	int num = _pts.size();
	for (int i = 0; i < num; i++)
	{
		pt_sets.push_back(_pts.pt_sets.at(i));
	}
}

void CGeoPointSet::pushBack(std::vector<CGeoPoint3D>& _pts)
{
	int num = _pts.size();
	for (int i = 0; i < num; i++)
	{
		pt_sets.push_back(_pts.at(i));
	}
}

//CGALÁÙÊ±ÒÆ³ý
std::vector<K::Point_3> CGeoPointSet::getPoints()
{
	std::vector<K::Point_3> res_pts;

	int num = pt_sets.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D one_pt = pt_sets.at(i);
		K::Point_3 K_pt(one_pt.xCoord(), one_pt.yCoord(), one_pt.zCoord());
		res_pts.push_back(K_pt);
	}

	return res_pts;
}

void CGeoPointSet::calcuAABBBox()
{
	int num_pts = pt_sets.size();
	for (unsigned int i = 0; i < num_pts; i++) {

		CGeoPoint3D vector = pt_sets.at(i);

		if (i == 0)
		{
			AABB_min_pt.SetCoord(vector.xCoord(), vector.yCoord(), vector.zCoord());
			AABB_max_pt.SetCoord(vector.xCoord(), vector.yCoord(), vector.zCoord());
		}
		else
		{
			if (vector.xCoord() > AABB_max_pt.xCoord())
			{
				AABB_max_pt.SetX(vector.xCoord());
			}
			if (vector.yCoord() > AABB_max_pt.yCoord())
			{
				AABB_max_pt.SetY(vector.yCoord());
			}
			if (vector.zCoord() > AABB_max_pt.zCoord())
			{
				AABB_max_pt.SetZ(vector.zCoord());
			}
			if (vector.xCoord() < AABB_min_pt.xCoord())
			{
				AABB_min_pt.SetX(vector.xCoord());
			}
			if (vector.yCoord() < AABB_min_pt.yCoord())
			{
				AABB_min_pt.SetY(vector.yCoord());
			}
			if (vector.zCoord() < AABB_min_pt.zCoord())
			{
				AABB_min_pt.SetZ(vector.zCoord());
			}
		}

	}
}

CGeoPointSet  operator+(CGeoPointSet& _A, CGeoPointSet& _B)
{
	CGeoPointSet res_C;

	res_C.pushBack(_A);
	res_C.pushBack(_B);

	return res_C;
}