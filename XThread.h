#pragma once

class XThread
{
public:
	XThread();
	virtual ~XThread();

	bool Start();				//创建线程并判断线程是否创建成功
	void Wait();				//等待线程结束函数
	virtual void Main() = 0;	//纯虚函数
	
private:
	unsigned int th = 0;		//线程句柄
};

