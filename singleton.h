#pragma once

#include <mutex>
//////////////////////////////////////////////////////////////////////////
// 设计模式：单例模式
//////////////////////////////////////////////////////////////////////////

template <typename T>
class singleton
{
public:
	template<typename... Args>
	static std::shared_ptr<T> instance(Args&&... args)
	{
		if (unique_instance_ == nullptr)
			unique_instance_ = std::make_shared<T>(std::forward<Args>(args)...);

		return unique_instance_;
	}

	template<typename... Args>
	static std::shared_ptr<T> get_instance(Args&&... args)
	{
		if (!unique_instance_.get())
		{
			// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
			// 直到当前线程执行sglt_mutex.unlock()
			instance_mutex_.lock();
			if (!unique_instance_.get())
			{
				unique_instance_ = std::make_shared<T>(std::forward<Args>(args)...);
			}
			// 解锁，以便让别的线程获得机会。
			instance_mutex_.unlock();
		}
		return unique_instance_;
	}

	static void destroy_instance()
	{
		unique_instance_.reset();
	}

	static std::shared_ptr<T>	unique_instance_;

protected:
	singleton(void) {}
	virtual ~singleton(void) {}
private:
	static std::mutex			instance_mutex_;

};

// 显式实例化变量
template <class T> std::mutex singleton<T>::instance_mutex_;
template <class T> std::shared_ptr<T>  singleton<T>::unique_instance_ = nullptr;