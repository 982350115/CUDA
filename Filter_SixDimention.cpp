#include "stdafx.h"
#include "Filter_SixDimention.h"

Filter_SixDimention::Filter_SixDimention()
{
}

Filter_SixDimention::~Filter_SixDimention()
{
}

void Filter_SixDimention::lowPassFilter(double& _px, double& _py, double& _pz, double& _rx, double& _ry, double& _rz)
{
	m_lowPass_result_px = m_lowPass_coefficient_translation* _px + (1 - m_lowPass_coefficient_translation)* m_lowPass_result_px;
	m_lowPass_result_py = m_lowPass_coefficient_translation* _py + (1 - m_lowPass_coefficient_translation)* m_lowPass_result_py;
	m_lowPass_result_pz = m_lowPass_coefficient_translation* _pz + (1 - m_lowPass_coefficient_translation)* m_lowPass_result_pz;

	m_lowPass_result_rx = m_lowPass_coefficient_rotation* _rx + (1 - m_lowPass_coefficient_rotation)* m_lowPass_result_rx;
	m_lowPass_result_ry = m_lowPass_coefficient_rotation* _ry + (1 - m_lowPass_coefficient_rotation)* m_lowPass_result_ry;
	m_lowPass_result_rz = m_lowPass_coefficient_rotation* _rz + (1 - m_lowPass_coefficient_rotation)* m_lowPass_result_rz;

	_px = m_lowPass_result_px;
	_py = m_lowPass_result_py;
	_pz = m_lowPass_result_pz;

	_rx = m_lowPass_result_rx;
	_ry = m_lowPass_result_ry;
	_rz = m_lowPass_result_rz;
}

void Filter_SixDimention::lowPassFilterSet_Coeff_Trs(double _coeff)
{
	m_lowPass_coefficient_translation = _coeff;
}

void Filter_SixDimention::lowPassFilterSet_Coeff_Rot(double _coeff)
{
	m_lowPass_coefficient_rotation = _coeff;
}

void Filter_SixDimention::lowPassFilter_Reset()
{
	m_lowPass_result_px = 0;
	m_lowPass_result_py = 0;
	m_lowPass_result_pz = 0;
	m_lowPass_result_rx = 0;
	m_lowPass_result_ry = 0;
	m_lowPass_result_rz = 0;
}
