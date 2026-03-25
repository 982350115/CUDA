#include "stdafx.h"
#include "CGeoTriangle.h"

CGeoTriangle::CGeoTriangle(CGeoPoint3D _p1, CGeoPoint3D _p2, CGeoPoint3D _p3)
{
	p1 = _p1;
	p2 = _p2;
	p3 = _p3;
	center.SetCoord((_p1.xCoord()+ _p2.xCoord() + _p3.xCoord()) / 3, (_p1.yCoord() + _p2.yCoord() + _p3.yCoord()) / 3, (_p1.zCoord() + _p2.zCoord() + _p3.zCoord()) / 3);
}

CGeoTriangle::~CGeoTriangle()
{

}

void CGeoTriangle::setTriangle(CGeoPoint3D _p1, CGeoPoint3D _p2, CGeoPoint3D _p3)
{
	p1 = _p1;
	p2 = _p2;
	p3 = _p3;
}


//------------------------------------------------------------------------------------------------------------------------------

void CGeoTriangles::pushBack(CGeoTriangle _oneTri)
{
	trangles.push_back(_oneTri);
}

void CGeoTriangles::pushBack(std::vector<CGeoTriangle>& _Tris)
{
	int num = _Tris.size();

	for (int i = 0; i < num; i++)
	{
		trangles.push_back(_Tris.at(i));
	}
}

void CGeoTriangles::clear()
{
	trangles.clear();
}

vtkSmartPointer<vtkActor> CGeoTriangles::render(vtkRBG _rgb)
{
	//std::vector<fcl::Vector3d> all_vertices;
	//std::vector<fcl::Triangle> all_triangles;
	//int all_triangles_num = 0;

	//for (unsigned int i = 0; i < meshes.size(); i++)
	//{
	//	std::vector<fcl::Vector3d> vertices = meshes[i].vertices;
	//	std::vector<fcl::Triangle> triangles = meshes[i].indices;

	//	for (int j = 0; j < vertices.size(); j++)
	//	{
	//		all_vertices.push_back(vertices[j]);
	//	}

	//	all_triangles_num += meshes[i].indices.size();

	//	for (int k = 0; k < triangles.size(); k++)
	//	{
	//		all_triangles.push_back(triangles[k]);
	//	}
	//}

	//actor_stlMesh = vtkActor::New();

	//vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	//vtkSmartPointer<vtkCellArray>		  stl_cell = vtkSmartPointer<vtkCellArray>::New();
	//vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
	//colors->SetNumberOfComponents(3);

	////// step1:先把所有的放入点的集合中
	//int num_vert = all_vertices.size();
	////   必须先设置集合大小
	//all_points->SetNumberOfPoints(num_vert);
	//for (int i = 0; i < num_vert; i++)
	//{
	//	all_points->SetPoint(i, all_vertices[i].x(), all_vertices[i].y(), all_vertices[i].z()); // 将坐标存储进点类中
	//}

	////// step2:再把line作为数据单元放到cell的集合中
	//stl_cell->SetNumberOfCells(all_triangles.size());
	//for (int i = 0; i < all_triangles.size(); i++)
	//{
	//	int id1 = all_triangles[i][0];
	//	int id2 = all_triangles[i][1];
	//	int id3 = all_triangles[i][2];
	//	vtkSmartPointer<vtkTriangleStrip> triangleStrip = vtkSmartPointer<vtkTriangleStrip>::New();
	//	triangleStrip->GetPointIds()->SetNumberOfIds(3);
	//	triangleStrip->GetPointIds()->SetId(0, id1);
	//	triangleStrip->GetPointIds()->SetId(1, id2);
	//	triangleStrip->GetPointIds()->SetId(2, id3);
	//	stl_cell->InsertNextCell(triangleStrip);
	//}

	////创建vtkPolyData
	//vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
	//polydata->SetPoints(all_points);//指定数据集的几何结构
	//polydata->SetStrips(stl_cell);
	////colors->InsertNextTypedTuple(red);

	//vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	//mapper->SetInputData(polydata);

	//actor_stlMesh->GetProperty()->SetColor(_rgb.R, _rgb.G, _rgb.B);
	//actor_stlMesh->GetProperty()->SetPointSize(5);
	//actor_stlMesh->SetMapper(mapper);

	return actor_stlMesh;
}

void CGeoTriangles::update_byPolydate()
{

}