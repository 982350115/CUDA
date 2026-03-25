#include "stdafx.h"
#include "CDexel_Segment.h"

CDexel_Segment::CDexel_Segment()
{

}

CDexel_Segment::~CDexel_Segment()
{

}

void CDexel_Segment::setValues(double _min, double _max)
{
	min_val = _min;
	max_val = _max;

	if_alive = true;
}

//void CDexel_Segment::boolean_with_other_segment(CDexel_Segment& _otherSegment)
//{
//	// 六种情况
//	if (min_val < _otherSegment.get_min_val() && max_val < _otherSegment.get_max_val())
//	{
//		max_val = _otherSegment.get_min_val();
//	}
//
//	if (_otherSegment.get_min_val() < min_val && max_val < _otherSegment.get_max_val())
//	{
//		if_alive = false;
//		min_val = 0.0;
//		max_val = 0.0;
//	}
//
//	if (min_val < _otherSegment.get_min_val() && _otherSegment.get_max_val() < max_val)
//	{
//		max_val = _otherSegment.get_min_val();
//	}
//}