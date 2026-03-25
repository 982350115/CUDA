#include "stdafx.h"
#include "repository_machining_simuThread.h"

repository_machining_simuThread::repository_machining_simuThread(QObject* parent, QString _model_name)
	: repository_simu(parent, _model_name)
{}

repository_machining_simuThread::~repository_machining_simuThread()
{}

void repository_machining_simuThread::run()
{

}

void repository_machining_simuThread::stop()
{

}

void repository_machining_simuThread::update()
{

}

std::vector<CInfoCollision> repository_machining_simuThread::collide()
{
	std::vector<CInfoCollision> res;

	return res;
}
