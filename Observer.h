#pragma once
#include "Subject.h"

class Observer
{
public:
	Observer(void);
	~Observer(void);
	virtual void Update(SubjectRaw &subject){}
};
