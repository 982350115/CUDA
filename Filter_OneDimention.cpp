#include "stdafx.h"
#include "Filter_OneDimention.h"


Filter_OneDimention::Filter_OneDimention()
{
}


Filter_OneDimention::~Filter_OneDimention()
{
}

void Filter_OneDimention::lowPassFilterSet_Coeff(double _coeff)
{
	m_lowPass_coefficient = _coeff;
}

void Filter_OneDimention::lowPassFilterSet_InitVal(double _val)
{
	m_lowPass_result = _val;
}

double Filter_OneDimention::lowPassFilter(double _lastVal)
{
	m_lowPass_result = m_lowPass_coefficient * _lastVal + (1 - m_lowPass_coefficient) * m_lowPass_result;
	return m_lowPass_result;
}
