#include "stdafx.h"
#include "BufferFile.h"

std::shared_ptr<BufferFile> BufferFile::uniqueInstance;
std::mutex file_mutex;

std::shared_ptr<BufferFile> BufferFile::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		file_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<BufferFile> p(new BufferFile);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		file_mutex.unlock();
	}

	return uniqueInstance;
}

void BufferFile::setGCodes(std::vector<InfoGCodes>& _file)
{
	GCodeFile.clear();
	int num = _file.size();

	for (int i = 0; i < num; i ++)
	{
		GCodeFile.push_back(_file.at(i));
	}
}

std::vector<InfoGCodes>& BufferFile::getGCodes()
{
	return GCodeFile;
}

void BufferFile::clearAll()
{
	GCodeFile.clear();
}

