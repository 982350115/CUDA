#pragma once
#include "CDexel.h"
#include "defines_vtk.h"
#include "CDexelObjectRaw.h"
#include "..\CAMToolsCuda\CAMToolsCuda.h"

//enum DEXEL_PLANE { xy_plane = 2, yz_plane = 0, zx_plane = 1 };

/* 动态空间分配 */
typedef struct TwoDArry
{
	int rows;
	int columns;
	//CDexel** elements;
	std::vector<std::vector<CDexel>> elements;
} TwoDArray, * TwoDArrayPtr;


class CDexel_2D
{
public:
	CDexel_2D();
	~CDexel_2D();

	// 初始化
	void   init_dexel_2d_table(int plane_style, int _min_id_h, int _max_id_h, int _min_id_v, int _max_id_v, double _interval);
	
	// 设置与获取
	void   set_dexels(float* _boxAA_pt, float* _decel_info);
	void   set_dexels(cuda::GOneDexel* _dexels, int _raw, int _col, CGeoVector3D _dir);
	void   set_dexel(int _coord_id_h, int _coord_id_v, CDexel& _dex);
	CDexel get_dexel(int _coord_id_h, int _coord_id_v);

	std::vector<CGeoSegment> get_dexel_segments(int _coord_id_h, int _coord_id_v); //返回一个深度体素
	std::vector<CGeoSegment> get_dexel_segments();                                 //返回所有深度体素
	void get_dexel_segments(std::vector<CGeoSegment>& _inOutVal);

	double get_interval() { return interval_; }
	int    get_min_h()    { return min_id_h;  }
	int    get_min_v()    { return min_id_v;  }
	int    get_max_h()    { return max_id_h;  }
	int    get_max_v()    { return max_id_v;  }
	int    get_exist_dexels_number();
	int    get_exist_segments_number();

	// 裁剪
	void cutByAnotherDexel(CDexel_2D& _otherDexel);//
	void cutByAnotherDexel(std::shared_ptr<CDexelObjectRaw> _otherDexel);
	// 增补
	void addAnotherDexel(CDexel_2D& _otherDexel);

	//void   render();
	//void   hide();
	//void   update();

private:
	bool get_intersecting_segment(int seg1_min, int seg1_max, int seg2_min, int seg2_max, int& seg_min, int& seg_max);
	std::vector<CGeoSegment> get_dexel_segments_inner(int _id_h, int _id_v);   // 
	int    min_id_h     = 0;  
	int    min_id_v     = 0;
	int    max_id_h     = 0;
	int    max_id_v     = 0;
	double interval_    = 0.0;
	int    dexel_plane_ = 0;

	TwoDArrayPtr dexelTable;

	//vtkSmartPointer<vtkActor> actor_ = nullptr;
};

