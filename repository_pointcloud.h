#pragma once
#include "repository.h"
#include "CGeoPoint3D.h"
#include "defines_cgal.h"
#include "CFCLObject.h"
#include "Observer.h"
#include "TriangleMeshDistance.h"
#include "CGeoMesh.h"

class repository_pointcloud : public repository, Observer
{
public:
	repository_pointcloud();
	virtual ~repository_pointcloud();
	void		Update(SubjectRaw& subject);

	// 点云导入与显示
	void		set_points(std::vector<CGeoPoint3D>& _pts);
	int			number();
	void		clear();
	void		save_xyz_file(const QString& _filePath);
	void		read_xyz_file(const QString& _filePath);
	void		RenderCloud(vtkRBG _rgb);
	void		HideCloud();

	// 点云转STL曲面
	void        delaunayTriangulate();
	void		RenderMesh(vtkRBG _rgb);
	void		RenderMesh(std::vector<vtkRBG> _rgbSets);
	void		HideMesh();

	// 点云的操作
	void        transPointCloud(CRobotMatrix _M);

	// 点云评估与显示
	void        InputMesh(Mesh& _trangle_mesh);
	void		CompareMesh();
	void        ComparePoint(CGeoPoint3D& _pt);
	tmd::Result calcuSignedDistance(double _x, double _y, double _z);
	tmd::Result calcuUnsignedDistance(double _x, double _y, double _z);
	vtkRBG		interpolateColor(double _err);
	void		RenderError();
	void		RenderSelectedPointAndError();
	void        RemoveRenderSelectedPointAndError();
	void		HideSelected();
	void        ShowResult();

private:
	std::vector<CGeoPoint3D>				 pts_cloud;
	std::vector<double>						 pts_result;
	double									 max_error_underCut;
	double									 max_error_overCut;
	vtkRBG									 color_max_underCut;
	vtkRBG									 color_max_overCut;
	vtkRBG									 color_min;

	// 误差云图显示
	bool                                     if_mesh_inputed = false;
	std::vector<vtkRBG>				         pts_color;
	tmd::TriangleMeshDistance				 mesh_to_calcu;
	vtkSmartPointer<vtkPolyData>			 polydata;
	vtkActor_ptr							 pointCloud_actor      = nullptr;

	// 被选择单点显示
	CGeoPoint3D								 selected_pt;
	double                                   selected_pt_error;
	vtkSmartPointer<vtkBillboardTextActor3D> selectedPt_text_actor = nullptr;
	vtkActor_ptr							 selectedPt_actor      = nullptr;

	// 点云三角剖分
	CGeoMesh                                 mesh_stl;
	vtkActor_ptr							 mesh_actor = nullptr;
};

typedef std::shared_ptr<repository_pointcloud> PTR_repository_pointcloud;

