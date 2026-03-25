#pragma once
#include "repository.h"
#include "CDatabase_tool.h"
#include "repository_tool.h"
#include "InfoSetting.h"

class CAMTOOLSQILIB_EXPORT repository_tools :  public repository
{
public:
	repository_tools();
	virtual ~repository_tools();


	void insert_tools(std::vector<InfoSetting> _allTools);
	void unload_tools();
	//////////////////////////////////////

	void initial_tree();
	void insert_tool(InfoSetting _info);
	void delete_tool(QString _name);
	void delete_tools();
	void update_tool(InfoSetting _info);

	CDatabase_tool db_tool;

	// 
	bool                if_has(std::string _toolName);
	bool                if_has(int _toolID);
	PTR_repository_tool get_tool(std::string _toolName);
	PTR_repository_tool get_tool(int _toolID);
	InfoSetting         get_tool_info(std::string _toolName);
	InfoSetting         get_tool_info(int _toolID);
};

typedef std::shared_ptr<repository_tools> PTR_repository_tools;

