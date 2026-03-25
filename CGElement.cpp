#include "stdafx.h"
#include "CGElement.h"
#include "CGeoVector3D.h"
#include "CNCInterpolate.h"

CGElement::CGElement() :status(), sentence(" ") {}
CGElement::~CGElement() {}

QString CGElement::Sentence()
{
	return this->sentence;
}

CGStatus CGElement::Status()
{
	return this->status;
}

int  CGElement::LineId()
{
	return this->status.lineID;
}

void CGElement::setSentence(QString sentence)
{
	this->sentence = sentence;
}

void CGElement::setStatus(CGStatus status)
{
	this->status = status;
}

void CGElement::setLineId(int _id)
{
	this->status.lineID = _id;
}

/************************************************/
CGNoShape::CGNoShape() { if_shape = false; }
CGNoShape::~CGNoShape() {}

CGShape::CGShape()  { if_shape = true; }
CGShape::~CGShape() {}

CGPos6 CGShape::Start()
{
	return this->start;
}

CGPos6 CGShape::End()
{
	return this->end;
}

void CGShape::setStart(CGPos6 start)
{
	this->start = start;
}

void CGShape::setEnd(CGPos6 end)
{
	this->end = end;
}

void CGShape::setStartRef(CGPos6 ref)
{
	this->start = ref;
	//this->start.if_ref = true;
	this->start.G_frame_id = 0;
}

void CGShape::setEndRef(CGPos6 ref)
{
	this->end = ref;
	//this->end.if_ref = true;
	this->end.G_frame_id = 0;
}
/************************************************/

CGLine::CGLine() {}
CGLine::~CGLine() {}

vtkSmartPointer<vtkActor> CGLine::CreatShape(double _r, double _g, double _b)
{
	// 绘制点
	vtkSmartPointer<vtkPoints>     linePts = vtkSmartPointer<vtkPoints>::New();
	linePts->SetNumberOfPoints(2);
	linePts->SetPoint(0, start.p[0], start.p[1], start.p[2]); // 起点坐标
	linePts->SetPoint(1, end.p[0], end.p[1], end.p[2]); // 终点坐标
	vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
	line->GetPointIds()->SetId(0, 0);
	line->GetPointIds()->SetId(1, 1);
	vtkSmartPointer<vtkCellArray> lineCell = vtkSmartPointer<vtkCellArray>::New();
	lineCell->InsertNextCell(line);

	// 绘制
	vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
	polyData->SetLines(lineCell); // 将线段添加到PolyData中
	polyData->SetPoints(linePts);//指定数据集的几何结构

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(polyData);
	
	// 创建一个Actor并设置其映射
	actor_ = vtkSmartPointer<vtkActor>::New();
	actor_->SetMapper(mapper);
	actor_->GetProperty()->SetColor(_r, _g, _b); // 设置颜色为红色

	return actor_;
}

void CGLine::CreatePolyShape(vtkAppendPolyData* _mapper)
{
	vtkSmartPointer<vtkPoints>     linePts = vtkSmartPointer<vtkPoints>::New();
	linePts->SetNumberOfPoints(2);
	linePts->SetPoint(0, start.p[0], start.p[1], start.p[2]); // 起点坐标
	linePts->SetPoint(1, end.p[0], end.p[1], end.p[2]); // 终点坐标
	vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
	line->GetPointIds()->SetId(0, 0);
	line->GetPointIds()->SetId(1, 1);
	vtkSmartPointer<vtkCellArray> lineCell = vtkSmartPointer<vtkCellArray>::New();
	lineCell->InsertNextCell(line);

	// 绘制
	vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
	polyData->SetLines(lineCell); // 将线段添加到PolyData中
	polyData->SetPoints(linePts);//指定数据集的几何结构

	_mapper->AddInputData(polyData);
}

void CGLine::offset_normal(double _dis)
{
	CGPos6 pos_s = Start();
	CGPos6 pos_e = End();

	for (int i = 0; i < 3; i++)
	{
		pos_s.p[i] = pos_s.p[i] + pos_s.v[i] * _dis;
		pos_e.p[i] = pos_e.p[i] + pos_e.v[i] * _dis;
	}
}

void CGLine::interpolate(InfoPosMachineToolBlock& _path_, double err)
{
	//err = 2.0;

	//////////////////////////////////////////////////////////////////////////////////////////////////
	////                                      无插补
	//////////////////////////////////////////////////////////////////////////////////////////////////
	CGPos6 pos_s = Start();
	CGPos6 pos_e = End();

	InfoPosMachineTool startPos, endPos;
	startPos.setPos(pos_s);
	if (startPos.G_frame_id != 0)
	{
		startPos.transPos(this->Status().local_frame);// 重要：插补后计算G68.2的坐标变换
	}
	
	endPos.setPos(pos_e);
	if (endPos.G_frame_id != 0)
	{
		endPos.transPos(this->Status().local_frame);// 重要：插补后计算G68.2的坐标变换
	}

	_path_.one_block.push_back(startPos);
	_path_.one_block.push_back(endPos);
	_path_.Gcode_type = 1;

	//////////////////////////////////////////////////////////////////////////////////////////////////
	////                                      插补
	//////////////////////////////////////////////////////////////////////////////////////////////////
	
	//CGPos6 pos_s = Start();
	//CGPos6 pos_e = End();

	//InfoPosMachineTool startPos, endPos;
	//startPos.setPos(pos_s);
	//endPos.setPos(pos_e);

	//if (startPos.G_frame_id == 0  || endPos.G_frame_id == 0)
	//{
	//	if (startPos.G_frame_id != 0)
	//	{
	//		startPos.transPos(this->Status().local_frame);// 重要：插补后计算G68.2的坐标变换
	//	}

	//	if (endPos.G_frame_id != 0)
	//	{
	//		endPos.transPos(this->Status().local_frame);// 重要：插补后计算G68.2的坐标变换
	//	}

	//	_path_.one_block.push_back(startPos);
	//	_path_.one_block.push_back(endPos);
	//}
	//else if (startPos.G_frame_id != 0 && endPos.G_frame_id != 0)
	//{
	//	int elem_axis = this->Status().planeID;         //x位置 p[axis1] 其中 
	//	int elem_axis1 = (elem_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	//	int elem_axis2 = (elem_axis + 2) % 3;

	//	double dis = sqrt((endPos.info[elem_axis1] - startPos.info[elem_axis1]) * (endPos.info[elem_axis1] - startPos.info[elem_axis1]) + (endPos.info[elem_axis2] - startPos.info[elem_axis2]) * (endPos.info[elem_axis2] - startPos.info[elem_axis2]));
	//	int interp_num = (INT)(dis / err) + 1;
	//	InfoPosMachineTool step;

	//	for (int i = 0; i < 9; i++)
	//	{
	//		step.info[i] = (endPos.info[i] - startPos.info[i]) / (double)interp_num;
	//	}

	//	InfoPosMachineTool start;
	//	start.setPos(pos_s);

	//	for (int i = 0; i < interp_num + 1; i++)
	//	{
	//		InfoPosMachineTool onePos;

	//		for (int j = 0; j < 9; j++)
	//		{
	//			onePos.info[j] = start.info[j] + step.info[j] * i;
	//			onePos.G_frame_id = start.G_frame_id;
	//		}

	//		// 重要：插补后计算G68.2的坐标变换
	//		onePos.transPos(this->Status().local_frame);

	//		_path_.one_block.push_back(onePos);
	//	}
	//}

}

CGArc::CGArc() { is_arc = true; }
CGArc::~CGArc() {}

CGPos3 CGArc::Centre()
{
	return this->centre;
}

void CGArc::setCentre(CGPos3 centre)
{
	this->centre = centre;
}

bool CGArc::ifEntireCircle()
{
	CGPos6 ps = Start();
	CGPos6 pe = End();

	bool res = ps.ifSamePosition(pe);
	return res;
}

vtkSmartPointer<vtkActor> CGArc::CreatShape(double _r, double _g, double _b)
{
	_r = 0;  
	_g = 0; 
	_b = 255;

	vtkSmartPointer<vtkArcSource> arcSource = vtkSmartPointer<vtkArcSource>::New();
	arcSource->SetCenter(centre.p[0], centre.p[1], centre.p[2]);	// 圆弧的中心点
	arcSource->SetPoint1(start.p[0], start.p[1], start.p[2]);	    // 圆弧的起点
	arcSource->SetPoint2(end.p[0], end.p[1], end.p[2]);         	// 圆弧的终点
	arcSource->SetResolution(50);			                        // 设置圆弧的分段数

	// 将圆弧转换为多边形数据
	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(arcSource->GetOutputPort());

	// 创建一个Actor并设置其映射
	actor_ = vtkSmartPointer<vtkActor>::New();
	actor_->SetMapper(mapper);
	actor_->GetProperty()->SetColor(_r, _g, _b);

	return actor_;
}

void CGArc::CreatePolyShape(vtkAppendPolyData* _mapper)
{
	vtkSmartPointer<vtkArcSource> arcSource = vtkSmartPointer<vtkArcSource>::New();
	arcSource->SetCenter(centre.p[0], centre.p[1], centre.p[2]);	// 圆弧的中心点
	arcSource->SetPoint1(start.p[0], start.p[1], start.p[2]);	    // 圆弧的起点
	arcSource->SetPoint2(end.p[0], end.p[1], end.p[2]);         	// 圆弧的终点
	arcSource->SetResolution(50);			                        // 设置圆弧的分段数

	// 将圆弧转换为多边形数据
	_mapper->AddInputConnection(arcSource->GetOutputPort());

}

void CGArc::offset_normal(double _dis)
{
	CGPos6 pos_s = Start();
	CGPos6 pos_e = End();
	CGPos3 pos_c = Centre();

	for (int i = 0; i < 3; i++)
	{
		pos_s.p[i] = pos_s.p[i] + pos_s.v[i] * _dis;
		pos_e.p[i] = pos_e.p[i] + pos_e.v[i] * _dis;
		pos_c.p[i] = pos_c.p[i] + pos_s.v[i] * _dis;
	}
}

void CGArc::interpolate(InfoPosMachineToolBlock& _path_, double err)
{
	////////////// 插补代码

	CGPos6 pos_s = Start();
	CGPos6 pos_e = End();
	CGPos3 pos_c = Centre();

	int elem_axis = this->Status().planeID;         //x位置 p[axis1] 其中 
	int elem_axis1 = (elem_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem_axis2 = (elem_axis + 2) % 3;

	int ifAcw = this->Status().isAcw;

	CNCInterpolate interp_tool;
	std::vector<CGeoVector3D> res = interp_tool.Interpolate(pos_s, pos_e, pos_c, elem_axis, ifAcw, err);
	_path_.GCode_info = interp_tool.extractInfo(pos_s, pos_e, pos_c, elem_axis, ifAcw);

	int interp_num = res.size();

	InfoPosMachineTool step;
	step.info[0] = (pos_e.p[0] - pos_s.p[0]) / (double)interp_num;
	step.info[1] = (pos_e.p[1] - pos_s.p[1]) / (double)interp_num;
	step.info[2] = (pos_e.p[2] - pos_s.p[2]) / (double)interp_num;
	step.info[3] = (pos_e.v[0] - pos_s.v[0]) / (double)interp_num;
	step.info[4] = (pos_e.v[1] - pos_s.v[1]) / (double)interp_num;
	step.info[5] = (pos_e.v[2] - pos_s.v[2]) / (double)interp_num;
	step.info[6] = (pos_e.a - pos_s.a) / (double)interp_num;
	step.info[7] = (pos_e.b - pos_s.b) / (double)interp_num;
	step.info[8] = (pos_e.c - pos_s.c) / (double)interp_num;

	InfoPosMachineTool start;
	start.info[0] = pos_s.p[0];
	start.info[1] = pos_s.p[1];
	start.info[2] = pos_s.p[2];
	start.info[3] = pos_s.v[0];
	start.info[4] = pos_s.v[1];
	start.info[5] = pos_s.v[2];
	start.info[6] = pos_s.a;
	start.info[7] = pos_s.b;
	start.info[8] = pos_s.c;

	for (int i = 0; i < interp_num; i++)
	{
		InfoPosMachineTool onePos;
		
		for (int j = 0; j < 9; j++)
		{
			onePos.info[j] = start.info[j] + step.info[j] * i;
			onePos.G_frame_id = pos_s.G_frame_id;
		}

		onePos.info[elem_axis1] = res.at(i).x();
		onePos.info[elem_axis2] = res.at(i).y();

		// 重要：插补后计算G68.2的坐标变换
		if (onePos.G_frame_id != 0)
		{
			onePos.transPos(this->Status().local_frame);
		}
		
		_path_.one_block.push_back(onePos);
	}

	_path_.Gcode_type = 2;

	//如下代码将_path_.GCode_info中的起始点终止点圆心等挪移到实际

	//_path_.Gcode_id = this->Status().lineID;
	//_path_.Gcode_line = trans_tool.QString_To_stdString(sentence);
}