#pragma once
#include "..\CAMToolsCuda\CAMToolsCuda.h"

class CDexelObjectRaw
{
public:
	CDexelObjectRaw(cuda::GABBox _box, float _inErr);
	~CDexelObjectRaw();

	float		getStartValue(int _planeID);
	float*      getStartAddress(int _planeID);
	float*		getDexelAddress(int _planeID, int _h_in_workpiece, int _v_in_workpiece);

	float*		dexelVal = nullptr;
	float		startValue[3] = { 0 };
	int			startAA[3] = { 0 };
	unsigned    pixel[3] = { 0 };
	float		pixel_error = 0.05;

	const int   NUM_RESULT = 4;			//刀具扫掠体最大结果是4个float，分别代表2个线段
	unsigned    numAllPixels = 0;

	vtkSmartPointer<vtkActor> updateDexelActor(float _inErr);
	vtkSmartPointer<vtkActor> actor_ = nullptr;
private:
	float*		getYZAddress();
	float*		getZXAddress();
	float*		getXYAddress();
};

