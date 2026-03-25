#pragma once
#include "repository_simu.h"
#include <QObject>
#include "CRobotMatrix.h"
#include "robot_module.h"
#include "CMobileRecord.h"

class repository_mobile_simuThread : public repository_simu
{
	Q_OBJECT

public:
	repository_mobile_simuThread(QObject* parent, CMobileRecord* _record);
	repository_mobile_simuThread(QObject *parent, QString _model_name);
	~repository_mobile_simuThread();

public:
	virtual void run();
	virtual void stop();
	virtual void update();

public:
	void         load_stl_model();

	void         set_mobile_matrixes(CRobotMatrix& _moveMs);

	QReadWriteLock* m_lock;

signals:
	void         sendUpdateSignal();

private:
	CMobileRecord*                mobile_record;
	std::vector<robot_module_ptr> mobile_parts_static;
	std::vector<robot_module_ptr> mobile_parts_dynamic;
	CRobotMatrix                  m_current;
};

typedef std::shared_ptr<repository_mobile_simuThread> PTR_repository_mobile_simu;
