#pragma once

#include "CDexel_BoundingBox.h"
#include "CDexel_2D.h"
#include "CFCLObject.h"
#include "CEmbree.h"
#include "CDelaunayMesh.h"
#include "CGeoMesh.h"
#include "CDexelObjectRaw.h"

class CGeoPoint3D;
class CTriDexel;
typedef std::shared_ptr <CTriDexel> PTR_TriDexel;

class CTriDexel
{
public:
	CTriDexel();
	~CTriDexel();

	//创建GPU
	void          GPU_creatDexelModel(CDelaunayMesh& _oneMesh, double _interval = 0.1);

	//创建
	vtkActor_ptr  creatDexelModel(std::shared_ptr<CFCLObject>& _obj, double _interval = 0.5);
	vtkActor_ptr  creatDexelModel(Mesh& _oneMesh, double _interval = 0.5);
	vtkActor_ptr  creatDexelModel(CDelaunayMesh& _oneMesh, double _interval = 0.5);
	void          creatDexelModel2(CDelaunayMesh& _oneMesh, double _interval = 0.5);

	//裁剪
	void cutByAnotherTriDexel(std::shared_ptr<CTriDexel> _anotherDexel);
	void cutByAnotherTriDexel(std::shared_ptr<CDexelObjectRaw> _anotherDexel);
	//增补
	void addAnotherTriDexel(std::shared_ptr<CTriDexel> _anotherDexel);
	//输出
	std::vector<CGeoPoint3D> outputResult_PointCloud();


	void setInterval(double _interval);

	// _id=0: x向/yz面深度元素; _id=1: y向/zx面深度元素; _id=2: z向/xy面深度元素;
	void set_dexel(float* _boxAA_pt, int* _pixel_3d, float _error, float* _dexelinfo);
	void set_dexel(int _id, double _interval);
	void set_dexel_from_cudaGDexel3D(cuda::GDexel3D* _cudaDexel);

	//void set_xy_dexel(double min_x, double max_x, double min_y, double max_y, double _interval);
	//void set_yz_dexel(double min_y, double max_y, double min_z, double max_z, double _interval);
	//void set_zx_dexel(double min_z, double max_z, double min_x, double max_x, double _interval);

	CDexel_2D dexel_set[3];   //0: x向/yz面深度元素; 1: y向/zx面深度元素; 2: z向/xy面深度元素;

	double m_interval_ = 0.50;

	double extended_dis = 0.01; // 包围盒比模型大一圈的厚度

	CDexel_BoundingBox bbox;

	CEmbree embree_tool;
	//CEmbree embree_tool_xy;
	//CEmbree embree_tool_yz;
	//CEmbree embree_tool_zx;

	//显示
	vtkSmartPointer<vtkActor> updateDexelActor();
	void updateDexelActor_byPolydate();
	vtkSmartPointer<vtkPolyData> polydata;
	vtkSmartPointer<vtkActor> actor_ = nullptr;
};


