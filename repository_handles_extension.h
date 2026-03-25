#pragma once
#include "repository_machineNode.h"
#include "CDatabase_handleE.h"
#include "repository_handle_extension.h"

class repository_handles_extension :  public repository_machineNode
{
public:
	repository_handles_extension();
	virtual ~repository_handles_extension();

	void initial_tree();
	void insert_handleE(InfoSetting _info);
	void delete_handleE(QString _name);
	void update_handleE(InfoSetting _info);

	CDatabase_handleE db_tool;

	/////////////////////////////////////////////////////////////////////
	bool                    if_has(std::string _toolName);
	PTR_repository_handle_e get_handleE(std::string _toolName);
	InfoSetting             get_handleE_info(std::string _toolName);
};
typedef std::shared_ptr<repository_handles_extension> PTR_repository_handles_e;
