#pragma once
#include "vtkAxesActor.h"
#include "CRobotMatrix.h"
//#include "robot_module.h"

class VTK_Coord //: public robot_module
{
public:
	VTK_Coord();
	VTK_Coord(CRobotMatrix _frame);
	~VTK_Coord();
	
	void init_frame(CRobotMatrix& _frame);
	void del_frame();
	void set_matrix(CRobotMatrix& _global_m);
	void set_arrow_length(double _len);
	void set_arrow_width(double _wid);
	void trans_matrix(CRobotMatrix& _m);
	void set_visibility(bool if_visiable);
	void update();

	vtkSmartPointer<vtkActor> lineActorX = nullptr;
	vtkSmartPointer<vtkActor> lineActorY = nullptr;
	vtkSmartPointer<vtkActor> lineActorZ = nullptr;

	//vtkSmartPointer<vtkMatrix4x4>  vtk_matrix_ptr     = nullptr;
	//vtkSmartPointer<vtkAxesActor>  actor_coord_frame  = nullptr;

private:
	void set_initial_matrix(CRobotMatrix& _im);
	CRobotMatrix initial_matrix;           // 初始位置相对于零点的矩阵
	CRobotMatrix initial_matrix_pinv;      // 初始位置相对于零点的伪逆矩阵
	CRobotMatrix current_matrix;           // 当前矩阵

	double LINE_LEN = 300.0;
	double LINE_WID = 5.0;
};

typedef std::shared_ptr<VTK_Coord> PTR_vtkCoord;

