#include "stdafx.h"
#include "CGPolyline.h"

CGPolyline::CGPolyline()
{
	one_block.clear();
}

CGPolyline::~CGPolyline()
{

}

void CGPolyline::offset_normal(double _dis)
{
	int num = one_block.size();
	for (int i = 0; i < num; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			one_block[i].info[j] = one_block[i].info[j] + one_block[i].info[3+j] * _dis;
		}
	}
}

vtkSmartPointer<vtkActor> CGPolyline::CreatShape(double _r, double _g, double _b)
{
	int num = one_block.size();

	// 绘制点
	vtkSmartPointer<vtkPoints>     linePts = vtkSmartPointer<vtkPoints>::New();
	linePts->SetNumberOfPoints(num);
	for (int i = 0; i < num; i++)
	{
		linePts->SetPoint(i, one_block[i].info[0], one_block[i].info[1], one_block[i].info[2]); // 起点坐标
	}

	vtkSmartPointer<vtkPolyLine> polyLine = vtkSmartPointer<vtkPolyLine>::New();
	polyLine->GetPointIds()->SetNumberOfIds(linePts->GetNumberOfPoints());
	for (int i = 0; i < linePts->GetNumberOfPoints(); i++)
	{
		polyLine->GetPointIds()->SetId(i, i);
	}

	vtkSmartPointer<vtkCellArray> cells = vtkSmartPointer<vtkCellArray>::New();
	cells->InsertNextCell(polyLine);

	// 绘制
	vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
	polyData->SetLines(cells); // 将线段添加到PolyData中
	polyData->SetPoints(linePts);//指定数据集的几何结构

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(polyData);

	// 创建一个Actor并设置其映射
	actor_ = vtkSmartPointer<vtkActor>::New();
	actor_->SetMapper(mapper);
	actor_->GetProperty()->SetColor(_r, _g, _b); // 设置颜色为红色

	return actor_;
}

void CGPolyline::CreatePolyShape(vtkAppendPolyData* _mapper)
{
	int num = one_block.size();

	// 绘制点
	vtkSmartPointer<vtkPoints>     linePts = vtkSmartPointer<vtkPoints>::New();
	linePts->SetNumberOfPoints(num);
	for (int i = 0; i < num; i++)
	{
		linePts->SetPoint(i, one_block[i].info[0], one_block[i].info[1], one_block[i].info[2]); // 起点坐标
	}

	vtkSmartPointer<vtkPolyLine> polyLine = vtkSmartPointer<vtkPolyLine>::New();
	polyLine->GetPointIds()->SetNumberOfIds(linePts->GetNumberOfPoints());
	for (int i = 0; i < linePts->GetNumberOfPoints(); i++)
	{
		polyLine->GetPointIds()->SetId(i, i);
	}

	vtkSmartPointer<vtkCellArray> cells = vtkSmartPointer<vtkCellArray>::New();
	cells->InsertNextCell(polyLine);

	// 绘制
	vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
	polyData->SetLines(cells); // 将线段添加到PolyData中
	polyData->SetPoints(linePts);//指定数据集的几何结构

	_mapper->SetInputData(polyData);
}

void CGPolyline::interpolate(InfoPosMachineToolBlock& _path_, double err)
{

}