#pragma once
#include "InfoPosMachineTool.h"
//#include "defines_cgal.h"
class CGeoPoint3D;


class CAMTOOLSQILIB_EXPORT CGeoPointSet
{
	public:
	CGeoPointSet()  {}
	~CGeoPointSet() {}

	CGeoPointSet             transform(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input, CGeoVector3D& dir_move);
	CGeoPointSet             transform(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input); // _dis_clp_to_toolCooerd:从刀具刀位点到刀具坐标系原点之间的距离
	int                      size();
	void                     clear();
	void                     pushBack(CGeoPoint3D _pt);
	void                     pushBack(CGeoPointSet _pts);
	void                     pushBack(std::vector<CGeoPoint3D>& _pts);
	std::vector<K::Point_3>  getPoints(); //CGAL临时移除

	void                     calcuAABBBox();
	CGeoPoint3D				 get_min_point() { return AABB_min_pt; }
	CGeoPoint3D				 get_max_point() { return AABB_max_pt; }
	CGeoPoint3D				 AABB_min_pt;
	CGeoPoint3D				 AABB_max_pt;

	friend CGeoPointSet      operator+(CGeoPointSet&, CGeoPointSet&);

private:
	std::vector<CGeoPoint3D> pt_sets;
};

