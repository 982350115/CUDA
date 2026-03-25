#include "stdafx.h"
#include "repository_machineTool_simuThread.h"
#include "repository_machineTool.h"

#include "CAMToolsDispatcher.h"
#include "defines_typedef.h"

#include "repository_machineNode_Base.h"

repository_machineTool_simuThread::repository_machineTool_simuThread(QObject *parent, QJsonObject _model_name)
	: repository_simu(parent, _model_name)
{
	m_lock = new QReadWriteLock();
	m_if_simu = true;

	model_name_ = _model_name;
}

repository_machineTool_simuThread::~repository_machineTool_simuThread()
{}

void repository_machineTool_simuThread::run()
{
	initial_sys();

	set_if_simu(true);

	while (m_if_simu)
	{
		//if (m_if_update)
		//{
			// 更新模型与actor
			update();

			//if (m_if_do_collide)
			//{
			//	m_collision_result.clear();
			//	m_collision_result = collide();
			//}

			// 复位更新标志位，表示本次更新完成
			//m_if_update = false;

			// 发送给主线程robotica类，刷新显示。因为QOpenGLContext对象不能在两个线程内调用。
			//emit_signal();
		//}
	}
}

void repository_machineTool_simuThread::stop()
{
	set_if_simu(false);
}

void repository_machineTool_simuThread::update()
{
	set_if_update(true);



	emit sendUpdateSignal();
}

std::vector<CInfoCollision> repository_machineTool_simuThread::collide()
{
	std::vector<CInfoCollision> res;

	return res;
}

void repository_machineTool_simuThread::initial_sys()
{
	//singleton<CAMToolsDispatcher>::get_instance()->init();
	singleton<repository_machineNode_Base>::get_instance()->init_by_Json(model_name_);
	emit sendUpdateSignal();
	emit sendUpdateSignal_Tree();
}

void repository_machineTool_simuThread::tree_sendMoveInfos(InfoPosMachineTool _infos)
{

}
