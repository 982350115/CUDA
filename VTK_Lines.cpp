#include "stdafx.h"
#include "VTK_Lines.h"
#include "CAMToolsQiPlugin.h"

VTK_Lines::VTK_Lines()
{
	actor_segments = vtkSmartPointer<vtkActor>::New();
}

VTK_Lines::~VTK_Lines()
{

}

vtkSmartPointer<vtkActor> VTK_Lines::render(std::vector<CGeoSegment> _segments, vtkRBG _rgb)
{
	actor_segments = vtkActor::New();

	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  all_lines  = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colors     = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colors->SetNumberOfComponents(3);
	unsigned char red[3] = { 255, 255, 255 };

	//// step1:先把所有的放入点的集合中
	int num_seg = _segments.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_seg* 2);
	for (int i = 0; i < num_seg; i++)
	{
		CGeoPoint3D p0 = _segments[i].getStartPt();
		CGeoPoint3D p1 = _segments[i].getEndPt();
		all_points->SetPoint(2 * i    , p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
		all_points->SetPoint(2 * i + 1, p1.xCoord(), p1.yCoord(), p1.zCoord()); 
	}

	//// step2:再把line作为数据单元放到cell的集合中
	all_lines->SetNumberOfCells(num_seg);
	for (int i = 0; i < num_seg; i++)
	{
		vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
		line->GetPointIds()->SetId(0, i);
		line->GetPointIds()->SetId(1, i);
		all_lines->InsertNextCell(line);
	}

	//创建vtkPolyData
	vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
	polydata->SetPoints(all_points);//指定数据集的几何结构
	polydata->SetLines(all_lines);
	colors->InsertNextTypedTuple(red);
	//polydata->GetCellData()->SetScalars(colors);

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(polydata);

	actor_segments->GetProperty()->SetColor(0, 0, 1);
	actor_segments->GetProperty()->SetPointSize(5);
	actor_segments->SetMapper(mapper);

	//CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();

	return actor_segments;
}

vtkSmartPointer<vtkActor> VTK_Lines::load_lines(std::vector<CGeoSegment> _segments, vtkRBG _rgb, CRobotMatrix& _initial_Mtx)
{
	// 坐标
	initial_matrix = _initial_Mtx;
	initial_matrix_pinv = initial_matrix.get_inverse_matrix();
	current_matrix = _initial_Mtx;

	// 显示
	actor_segments = vtkActor::New();

	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  all_lines  = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colors     = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colors->SetNumberOfComponents(3);
	unsigned char red[3] = { 255, 255, 255 };

	//// step1:先把所有的放入点的集合中
	int num_seg = _segments.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_seg * 2);
	for (int i = 0; i < num_seg; i++)
	{
		CGeoPoint3D p0 = _segments[i].getStartPt();
		CGeoPoint3D p1 = _segments[i].getEndPt();
		all_points->SetPoint(2 * i, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
		all_points->SetPoint(2 * i + 1, p1.xCoord(), p1.yCoord(), p1.zCoord());
	}

	//// step2:再把line作为数据单元放到cell的集合中
	all_lines->SetNumberOfCells(num_seg);
	for (int i = 0; i < num_seg; i++)
	{
		vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
		line->GetPointIds()->SetId(0, i);
		line->GetPointIds()->SetId(1, i);
		all_lines->InsertNextCell(line);
	}

	//创建vtkPolyData
	vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
	polydata->SetPoints(all_points);//指定数据集的几何结构
	polydata->SetLines(all_lines);
	colors->InsertNextTypedTuple(red);

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(polydata);

	actor_segments->GetProperty()->SetColor(0, 0, 1);
	actor_segments->GetProperty()->SetPointSize(5);
	actor_segments->SetMapper(mapper);

	//CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();

	return actor_segments;
}

vtkSmartPointer<vtkActor> VTK_Lines::load_lines(std::vector<InfoPosMachineTool>& _segments, vtkRBG _rgb/*, CRobotMatrix& _initial_Mtx*/)
{
	// 显示
	actor_segments = vtkActor::New();

	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  aPolyline = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colors->SetNumberOfComponents(3);
	unsigned char red[3] = { 255, 255, 255 };

	//// step1:先把所有的放入点的集合中
	int num_seg = _segments.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_seg);
	for (int i = 0; i < num_seg; i++)
	{
		all_points->SetPoint(i, _segments.at(i).info[0], _segments.at(i).info[1], _segments.at(i).info[2]); // 将坐标存储进点类中
	}

	//// step2:再把line作为数据单元放到cell的集合中
	vtkSmartPointer<vtkPolyLine> polyLine = vtkSmartPointer<vtkPolyLine>::New();
	polyLine->GetPointIds()->SetNumberOfIds(num_seg);
	for (unsigned int i = 0; i < num_seg; i++)
	{
		polyLine->GetPointIds()->SetId(i, i);
	}

	aPolyline->InsertNextCell(polyLine);
	
	//创建vtkPolyData
	vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
	polydata->SetPoints(all_points);//指定数据集的几何结构
	polydata->SetLines(aPolyline);
	colors->InsertNextTypedTuple(red);

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(polydata);

	actor_segments->GetProperty()->SetColor(0, 0, 1);
	actor_segments->GetProperty()->SetPointSize(5);
	actor_segments->SetMapper(mapper);

	return actor_segments;
}

void VTK_Lines::set_transfer_matrix(CRobotMatrix& _m)
{
	CRobotMatrix mm = initial_matrix * _m;
	mm = mm * initial_matrix_pinv;

	vtkSmartPointer<vtkMatrix4x4> m_vtk = vtkSmartPointer<vtkMatrix4x4>::New();

	CGeoVector3D v0_colum = mm.GetRobotMatrixVecX();
	m_vtk->SetElement(0, 0, v0_colum.x());
	m_vtk->SetElement(1, 0, v0_colum.y());
	m_vtk->SetElement(2, 0, v0_colum.z());
	m_vtk->SetElement(3, 0, 0);

	CGeoVector3D v1_colum = mm.GetRobotMatrixVecY();
	m_vtk->SetElement(0, 1, v1_colum.x());
	m_vtk->SetElement(1, 1, v1_colum.y());
	m_vtk->SetElement(2, 1, v1_colum.z());
	m_vtk->SetElement(3, 1, 0);

	CGeoVector3D v2_colum = mm.GetRobotMatrixVecZ();
	m_vtk->SetElement(0, 2, v2_colum.x());
	m_vtk->SetElement(1, 2, v2_colum.y());
	m_vtk->SetElement(2, 2, v2_colum.z());
	m_vtk->SetElement(3, 2, 0);

	CGeoPoint3D v3_colum = mm.GetRobotMatrixPos();
	m_vtk->SetElement(0, 3, v3_colum.xCoord());
	m_vtk->SetElement(1, 3, v3_colum.yCoord());
	m_vtk->SetElement(2, 3, v3_colum.zCoord());
	m_vtk->SetElement(3, 3, 1);

	actor_segments->SetUserMatrix(m_vtk);

	//CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
	//module_obj->transBVHModel_obj(_m);
}