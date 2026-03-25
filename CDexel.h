#pragma once
#include "CDexel_Segment.h"
#include "CGeoSegment.h"

class CDexel
{
public:
	CDexel();
	~CDexel();

	void init_dexel_value(int _id_horizontal, int _id_vertical);
	void init_dexel_value(int _id_horizontal, int _id_vertical, double _min_val, double _max_val);

	void copy_dexel(CDexel& _one_dexel);
	void add_dexel_value(double _min_val, double _max_val);        // 基于射线法从负向向正向射，得到交点加入，用这个函数必须注意顺序

	void boolean_with_other_segment(CDexel& _otherSegment);        // 布尔减法
	void boolean_with_other_segment(float startVal, float* _otherSegment);         // 布尔减法
	void boolean_with_other_segment_add(CDexel& _otherSegment);    // 布尔加法   

	int  get_number();
	CDexel_Segment get_segment(int _id);

	bool get_if_exist() { return if_exist; }
	void set_if_exist(bool _TorF) { if_exist = _TorF; }

	int get_h_coord() {	return id_horizontal; }
	int get_v_coord() { return id_vertical; }

private:
	int id_horizontal;					                 // 横坐标id号 Tri-dexel原点id是0
	int id_vertical;					                     // 纵坐标id号

	bool if_exist = false;

	std::vector<CDexel_Segment> segs_;
	//std::vector<std::shared_ptr<CDexel_Segment>> segs_;
};

typedef std::shared_ptr<CDexel> PTR_Dexel;

