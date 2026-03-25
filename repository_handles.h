#pragma once
#include "repository.h"
#include "CDatabase_handle.h"
#include "InfoSetting.h"
#include "repository_handle.h"

class repository_handles :  public repository
{
public:
	repository_handles();
	virtual ~repository_handles();

	void initial_tree();
	void insert_handle(InfoSetting _info);
	void delete_handle(QString _name);
	void update_handle(InfoSetting _info);

	CDatabase_handle db_tool;

	/////////////////////////////////////////////////////////////
	bool                  if_has(std::string _toolName);
	PTR_repository_handle get_handle(std::string _toolName);
	InfoSetting           get_handle_info(std::string _toolName);
};

typedef std::shared_ptr<repository_handles> PTR_repository_handles;

