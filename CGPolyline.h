#pragma once
#include "CGElement.h"

class CGPolyline :public CGShape
{
public:
	CGPolyline();
	~CGPolyline();

	virtual void offset_normal(double _dis);
	virtual vtkSmartPointer<vtkActor> CreatShape(double _r = 0, double _g = 0, double _b = 0);
	virtual void CreatePolyShape(vtkAppendPolyData* _mapper);
	virtual void interpolate(InfoPosMachineToolBlock& _path_, double err = 0.01);

private:
	std::vector<InfoPosMachineTool> one_block; // 实际变换后加工工件坐标系下的点
};

