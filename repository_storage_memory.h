#pragma once
#include "repository.h"
#include "repository_storage_D.h"
#include "repository_storage_H.h"
#include "repository_storage_G.h"

class repository_storage_memory : public repository
{
public:
	repository_storage_memory();
	virtual ~repository_storage_memory();

	std::shared_ptr<repository_storage_D>	handle_d_;
	std::shared_ptr<repository_storage_H>	handle_h_;
	std::shared_ptr<repository_storage_G>	handle_g_;
};

