#pragma once

#include "CGAL_plane.h"
#include "InfoPosMachineTool.h"
#include "CFCLObject.h"
#include "CGeoPoint3D.h"
#include "CGeoPointSet.h"
//#include "defines_cgal.h"

class CGAL_model_STL
{
public:
	CGAL_model_STL() {}
	~CGAL_model_STL() {}

	void							read_stl(std::string _path);
	void							read_stl2(std::string _path);
	void							write_stl(std::string _path);
	void							write_stl2(std::string _path);

	void							set_model(CGALMesh _mesh);
	void							set_model(std::shared_ptr<CFCLObject>& _obj);
	Mesh                            get_model(std::vector<K::Point_3>& pts, std::vector<Facet>& _fts);
	Mesh                            get_model(CGALMesh _mesh);
	Mesh                            get_model();
	CGALMesh                        get_model_cgal();
	void                            discrete_model();
	CGALMesh                        trans_model(CRobotMatrix _m);
	CGALMesh                        trans_model(CGALMesh input_mesh, CRobotMatrix _m);
	CGALMesh                        trans_model(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input);
	CGALMesh                        trans_model(CGALMesh input_mesh, double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input);

	CGeoPointSet					intersect_with_plane(CGAL_plane _plane);
	CGeoPointSet					extract_vertexes();
	CGAL_model_STL					clip_by_plane(CGAL_plane _plane);
	CGAL_model_STL					clip_by_plane_inv(CGAL_plane _plane);
	std::vector<CGAL_model_STL>		split_by_plane(CGAL_plane _plane);

	Mesh                            union_models(CGALMesh model1, CGALMesh model2);
	Mesh                            union_models(CGAL_model_STL model1, CGAL_model_STL model2);
	Mesh                            union_models(CGAL_model_STL model);

	Mesh							sweep_tool(double _tool_len, InfoPosMachineToolBlock& _toolpath);
	//适用于测试程序
	Mesh							sweep(double _tool_len, InfoPosMachineToolBlock& _toolpath);

private:
	//Polyhedron_3 poly_Partition;                              // 多面体
	CGALMesh						mesh;
	double                          error = 1.0;

	CGeoPointSet                    bonePts;
	CGeoPointSet                    backPts;
	CGeoPointSet					frontPts;


	CGALMesh						back_model;
	CGALMesh						front_model;

	CGeoVector3D            get_move_dir(InfoPosMachineTool& _firPt, InfoPosMachineTool& _secPt);
	std::vector<K::Point_3> interpolate(K::Point_3 _start, K::Point_3 _end, double _err);
};

