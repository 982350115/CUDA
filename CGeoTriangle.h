#pragma once
#include "CGeoPoint3D.h"

class CGeoTriangle
{
public:
	CGeoTriangle(CGeoPoint3D _p1, CGeoPoint3D _p2, CGeoPoint3D _p3);
	~CGeoTriangle();

	// 初始化
	void        setTriangle(CGeoPoint3D _p1, CGeoPoint3D _p2, CGeoPoint3D _p3);

	// 方法
	CGeoPoint3D getCenter() { return center; }

private:
	CGeoPoint3D p1; 
	CGeoPoint3D p2; 
	CGeoPoint3D p3;
	CGeoPoint3D center; // 三角面片中心点
};


class CGeoTriangles
{
public:
	CGeoTriangles() {};
	~CGeoTriangles() {};

	// 初始化
	void pushBack(CGeoTriangle _oneTri);
	void pushBack(std::vector<CGeoTriangle>& _Tris);
	void clear();

	// 方法
	vtkSmartPointer<vtkActor> render(vtkRBG _rgb);
	void					  update_byPolydate();

private:
	std::vector<CGeoTriangle>    trangles;

	vtkSmartPointer<vtkPolyData> polydata;
	vtkSmartPointer<vtkActor>    actor_stlMesh = nullptr;
};
