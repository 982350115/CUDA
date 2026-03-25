#pragma once
#include "CGeoPoint3D.h"
#include "defines_vtk.h"

class CBVHNode
{
public:
	CBVHNode();
	~CBVHNode();

	// 成员
	std::shared_ptr<CBVHNode> m_left  = nullptr;
	std::shared_ptr<CBVHNode> m_right = nullptr;

	CGeoPoint3D box_min;		  // 包围盒
	CGeoPoint3D box_max;

	int number_nodes = 0;
	int index_node   = 0;         // 叶子节点在类CGeoMesh成员std::vector<faceIndex> m_indices;中的索引信息

	vtkSmartPointer<vtkActor> render();

};


