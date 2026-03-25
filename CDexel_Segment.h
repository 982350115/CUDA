#pragma once


class CDexel_Segment
{
public:
	CDexel_Segment();
	~CDexel_Segment();

	void setValues(double _min, double _max);

	bool is_alive() { return if_alive; }
	void set_alive(bool _if) { if_alive = _if; }
	//void boolean_with_other_segment(CDexel_Segment& _otherSegment);

	double get_min_val() { return min_val; }
	double get_max_val() { return max_val; }

	void   set_min_val(double _val) { min_val = _val; }
	void   set_max_val(double _val) { max_val = _val; }

private:
	bool   if_alive = true;
	double min_val = 0.0;
	double max_val = 0.0;
};

