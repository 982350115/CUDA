#pragma once

class Filter_OneDimention
{
public:
	Filter_OneDimention();
	~Filter_OneDimention();

	//1.低通滤波lowPassFilter
	void   lowPassFilterSet_Coeff(double _coeff);
	void   lowPassFilterSet_InitVal(double _val);
	double lowPassFilter(double _inputVal);

private:
	//1.低通滤波lowPassFilter
	double m_lowPass_coefficient = 0.5;
	double m_lowPass_result = 0;
};

