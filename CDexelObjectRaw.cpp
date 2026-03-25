#include "stdafx.h"
#include "CDexelObjectRaw.h"
#include "CGeoSegment.h"

CDexelObjectRaw::CDexelObjectRaw(cuda::GABBox _box, float _inErr)
{
	pixel_error = _inErr;

	GVec AA = _box.AA;
	GVec BB = _box.BB;
	AA.x = (AA.x >= 0) ? (float)ceil(AA.x / _inErr) * _inErr : (float)floor(AA.x / _inErr) * _inErr;
	AA.y = (AA.y >= 0) ? (float)ceil(AA.y / _inErr) * _inErr : (float)floor(AA.y / _inErr) * _inErr;
	AA.z = (AA.z >= 0) ? (float)ceil(AA.z / _inErr) * _inErr : (float)floor(AA.z / _inErr) * _inErr;
	BB.x = (BB.x >= 0) ? (float)ceil(BB.x / _inErr) * _inErr : (float)floor(BB.x / _inErr) * _inErr;
	BB.y = (BB.y >= 0) ? (float)ceil(BB.y / _inErr) * _inErr : (float)floor(BB.y / _inErr) * _inErr;
	BB.z = (BB.z >= 0) ? (float)ceil(BB.z / _inErr) * _inErr : (float)floor(BB.z / _inErr) * _inErr;

	startAA[0] = AA.x / _inErr;
	startAA[1] = AA.y / _inErr;
	startAA[2] = AA.z / _inErr;

	startValue[0] = AA.x;
	startValue[1] = AA.y;
	startValue[2] = AA.z;

	pixel[0] = (unsigned)((BB.x - AA.x) / _inErr) + 1;
	pixel[1] = (unsigned)((BB.y - AA.y) / _inErr) + 1;
	pixel[2] = (unsigned)((BB.z - AA.z) / _inErr) + 1;

	numAllPixels = pixel[1] * pixel[2] + pixel[0] * pixel[2] + pixel[0] * pixel[1];

	dexelVal = new float[numAllPixels* NUM_RESULT]();
}

CDexelObjectRaw::~CDexelObjectRaw()
{
	delete[] dexelVal;
}

float* CDexelObjectRaw::getStartAddress(int _planeID)
{
	if (_planeID == 0)
	{
		return getYZAddress();
	}
	else if (_planeID == 1)
	{
		return getZXAddress();
	}
	else if (_planeID == 2)
	{
		return getXYAddress();
	}
	else
	{
		return getYZAddress();
	}
}

float CDexelObjectRaw::getStartValue(int _planeID)
{
	float res = 0;

	if (_planeID == 0)
	{
		res = startValue[0];
	}
	else if (_planeID == 1)
	{
		res = startValue[1];
	}
	else if (_planeID == 2)
	{
		res = startValue[2];
	}

	return res;
}

float* CDexelObjectRaw::getDexelAddress(int _planeID, int _h_in_workpiece, int _v_in_workpiece)
{
	float* start_address = getStartAddress(_planeID);

	int _h_in_tool = _h_in_workpiece - startAA[(_planeID + 1) % 3];
	int _v_in_tool = _v_in_workpiece - startAA[(_planeID + 2) % 3];
	int id = _h_in_tool* pixel[(_planeID + 2) % 3] + _v_in_tool;

	return &start_address[id * NUM_RESULT];
}

float* CDexelObjectRaw::getYZAddress()
{
	return dexelVal;
}

float* CDexelObjectRaw::getZXAddress()
{
	int id = pixel[1] * pixel[2] * NUM_RESULT;
	return &dexelVal[id];
}

float* CDexelObjectRaw::getXYAddress()
{
	int id = (pixel[1] * pixel[2] + pixel[2] * pixel[0]) * NUM_RESULT;
	return &dexelVal[id];
}

vtkSmartPointer<vtkActor> CDexelObjectRaw::updateDexelActor(float _inErr)
{
	//if (actor_ == nullptr)
	//{
	//	actor_ = vtkActor::New();
	//} 
	int pixelX = pixel[0];
	int pixelY = pixel[1];
	int pixelZ = pixel[2];

	actor_ = vtkActor::New();

	std::vector<CGeoSegment> inOutSegs;
	int num = pixelY * pixelZ;
	for (int i = 0; i < num; i++)
	{
		if (dexelVal[4 * i] < INFINITY && dexelVal[4 * i + 1] < INFINITY)
		{
			float startPt[3] = { startValue[0], startValue[1] + (float)(i / pixelZ) * _inErr, startValue[2] + (float)(i % pixelZ) * _inErr };
			CGeoPoint3D pa(startPt[0] + dexelVal[4 * i], startPt[1], startPt[2]);
			CGeoPoint3D pb(startPt[0] + dexelVal[4 * i + 1], startPt[1], startPt[2]);
			CGeoSegment oneSeg(pa, pb);
			inOutSegs.push_back(oneSeg);
		}
	}

	for (int i = pixelY * pixelZ; i < pixelY * pixelZ + pixelZ * pixelX; i++)
	{
		if (dexelVal[4 * i] < INFINITY && dexelVal[4 * i + 1] < INFINITY)
		{
			float startPt[3] = { startValue[0] + (float)((i - pixelY * pixelZ) % pixelX) * _inErr, startValue[1] , startValue[2] + (float)((i - pixelY * pixelZ) / pixelX) * _inErr };
			CGeoPoint3D pa(startPt[0], startPt[1] + dexelVal[4 * i], startPt[2]);
			CGeoPoint3D pb(startPt[0], startPt[1] + dexelVal[4 * i + 1], startPt[2]);
			CGeoSegment oneSeg(pa, pb);
			inOutSegs.push_back(oneSeg);
		}
	}

	for (int i = pixelY * pixelZ + pixelZ * pixelX; i < pixelY * pixelZ + pixelZ * pixelX + pixelX * pixelY; i++)
	{
		if (dexelVal[4 * i] < INFINITY && dexelVal[4 * i + 1] < INFINITY)
		{
			float startPt[3] = { startValue[0] + (float)((i - pixelY * pixelZ - pixelZ * pixelX) / pixelY) * _inErr, startValue[1] + (float)((i - pixelY * pixelZ - pixelZ * pixelX) % pixelY) * _inErr, startValue[2] };
			CGeoPoint3D pa(startPt[0], startPt[1], startPt[2] + dexelVal[4 * i]);
			CGeoPoint3D pb(startPt[0], startPt[1], startPt[2] + dexelVal[4 * i + 1]);
			CGeoSegment oneSeg(pa, pb);
			inOutSegs.push_back(oneSeg);
		}
	}

	int num_all_segs = inOutSegs.size();
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3);
		unsigned char red[3] = { 0, 255, 0 };

		//// step1:先把所有的放入点的集合中
		//   必须先设置集合大小
		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
			id_counter++;
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		//// step2:再把line作为数据单元放到cell的集合中
		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
			line->GetPointIds()->SetId(0, 2 * i);
			line->GetPointIds()->SetId(1, 2 * i + 1);
			all_lines->InsertNextCell(line);
		}

		//创建vtkPolyData
		vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
		polydata->SetPoints(all_points);//指定数据集的几何结构
		polydata->SetLines(all_lines);
	
		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputData(polydata);

		actor_->GetProperty()->SetColor(1, 0, 0);
		actor_->GetProperty()->SetPointSize(5);
		actor_->SetMapper(mapper);
	}

	return actor_;
}
