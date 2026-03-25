#include "stdafx.h"
#include "CDexel.h"

CDexel::CDexel()
{
}

CDexel::~CDexel()
{
}

void CDexel::init_dexel_value(int _id_horizontal, int _id_vertical)
{
	id_horizontal = _id_horizontal;
	id_vertical   = _id_vertical;
}

void CDexel::init_dexel_value(int _id_horizontal, int _id_vertical, double _min_val, double _max_val)
{
	id_horizontal = _id_horizontal;
	id_vertical   = _id_vertical;

	CDexel_Segment one_seg;
	one_seg.setValues(_min_val, _max_val);

	segs_.clear();
	segs_.push_back(one_seg);

	if_exist = true;
}

void CDexel::copy_dexel(CDexel& _one_dexel)
{
	id_horizontal = _one_dexel.get_h_coord();
	id_vertical = _one_dexel.get_v_coord();

	if_exist = _one_dexel.get_if_exist();

	int num = _one_dexel.get_number();
	segs_.clear();
	segs_.reserve(num);
	for (int i = 0; i < num; i++)
	{
		CDexel_Segment one_seg = _one_dexel.get_segment(i);
		//std::shared_ptr<CDexel_Segment> one_seg_p = std::make_shared<CDexel_Segment>(one_seg);
		segs_.push_back(one_seg);
	}
}

void CDexel::add_dexel_value(double _min_val, double _max_val)
{
	CDexel_Segment one_seg;
	one_seg.setValues(_min_val, _max_val);

	int num_new = segs_.size();
	segs_.reserve(num_new);
	segs_.push_back(one_seg);

	if_exist = true;
}

void CDexel::boolean_with_other_segment(CDexel& _otherSegment)
{
	int num_this_segs = segs_.size();
	int num_that_segs = _otherSegment.segs_.size();

	//std::vector<CDexel_Segment> new_segs_;

	for (int i = 0; i < num_this_segs; i++)
	{
		for (int j = 0; j < num_that_segs; j++)
		{
			CDexel_Segment that_seg = _otherSegment.segs_[j];

			if (segs_[i].is_alive()) // 如果工件段不是无效线段
			{
				// 六种情况
				if (segs_[i].get_min_val() <= that_seg.get_min_val() && segs_[i].get_max_val() <= that_seg.get_max_val() && that_seg.get_min_val() < segs_[i].get_max_val())
				{	//情况2：刀具切掉工件右侧一部分的宽度
					segs_[i].set_max_val(that_seg.get_min_val());
					//new_segs_.push_back(segs_[i]);
				}
				else if (that_seg.get_min_val() <= segs_[i].get_min_val() && segs_[i].get_max_val() <= that_seg.get_max_val())
				{   //情况3：刀具宽度大于工件seg的宽度
					segs_[i].set_alive(false);
				}
				else if (segs_[i].get_min_val() < that_seg.get_min_val() && that_seg.get_max_val() < segs_[i].get_max_val())
				{   //情况4：刀具切掉工件seg中间的部分
					CDexel_Segment sec_seg;
					sec_seg.setValues(that_seg.get_max_val(), segs_[i].get_max_val());
					segs_.push_back(sec_seg);

					segs_[i].setValues(segs_[i].get_min_val(), that_seg.get_min_val());
				}
				else if (that_seg.get_min_val() <= segs_[i].get_min_val() && that_seg.get_max_val() <= segs_[i].get_max_val() && segs_[i].get_min_val() < that_seg.get_max_val())
				{   //情况5：刀具切掉工件左侧一部分的宽度
					segs_[i].set_min_val(that_seg.get_max_val());
					//new_segs_.push_back(segs_[i]);
				}
				else if (that_seg.get_max_val() < segs_[i].get_min_val() || segs_[i].get_max_val() < that_seg.get_min_val())
				{   //情况1、6：两种没有接触的情况
					
				}

			}
		}
	}
}

void CDexel::boolean_with_other_segment(float startVal, float* _otherSegment)
{
	int num_this_segs = segs_.size();

	std::vector<CDexel_Segment> __otherSegments;
	__otherSegments.clear();
	if (_otherSegment[0] < INFINITE && _otherSegment[1] < INFINITE)
	{
		CDexel_Segment one_dexel1;
		one_dexel1.setValues(startVal + _otherSegment[0], startVal + _otherSegment[1]);
		__otherSegments.push_back(one_dexel1);
	}

	if (_otherSegment[2] < INFINITE && _otherSegment[3] < INFINITE)
	{
		CDexel_Segment one_dexel2;
		one_dexel2.setValues(startVal + _otherSegment[2], startVal + _otherSegment[3]);
		__otherSegments.push_back(one_dexel2);
	}

	int num_that_segs = __otherSegments.size();

	//std::vector<CDexel_Segment> new_segs_;

	for (int i = 0; i < num_this_segs; i++)
	{
		for (int j = 0; j < num_that_segs; j++)
		{
			CDexel_Segment that_seg = __otherSegments.at(j);

			if (segs_[i].is_alive()) // 如果工件段不是无效线段
			{
				// 六种情况
				if (segs_[i].get_min_val() <= that_seg.get_min_val() && segs_[i].get_max_val() <= that_seg.get_max_val() && that_seg.get_min_val() < segs_[i].get_max_val())
				{	//情况2：刀具切掉工件右侧一部分的宽度
					segs_[i].set_max_val(that_seg.get_min_val());
				}
				else if (that_seg.get_min_val() <= segs_[i].get_min_val() && segs_[i].get_max_val() <= that_seg.get_max_val())
				{   //情况3：刀具宽度大于工件seg的宽度
					segs_[i].set_alive(false);
				}
				else if (segs_[i].get_min_val() < that_seg.get_min_val() && that_seg.get_max_val() < segs_[i].get_max_val())
				{   //情况4：刀具切掉工件seg中间的部分
					CDexel_Segment sec_seg;
					sec_seg.setValues(that_seg.get_max_val(), segs_[i].get_max_val());
					segs_.push_back(sec_seg);

					segs_[i].setValues(segs_[i].get_min_val(), that_seg.get_min_val());
				}
				else if (that_seg.get_min_val() <= segs_[i].get_min_val() && that_seg.get_max_val() <= segs_[i].get_max_val() && segs_[i].get_min_val() < that_seg.get_max_val())
				{   //情况5：刀具切掉工件左侧一部分的宽度
					segs_[i].set_min_val(that_seg.get_max_val());
				}
				else if (that_seg.get_max_val() < segs_[i].get_min_val() || segs_[i].get_max_val() < that_seg.get_min_val())
				{   //情况1、6：两种没有接触的情况

				}

			}

		}
	}
}

void CDexel::boolean_with_other_segment_add(CDexel& _otherSegment)
{
	int num_this_segs = segs_.size();
	int num_that_segs = _otherSegment.segs_.size();

	for (int i = 0; i < num_this_segs; i++)
	{
		for (int j = 0; j < num_that_segs; j++)
		{
			CDexel_Segment that_seg = _otherSegment.segs_[j];

			if (segs_[i].is_alive()) // 如果工件段不是无效线段
			{
				// 六种情况
				if (segs_[i].get_min_val() <= that_seg.get_min_val() && segs_[i].get_max_val() <= that_seg.get_max_val() && that_seg.get_min_val() < segs_[i].get_max_val())
				{	//情况2：刀具加入工件右侧一部分的宽度
					segs_[i].set_max_val(that_seg.get_max_val());
				}
				else if (that_seg.get_min_val() <= segs_[i].get_min_val() && segs_[i].get_max_val() <= that_seg.get_max_val())
				{   //情况3：刀具宽度大于工件seg的宽度
					segs_[i].setValues(that_seg.get_min_val(), that_seg.get_max_val());
				}
				else if (segs_[i].get_min_val() < that_seg.get_min_val() && that_seg.get_max_val() < segs_[i].get_max_val())
				{   //情况4：刀具切掉工件seg中间的部分
				}
				else if (that_seg.get_min_val() <= segs_[i].get_min_val() && that_seg.get_max_val() <= segs_[i].get_max_val() && segs_[i].get_min_val() < that_seg.get_max_val())
				{   //情况5：刀具切掉工件左侧一部分的宽度
					segs_[i].set_min_val(that_seg.get_min_val());
				}
				else if (that_seg.get_max_val() < segs_[i].get_min_val() || segs_[i].get_max_val() < that_seg.get_min_val())
				{   //情况1、6：两种没有接触的情况
					segs_.push_back(that_seg);
				}

			}
		}
	}
}

int  CDexel::get_number()
{
	return segs_.size();
}

CDexel_Segment CDexel::get_segment(int _id)
{
	CDexel_Segment res = segs_[_id];
	return res;
}