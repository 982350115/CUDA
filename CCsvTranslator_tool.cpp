#include "stdafx.h"
#include "CCsvTranslator_tool.h"

CCsvTranslator_tool::CCsvTranslator_tool(QObject *parent)
	: QObject(parent)
{}

CCsvTranslator_tool::~CCsvTranslator_tool()
{}

std::vector<InfoSetting> CCsvTranslator_tool::read_infos(QString _path)
{
	std::vector<InfoSetting> res_toolsettings;

	//std::string stdStr = str_tool.QString_To_stdString(_path); //_path.toLocal8Bit()
	std::string stdStr = std::string(_path.toLocal8Bit().data());

	table_string one_table = csv_tool.readFile(stdStr);

	int num_lines = one_table.size();
	for (int i = 0; i < num_lines; i++)
	{
		InfoSetting one_tool_info;

		one_tool_info.getInfo(one_table.at(i));

		res_toolsettings.push_back(one_tool_info);
	}

	return res_toolsettings;
}
