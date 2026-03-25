#include "stdafx.h"
#include "CBVHNode.h"
#include "CAMToolsQiPlugin.h"

CBVHNode::CBVHNode()
{

}

CBVHNode::~CBVHNode()
{

}

vtkSmartPointer<vtkActor> CBVHNode::render()
{
	int numberpoints = 8;

	vtkSmartPointer<vtkActor> res_actor = vtkActor::New();

	double ax = box_min.xCoord(); double ay = box_min.yCoord(); double az = box_min.zCoord();
	double bx = box_max.xCoord(); double by = box_max.yCoord(); double bz = box_max.zCoord();

	float x[8][3] = { { ax, ay, az }, { bx, ay, az }, { bx, ay, bz }, { ax, ay, bz }, { ax, by, az }, { bx, by, az }, { bx, by, bz }, { ax, by, bz } };

	//4个面片，每个面片由3个点构成
	vtkIdType pts[6][4] = { { 0, 1, 2, 3 }, { 4, 5, 6, 7 }, { 2, 3, 7, 6 }, { 1, 0, 4, 5 }, { 0, 4, 7, 3 }, { 1, 2, 6, 5 } };
	//concrete dataset represents vertices, lines, polygons, and triangle strips，   这是文档里的描述，已经比较清楚了。
	vtkSmartPointer<vtkPolyData> cube = vtkSmartPointer<vtkPolyData>::New();
	//这个用来保存，我们所说的 点之间的拓扑结构，因为根据VTK的流程 ，我们必须这么做，一步步打包。
	vtkSmartPointer<vtkCellArray> polys = vtkSmartPointer<vtkCellArray>::New();
	//这个是关于颜色的属性值，在这里不做重点介绍。
	vtkSmartPointer<vtkFloatArray> scalars = vtkSmartPointer<vtkFloatArray>::New();
	//还是同样的道理，因为我们是用自己定义的点，不是用VTK里面的 vtksphere,vtkcone等 source，所以必须把点放到vtkPoints里
	vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
	//把我们定义好的点，放到points里，这里的i 才是真正的索引，如果我们的循环从i=8开始
	//真正的点的索引，以及cell中引用的，将会跟这个索引一致

	//对点进行编码，按照0 1 2 3
	for (int i = 0; i < numberpoints; i++)//将点出入到点集容器中
	{
		points->InsertPoint(i, x[i]);
	}
	//插入点的拓扑结构，

	//6个面片，每个面片由4个点
	for (int i = 0; i < 6; i++)
	{
		polys->InsertNextCell(4, pts[i]);
	}
	for (int i = 0; i < 8; i++)
	{
		scalars->InsertTuple1(i, i);
	}
	//接下来就开始了VTK的pipeline流程。
	cube->SetPoints(points);
	cube->SetPolys(polys);
	cube->GetPointData()->SetScalars(scalars);

	////以前photoshop的时候画一个立方体，会在周围再画上边框，这样会感觉更饱满一些。。。
	//vtkSmartPointer<vtkExtractEdges> extract = vtkSmartPointer<vtkExtractEdges>::New();
	//extract->SetInputData(cube);
	//vtkSmartPointer<vtkPolyDataMapper> mapEdges = vtkSmartPointer<vtkPolyDataMapper>::New();
	//mapEdges->SetInputConnection(extract->GetOutputPort());
	//mapEdges->SetScalarVisibility(0);
	//vtkActor* edgeActor = vtkActor::New();
	//edgeActor->SetMapper(mapEdges);
	//edgeActor->VisibilityOn();

	vtkSmartPointer<vtkPolyDataMapper> cubeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	cubeMapper->SetInputData(cube);
	cubeMapper->SetScalarRange(0, 1);

	//res_actor->SetPosition(ax, ay, az);
	res_actor->SetMapper(cubeMapper);
	res_actor->GetProperty()->SetOpacity(0.3);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(res_actor);

	if (m_left != nullptr)
	{
		m_left->render();
	}

	if (m_right != nullptr)
	{
		m_right->render();
	}


	return res_actor;
}