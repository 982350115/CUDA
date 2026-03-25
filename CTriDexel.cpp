#include "stdafx.h"
#include "CTriDexel.h"
#include "CAMToolsQiPlugin.h"
#include <omp.h>
#include "..\CAMToolsCuda\CAMToolsCuda.h"

CTriDexel::CTriDexel()
{
	polydata = vtkSmartPointer<vtkPolyData>::New();
}

CTriDexel::~CTriDexel()
{

}

void  CTriDexel::GPU_creatDexelModel(CDelaunayMesh& _oneMesh, double _interval)
{
	

}

vtkActor_ptr CTriDexel::creatDexelModel(std::shared_ptr<CFCLObject>& _obj, double _interval)
{
	Mesh oneMesh = _obj->get_mesh(0);

	//m_interval_ = 0.91;

	CGeoPoint3D min_p = _obj->get_min_point();
	CGeoPoint3D max_p = _obj->get_max_point();
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {
		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

	//long t1 = GetTickCount();//程序段开始前取得系统运行时间(ms)

	embree_tool.set_mesh(oneMesh);

#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++)
	//for (int axis0 : { 0, 1, 2 }) 
	{
		set_dexel(axis0, _interval);
		embree_tool.construct_2D_dexel(axis0, oneMesh, _obj->get_min_point(), dexel_set[axis0]);
	}

	actor_ = updateDexelActor();

	return actor_;
}

vtkActor_ptr CTriDexel::creatDexelModel(Mesh& _oneMesh, double _interval)
{
	//m_interval_ = 0.91;

	CGeoPoint3D min_p = _oneMesh.get_min_point();
	CGeoPoint3D max_p = _oneMesh.get_max_point();
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {

		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

	embree_tool.set_mesh(_oneMesh);
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval);
		embree_tool.construct_2D_dexel(axis0, _oneMesh, _oneMesh.get_min_point(), dexel_set[axis0]);
	}

	actor_ = updateDexelActor();

	return actor_;
}

vtkActor_ptr CTriDexel::creatDexelModel(CDelaunayMesh& _oneMesh, double _interval)
{
	//m_interval_ = 0.91;

	CGeoPoint3D min_p = _oneMesh.get_min_point();
	CGeoPoint3D max_p = _oneMesh.get_max_point();
	bbox.lower[0] = min_p.xCoord() - extended_dis;
	bbox.lower[1] = min_p.yCoord() - extended_dis;
	bbox.lower[2] = min_p.zCoord() - extended_dis;
	bbox.upper[0] = max_p.xCoord() + extended_dis;
	bbox.upper[1] = max_p.yCoord() + extended_dis;
	bbox.upper[2] = max_p.zCoord() + extended_dis;

	for (int i : { 0, 1, 2 }) {

		bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
		bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
	}

	embree_tool.set_mesh(_oneMesh);
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++)
	{
		set_dexel(axis0, _interval);
		embree_tool.construct_2D_dexel(axis0, _oneMesh, _oneMesh.get_min_point(), dexel_set[axis0]);
	}

	actor_ = updateDexelActor();

	return actor_;
}

void CTriDexel::creatDexelModel2(CDelaunayMesh& _oneMesh, double _interval)
{
	if (!_oneMesh.if_null())
	{
		//m_interval_ = 0.91;

		CGeoPoint3D min_p = _oneMesh.get_min_point();
		CGeoPoint3D max_p = _oneMesh.get_max_point();
		bbox.lower[0] = min_p.xCoord() - extended_dis;
		bbox.lower[1] = min_p.yCoord() - extended_dis;
		bbox.lower[2] = min_p.zCoord() - extended_dis;
		bbox.upper[0] = max_p.xCoord() + extended_dis;
		bbox.upper[1] = max_p.yCoord() + extended_dis;
		bbox.upper[2] = max_p.zCoord() + extended_dis;

		for (int i : { 0, 1, 2 }) {

			bbox.lower_scale[i] = (INT)(bbox.lower[i] / _interval) - 1;
			bbox.upper_scale[i] = (INT)(bbox.upper[i] / _interval) + 1;
		}

		embree_tool.set_mesh(_oneMesh);
#pragma omp parallel for
		for (int axis0 = 0; axis0 < 3; axis0++)
		{
			set_dexel(axis0, _interval);
			embree_tool.construct_2D_dexel(axis0, _oneMesh, _oneMesh.get_min_point(), dexel_set[axis0]);
		}

		//updateDexelActor_byPolydate();
	}
}

void CTriDexel::setInterval(double _interval)
{
	m_interval_ = _interval;
}

void CTriDexel::set_dexel(int plane_id, double _interval)
{
	int axis1 = (plane_id + 1) % 3;
	int axis2 = (plane_id + 2) % 3;

	int _min_id_h = bbox.lower_scale[axis1];
	int _max_id_h = bbox.upper_scale[axis1];
	int _min_id_v = bbox.lower_scale[axis2];
	int _max_id_v = bbox.upper_scale[axis2];

	dexel_set[plane_id].init_dexel_2d_table(plane_id, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
}

void CTriDexel::set_dexel(float* _boxAA_pt, int* _pixel_3d, float _error, float* _dexelinfo)
{
	int pixel_2d[3] = {0};
	//pixel_2d[0] = _pixel_3d[1] * _pixel_3d[2];
	//pixel_2d[1] = _pixel_3d[2] * _pixel_3d[0];
	//pixel_2d[2] = _pixel_3d[0] * _pixel_3d[1];
	pixel_2d[0] = 0;
	pixel_2d[1] = _pixel_3d[1] * _pixel_3d[2];
	pixel_2d[2] = _pixel_3d[1] * _pixel_3d[2] + _pixel_3d[2] * _pixel_3d[0];

#pragma omp parallel for
	for ( int plane_id = 0; plane_id < 3; plane_id++)
	{
		int axis1 = (plane_id + 1) % 3;
		int axis2 = (plane_id + 2) % 3;

		int _min_id_h = int (_boxAA_pt[axis1] / _error);
		int _max_id_h = int (_boxAA_pt[axis1] / _error) + _pixel_3d[axis1] - 1;
		int _min_id_v = int (_boxAA_pt[axis2] / _error);
		int _max_id_v = int (_boxAA_pt[axis2] / _error) + _pixel_3d[axis2] - 1;

		dexel_set[plane_id].init_dexel_2d_table(plane_id, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _error);

		dexel_set[plane_id].set_dexels(_boxAA_pt, _dexelinfo + 4* pixel_2d[plane_id]);
	}

}

void CTriDexel::set_dexel_from_cudaGDexel3D(cuda::GDexel3D* _cudaDexel)
{

}

void CTriDexel::cutByAnotherTriDexel(std::shared_ptr<CTriDexel> _anotherDexel)
{
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++) {
		//dexel_set[axis0].cutByAnotherDexel(_anotherDexel->dexel_set[axis0]);

		CDexel_2D& cur_dexel = _anotherDexel->dexel_set[axis0];
		dexel_set[axis0].cutByAnotherDexel(cur_dexel);
	}
}

void CTriDexel::cutByAnotherTriDexel(std::shared_ptr<CDexelObjectRaw> _anotherDexel)
{
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++) {

		dexel_set[axis0].cutByAnotherDexel(_anotherDexel);
	}
}

void CTriDexel::addAnotherTriDexel(std::shared_ptr<CTriDexel> _anotherDexel)
{
#pragma omp parallel for
	for (int axis0 = 0; axis0 < 3; axis0++) {
		const int axis1 = (axis0 + 1) % 3;
		const int axis2 = (axis0 + 2) % 3;

		//dexel_set[axis0].cutByAnotherDexel(_anotherDexel->dexel_set[axis0]);

		CDexel_2D& cur_dexel = _anotherDexel->dexel_set[axis0];
		dexel_set[axis0].addAnotherDexel(cur_dexel);
	}
}

std::vector<CGeoPoint3D> CTriDexel::outputResult_PointCloud()
{
	std::vector<CGeoPoint3D> res_output;

	std::vector<CGeoSegment> inOutSegs;
	inOutSegs.clear();

	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);

		int num_all_segs = inOutSegs.size();
		if (num_all_segs > 0)
		{
			for (int i = 0; i < num_all_segs; i++)
			{
				res_output.push_back(inOutSegs[i].getStartPt());
				res_output.push_back(inOutSegs[i].getEndPt());
			}
		}
	}

	return res_output;
}

vtkSmartPointer<vtkActor> CTriDexel::updateDexelActor()
{
	//if (actor_ == nullptr)
	//{
	//	actor_ = vtkActor::New();
	//} 

	actor_ = vtkActor::New();

	std::vector<CGeoSegment> inOutSegs;
	inOutSegs.clear();

	// 测试：祁
	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);
	}
	//dexel_set[0].get_dexel_segments(inOutSegs);

	int num_all_segs = inOutSegs.size();
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3);
		unsigned char red[3] = { 0, 255, 0 };

		//// step1:先把所有的放入点的集合中
		//   必须先设置集合大小
		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
			id_counter++;
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		//// step2:再把line作为数据单元放到cell的集合中
		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
			line->GetPointIds()->SetId(0, 2 * i);
			line->GetPointIds()->SetId(1, 2 * i + 1);
			all_lines->InsertNextCell(line);
		}

		//创建vtkPolyData
		//vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
		polydata->SetPoints(all_points);//指定数据集的几何结构
		polydata->SetLines(all_lines);
		//colors->InsertNextTypedTuple(red);

		//vtkUnsignedCharArray* colors1 = vtkUnsignedCharArray::New();
		//colors1->SetNumberOfComponents(1);
		//colors1->SetName("Colors");
		//colors1->InsertNextTypedTuple(red);
		//polydata->GetCellData()->SetScalars(colors1);

		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputData(polydata);

		actor_->GetProperty()->SetColor(0, 1, 0);
		actor_->GetProperty()->SetPointSize(5);
		actor_->SetMapper(mapper);

		//CAMToolsQiPlugin::renderer_ptr_->AddActor(actor_);
		//CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
	}

	return actor_;
}

void CTriDexel::updateDexelActor_byPolydate()
{
	polydata->DeleteCells();
	std::vector<CGeoSegment> inOutSegs;
	inOutSegs.clear();

	// 测试：祁
	for (int axis0 : { 0, 1, 2 }) {
		dexel_set[axis0].get_dexel_segments(inOutSegs);
	}
	//dexel_set[0].get_dexel_segments(inOutSegs);

	int num_all_segs = inOutSegs.size();
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3);
		unsigned char red[3] = { 255, 255, 255 };

		//// step1:先把所有的放入点的集合中
		//   必须先设置集合大小
		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
			id_counter++;
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		//// step2:再把line作为数据单元放到cell的集合中
		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
			line->GetPointIds()->SetId(0, 2 * i);
			line->GetPointIds()->SetId(1, 2 * i + 1);
			all_lines->InsertNextCell(line);
		}

		//创建vtkPolyData
		polydata->SetPoints(all_points);//指定数据集的几何结构
		polydata->SetLines(all_lines);
		colors->InsertNextTypedTuple(red);
		//polydata->GetCellData()->SetScalars(colors);
		polydata->Modified();
	}
}

//void CTriDexel::set_xy_dexel(double min_x, double max_x, double min_y, double max_y, double _interval)
//{
//	int _min_id_h = (INT) (min_x / _interval);
//	int _max_id_h = (INT) (max_x / _interval);
//	int _min_id_v = (INT) (min_y / _interval);
//	int _max_id_v = (INT) (max_y / _interval);
//
//	dexel_set_xy.init_dexel_2d_table(xy_plane, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
//}
//
//void CTriDexel::set_yz_dexel(double min_y, double max_y, double min_z, double max_z, double _interval)
//{
//	int _min_id_h = (INT)(min_y / _interval);
//	int _max_id_h = (INT)(max_y / _interval);
//	int _min_id_v = (INT)(min_z / _interval);
//	int _max_id_v = (INT)(max_z / _interval);
//
//	dexel_set_yz.init_dexel_2d_table(yz_plane, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
//}
//
//void CTriDexel::set_zx_dexel(double min_z, double max_z, double min_x, double max_x, double _interval)
//{
//	int _min_id_h = (INT)(min_z / _interval);
//	int _max_id_h = (INT)(max_z / _interval);
//	int _min_id_v = (INT)(min_x / _interval);
//	int _max_id_v = (INT)(max_x / _interval);
//
//	dexel_set_zx.init_dexel_2d_table(zx_plane, _min_id_h, _max_id_h, _min_id_v, _max_id_v, _interval);
//}
