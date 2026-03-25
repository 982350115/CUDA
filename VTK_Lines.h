#pragma once
#include "defines_typedef.h"
#include "CGeoSegment.h"
#include "defines_vtk.h"
#include "CRobotMatrix.h"

class VTK_Lines
{
public:
	VTK_Lines();
	~VTK_Lines();

	// 静态显示
	vtkSmartPointer<vtkActor> render(std::vector<CGeoSegment> _segments, vtkRBG _rgb);

	// 动态显示
	vtkSmartPointer<vtkActor> load_lines(std::vector<InfoPosMachineTool>& _segments, vtkRBG _rgb/*, CRobotMatrix& _initial_Mtx*/);
	vtkSmartPointer<vtkActor> load_lines(std::vector<CGeoSegment> _segments, vtkRBG _rgb, CRobotMatrix &_initial_Mtx);
	void                      set_transfer_matrix(CRobotMatrix& _m);

public:
	vtkSmartPointer<vtkActor> actor_segments;

protected:
	CRobotMatrix			  initial_matrix;           // 初始位置相对于零点的矩阵
	CRobotMatrix			  initial_matrix_pinv;      // 初始位置相对于零点的伪逆矩阵
	CRobotMatrix			  current_matrix;           // 当前矩阵
};

