#include "stdafx.h"
#include "defines_vtk.h"
#include "VTK_Coord.h"
#include "CAMToolsQiPlugin.h"
#include "CGeoPoint3D.h"
#include "CGeoVector3D.h"

VTK_Coord::VTK_Coord()
{
	CRobotMatrix tempM;
	//init_frame(tempM);
}

VTK_Coord::VTK_Coord(CRobotMatrix _frame)
{
	CGeoPoint3D op = _frame.GetRobotMatrixPos();
	CGeoVector3D vx = _frame.GetRobotMatrixVecX();
	CGeoVector3D vy = _frame.GetRobotMatrixVecY();
	CGeoVector3D vz = _frame.GetRobotMatrixVecZ();

	vtkSmartPointer<vtkLineSource> lineSourceX = vtkSmartPointer<vtkLineSource>::New();
	lineSourceX->SetPoint1(op.xCoord(), op.yCoord(), op.zCoord());
	lineSourceX->SetPoint2(op.xCoord() + vx.x()*LINE_LEN, op.yCoord() + vx.y()*LINE_LEN, op.zCoord() + vx.z()*LINE_LEN);
	lineSourceX->Update(); // 多线程测试
	vtkSmartPointer<vtkLineSource> lineSourceY = vtkSmartPointer<vtkLineSource>::New();
	lineSourceY->SetPoint1(op.xCoord(), op.yCoord(), op.zCoord());
	lineSourceY->SetPoint2(op.xCoord() + vy.x()*LINE_LEN, op.yCoord() + vy.y()*LINE_LEN, op.zCoord() + vy.z()*LINE_LEN);
	lineSourceY->Update(); // 多线程测试
	vtkSmartPointer<vtkLineSource> lineSourceZ = vtkSmartPointer<vtkLineSource>::New();
	lineSourceZ->SetPoint1(op.xCoord(), op.yCoord(), op.zCoord());
	lineSourceZ->SetPoint2(op.xCoord() + vz.x()*LINE_LEN, op.yCoord() + vz.y()*LINE_LEN, op.zCoord() + vz.z()*LINE_LEN);
	lineSourceZ->Update(); // 多线程测试

	vtkSmartPointer<vtkDataSetMapper> mapperX = vtkSmartPointer<vtkDataSetMapper>::New();
	vtkSmartPointer<vtkDataSetMapper> mapperY = vtkSmartPointer<vtkDataSetMapper>::New();
	vtkSmartPointer<vtkDataSetMapper> mapperZ = vtkSmartPointer<vtkDataSetMapper>::New();
	mapperX->SetInputConnection(lineSourceX->GetOutputPort());
	mapperY->SetInputConnection(lineSourceY->GetOutputPort());
	mapperZ->SetInputConnection(lineSourceZ->GetOutputPort());

	vtkSmartPointer<vtkActor> lineActorX = vtkSmartPointer<vtkActor>::New();
	lineActorX->SetMapper(mapperX);
	vtkSmartPointer<vtkActor> lineActorY = vtkSmartPointer<vtkActor>::New();
	lineActorY->SetMapper(mapperY);
	vtkSmartPointer<vtkActor> lineActorZ = vtkSmartPointer<vtkActor>::New();
	lineActorZ->SetMapper(mapperZ);

	lineActorX->GetProperty()->SetColor(1, 0, 0);
	lineActorY->GetProperty()->SetColor(0, 1, 0);
	lineActorZ->GetProperty()->SetColor(0, 0, 1);

	lineActorX->GetProperty()->SetLineWidth(2);
	lineActorY->GetProperty()->SetLineWidth(2);
	lineActorZ->GetProperty()->SetLineWidth(2);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(lineActorX);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(lineActorY);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(lineActorZ);
}

VTK_Coord::~VTK_Coord()
{
}

void VTK_Coord::init_frame(CRobotMatrix& _frame)
{
	//del_frame();
	set_initial_matrix(_frame);

	CGeoPoint3D op = _frame.GetRobotMatrixPos();
	CGeoVector3D vx = _frame.GetRobotMatrixVecX();
	CGeoVector3D vy = _frame.GetRobotMatrixVecY();
	CGeoVector3D vz = _frame.GetRobotMatrixVecZ();

	vtkSmartPointer<vtkLineSource> lineSourceX = vtkSmartPointer<vtkLineSource>::New();
	lineSourceX->SetPoint1(op.xCoord(), op.yCoord(), op.zCoord());
	lineSourceX->SetPoint2(op.xCoord() + vx.x()*LINE_LEN, op.yCoord() + vx.y()*LINE_LEN, op.zCoord() + vx.z()*LINE_LEN);
	lineSourceX->Update(); // 多线程测试
	vtkSmartPointer<vtkLineSource> lineSourceY = vtkSmartPointer<vtkLineSource>::New();
	lineSourceY->SetPoint1(op.xCoord(), op.yCoord(), op.zCoord());
	lineSourceY->SetPoint2(op.xCoord() + vy.x()*LINE_LEN, op.yCoord() + vy.y()*LINE_LEN, op.zCoord() + vy.z()*LINE_LEN);
	lineSourceY->Update(); // 多线程测试
	vtkSmartPointer<vtkLineSource> lineSourceZ = vtkSmartPointer<vtkLineSource>::New();
	lineSourceZ->SetPoint1(op.xCoord(), op.yCoord(), op.zCoord());
	lineSourceZ->SetPoint2(op.xCoord() + vz.x()*LINE_LEN, op.yCoord() + vz.y()*LINE_LEN, op.zCoord() + vz.z()*LINE_LEN);
	lineSourceZ->Update(); // 多线程测试

	vtkSmartPointer<vtkDataSetMapper> mapperX = vtkSmartPointer<vtkDataSetMapper>::New();
	vtkSmartPointer<vtkDataSetMapper> mapperY = vtkSmartPointer<vtkDataSetMapper>::New();
	vtkSmartPointer<vtkDataSetMapper> mapperZ = vtkSmartPointer<vtkDataSetMapper>::New();
	mapperX->SetInputConnection(lineSourceX->GetOutputPort());
	mapperY->SetInputConnection(lineSourceY->GetOutputPort());
	mapperZ->SetInputConnection(lineSourceZ->GetOutputPort());

	lineActorX = vtkSmartPointer<vtkActor>::New();
	lineActorX->SetMapper(mapperX);
	lineActorY = vtkSmartPointer<vtkActor>::New();
	lineActorY->SetMapper(mapperY);
	lineActorZ = vtkSmartPointer<vtkActor>::New();
	lineActorZ->SetMapper(mapperZ);

	lineActorX->GetProperty()->SetColor(1, 0, 0);
	lineActorY->GetProperty()->SetColor(0, 1, 0);
	lineActorZ->GetProperty()->SetColor(0, 0, 1);

	lineActorX->GetProperty()->SetLineWidth(LINE_WID);
	lineActorY->GetProperty()->SetLineWidth(LINE_WID);
	lineActorZ->GetProperty()->SetLineWidth(LINE_WID);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(lineActorX);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(lineActorY);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(lineActorZ);
}

void VTK_Coord::del_frame()
{
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(lineActorX);
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(lineActorY);
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(lineActorZ);
}

void VTK_Coord::set_matrix(CRobotMatrix& _global_m)
{
	//CRobotMatrix mm = _global_m;
	CRobotMatrix mm = initial_matrix.get_inverse_matrix();
	mm = mm * _global_m;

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

	lineActorX->SetUserMatrix(m_vtk);
	lineActorY->SetUserMatrix(m_vtk);
	lineActorZ->SetUserMatrix(m_vtk);

	//update_module();
}

void VTK_Coord::trans_matrix(CRobotMatrix& _m)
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

	lineActorX->SetUserMatrix(m_vtk);
	lineActorY->SetUserMatrix(m_vtk);
	lineActorZ->SetUserMatrix(m_vtk);
}

void VTK_Coord::set_arrow_length(double _len)
{
	LINE_LEN = _len;
}

void VTK_Coord::set_arrow_width(double _wid)
{
	LINE_WID = _wid;
}

void VTK_Coord::set_initial_matrix(CRobotMatrix& _im)
{
	initial_matrix = _im;
	initial_matrix_pinv = initial_matrix.get_inverse_matrix();
	current_matrix = initial_matrix;
}

void VTK_Coord::set_visibility(bool if_visiable)
{
	lineActorX->SetVisibility(if_visiable);
	lineActorY->SetVisibility(if_visiable);
	lineActorZ->SetVisibility(if_visiable);
}

void VTK_Coord::update()
{
	//CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
}
