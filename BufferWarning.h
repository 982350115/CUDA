#pragma once
#include "defines_typedef.h"
#include "Subject.h"
#include "CInfoCollision.h"

class BufferWarning : public SubjectRaw
{
public:
	BufferWarning();
	~BufferWarning();

	static std::shared_ptr<BufferWarning> get_instance();
	static std::shared_ptr<BufferWarning> uniqueInstance;

	void push_info(InfoWarning _oneWarn);
	void push_info(std::vector<InfoWarning> _oneWarns);
	void push_info(CInfoCollisions _oneWarns);
	void clear_info();
	int  number();
	InfoWarning get_id(int _id);

	std::vector<InfoWarning> m_sys_warning_info;
};

