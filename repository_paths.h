#pragma once
#include "repository.h"

class CAMTOOLSQILIB_EXPORT repository_paths :  public repository
{
public:
	repository_paths();
	virtual ~repository_paths();

public slots:
	void import_Path();
};

