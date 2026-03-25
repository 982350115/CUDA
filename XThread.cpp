#include "stdafx.h"
#include "XThread.h"
#include <process.h>
#include <Windows.h>

XThread::XThread()
{
}

XThread::~XThread()
{
}

static void ThreadMain(void* para)
{
	XThread* th = (XThread*)para;
	th->Main();
	//_endthread();
	ExitThread(0); // 正确终止线程
}

bool XThread::Start()
{
	th = _beginthread(ThreadMain, 0, this);//保存线程句柄
	if (((int)th) <= 0) {
		return false;
	}
	return true;
}

void XThread::Wait()
{
	WaitForSingleObject((HANDLE)th, INFINITE);
}
