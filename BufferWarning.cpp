#include "stdafx.h"
#include "BufferWarning.h"

std::shared_ptr<BufferWarning> BufferWarning::uniqueInstance;
std::mutex warn_mutex;

BufferWarning::BufferWarning()
{

}

BufferWarning::~BufferWarning()
{

}

std::shared_ptr<BufferWarning> BufferWarning::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		warn_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<BufferWarning> p(new BufferWarning);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		warn_mutex.unlock();
	}

	return uniqueInstance;
}

void BufferWarning::push_info(InfoWarning _oneWarn)
{
	m_sys_warning_info.push_back(_oneWarn);
}

void BufferWarning::push_info(std::vector<InfoWarning> _oneWarns)
{
	int num = _oneWarns.size();
	for (int i = 0; i < num; i++)
	{
		push_info(_oneWarns.at(i));
	}

	NotifyObservers();
}

void BufferWarning::push_info(CInfoCollisions _oneWarns)
{
	int num = _oneWarns.all_infos.size();
	for (int i = 0; i < num; i++)
	{
		InfoWarning one_info = _oneWarns.all_infos.at(i).getWarningInfo();
		one_info.Gcode_ID = _oneWarns.G_id;
		one_info.Gcode_line = _oneWarns.Gcode_line;
		push_info(one_info);
	}

	NotifyObservers();
}

void BufferWarning::clear_info()
{
	m_sys_warning_info.clear();

	NotifyObservers();
}

int BufferWarning::number()
{
	return m_sys_warning_info.size();
}

InfoWarning BufferWarning::get_id(int _id)
{
	return m_sys_warning_info.at(_id);
}