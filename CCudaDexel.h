#pragma once
#include "..\CAMToolsCuda\CAMToolsCuda.h"

class CCudaDexel
{
public:
	CCudaDexel();
	~CCudaDexel();

	static std::shared_ptr<CCudaDexel> get_instance();
	static std::shared_ptr<CCudaDexel> uniqueInstance;

public:

};

