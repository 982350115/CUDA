#pragma once
#include <QObject>
#include "repository_simu.h"

class repository_machining_simuThread : public repository_simu
{
	Q_OBJECT

public:
	repository_machining_simuThread(QObject* parent, QString _model_name);
	~repository_machining_simuThread();

public:
	virtual void						run();
	virtual void						stop();
	virtual void						update();
	virtual std::vector<CInfoCollision> collide();

public:
	QReadWriteLock* m_lock;
};
