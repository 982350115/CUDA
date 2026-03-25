#pragma once
#include "CRobotParaEuler.h"

struct OnePart
{
	QString part_name;
	QString part_path;
	QColor  part_color;
};

class CInfoPart
{
public:
	CInfoPart();
	~CInfoPart();

	std::vector<OnePart> parts;
	CRobotParaEuler base_to_last;
	CRobotParaEuler flank_to_base;
	double current_pos = 0;
	double limit_pos = DBL_MAX;
	double limit_neg = DBL_MIN;
};

