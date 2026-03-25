#pragma once
#include "Filter_OneDimention.h"

class Filter_SixDimention
{
public:
	Filter_SixDimention();
	~Filter_SixDimention();

	//低通滤波lowPassFilter
	void lowPassFilterSet_Coeff_Trs(double _coeff);
	void lowPassFilterSet_Coeff_Rot(double _coeff);
	void lowPassFilter(double& _px, double& _py, double& _pz, double& _rx, double& _ry, double& _rz);
	void lowPassFilter_Reset();

private:
	//低通滤波lowPassFilter
	double m_lowPass_coefficient_translation = 0.3;
	double m_lowPass_coefficient_rotation    = 0.3;
	double m_lowPass_result_px = 0;
	double m_lowPass_result_py = 0;
	double m_lowPass_result_pz = 0;
	double m_lowPass_result_rx = 0;
	double m_lowPass_result_ry = 0;
	double m_lowPass_result_rz = 0;
};

