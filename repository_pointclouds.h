#pragma once
#include "repository.h"

class repository_pointclouds : public repository
{
public:
	repository_pointclouds();
	virtual  ~repository_pointclouds(){}

public slots:
	void import_PointCloud();
};

typedef std::shared_ptr<repository_pointclouds> PTR_repository_pointclouds;

