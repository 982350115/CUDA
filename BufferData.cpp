#include "stdafx.h"
#include "BufferData.h"

std::shared_ptr<BufferData> BufferData::uniqueInstance;
std::mutex data_mutex;

std::shared_ptr<BufferData> BufferData::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		data_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<BufferData> p(new BufferData);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		data_mutex.unlock();
	}

	return uniqueInstance;
}

void BufferData::set_selected_point(CGeoPoint3D& _selePt)
{
	selected_point = _selePt;

	NotifyObservers();
}

CGeoPoint3D BufferData::get_selected_point()
{
	return selected_point;
}

void BufferData::set_dexel_accuracy(float _accuracy)
{
	sys_dexel_accuracy = _accuracy;
}

float BufferData::get_dexel_accuracy()
{
	return sys_dexel_accuracy;
}