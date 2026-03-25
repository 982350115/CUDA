#include "stdafx.h"
#include "CCudaDexel.h"

std::shared_ptr<CCudaDexel> CCudaDexel::uniqueInstance;
std::mutex cuda_mutex;

CCudaDexel::CCudaDexel()
{

}

CCudaDexel::~CCudaDexel()
{

}

std::shared_ptr<CCudaDexel> CCudaDexel::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		cuda_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<CCudaDexel> p(new CCudaDexel);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		cuda_mutex.unlock();
	}

	return uniqueInstance;
}