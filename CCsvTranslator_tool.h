#pragma once

#include <QObject>
#include "InfoSetting.h"
#include "CCsvTranslator.h"
#include "CStringTranslator.h"

class CCsvTranslator_tool  : public QObject
{
	Q_OBJECT

public:
	CCsvTranslator_tool(QObject *parent);
	~CCsvTranslator_tool();

	std::vector<InfoSetting> read_infos(QString _path);

private:
	CCsvTranslator		csv_tool;
	CStringTranslator   str_tool;
};
