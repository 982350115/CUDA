#pragma once

#include "camtoolsqilib_global.h"
#include "defines_qt.h"
#include <string>
#include <QString>

class CMobilePart
{
public:
	CMobilePart();
	~CMobilePart();

public:
	QString  part_name;
	QString  part_file;
	QColor   part_color;
	bool     if_move = true;
};

typedef std::vector<CMobilePart> CMobileParts;

