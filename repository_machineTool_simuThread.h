#pragma once
#include <QObject>
#include "repository_simu.h"
#include "defines_qt.h"

class repository_machineTool_simuThread  : public repository_simu
{
	Q_OBJECT

public:
	repository_machineTool_simuThread(QObject *parent, QJsonObject _model_name);
	~repository_machineTool_simuThread();

	virtual void						run();
	virtual void						stop();
	virtual void						update();
	virtual std::vector<CInfoCollision> collide();

public:
	void initial_sys();
	void							    tree_sendMoveInfos(InfoPosMachineTool _infos);
	QReadWriteLock* m_lock;

private:
	QJsonObject model_name_;

signals:
	void								sendUpdateSignal();
	void								sendUpdateSignal_Tree();
};

typedef std::shared_ptr<repository_machineTool_simuThread> PTR_repository_machineTool_simu;
