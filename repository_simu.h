#pragma once
#include <QThread>
#include "CMobileRecord.h"
#include "CInfoCollision.h"
#include "CFCLObject.h"
#include "defines_qt.h"
#include "InfoPosMachineTool.h"

class repository_simu  : public QThread
{
	Q_OBJECT

public:
	repository_simu(QObject* parent, CMobileRecord _record);
	repository_simu(QObject *parent, QString _model_name);
	repository_simu(QObject* parent, QJsonObject _jsonObj);
	repository_simu(QObject* parent, std::vector<InfoPosMachineToolBlock_Tool>& _path);
	virtual ~repository_simu();

public:
	virtual void run();
	virtual void stop();
	virtual void pause();
	virtual void update();
	virtual std::vector<CInfoCollision> collide();
	// 调用下面函数前必须用set_if_collide(false)停止干涉检验
	virtual void updateCollisionObject(std::vector<std::shared_ptr<CFCLObject>> _colision_objects);

	bool         if_module_input_done() { return m_if_module_input_done; };

	bool         if_simu() { return m_if_simu; };
	void         set_if_simu(bool _if_simu) { m_if_simu = _if_simu; };

	bool         if_update() { return m_if_update; };
	void         set_if_update(bool _if_update) { m_if_update = _if_update; };

	bool         if_collide() { return m_if_do_collide; };
	void         set_if_collide(bool _if_do_collide) { m_if_do_collide = _if_do_collide; };

protected:
	QString      m_model_name;
	bool         m_if_simu              = false;  // 用于切断整个仿真线程
	bool         m_if_module_input_done = false;
	bool         m_if_update            = true;   // 触发仿真更新
	bool         m_if_do_collide        = false;  // 是否要干涉检验
	bool         m_if_update_collide    = false;  // 是否要更新干涉检验环境对象

	std::vector<std::shared_ptr<CFCLObject>> m_colision_objects;
};
