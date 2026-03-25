#include "stdafx.h"
#include "repository_simu.h"

repository_simu::repository_simu(QObject *parent, QString _model_name)
	: QThread(parent)
{
	m_model_name = _model_name;
}

repository_simu::repository_simu(QObject* parent, CMobileRecord _record)
	: QThread(parent)
{

}

repository_simu::repository_simu(QObject* parent, QJsonObject _jsonObj)
	: QThread(parent)
{

}

repository_simu::repository_simu(QObject* parent, std::vector<InfoPosMachineToolBlock_Tool>& _path)
	: QThread(parent)
{

}

repository_simu::~repository_simu()
{

}


void repository_simu::run()
{

}

void repository_simu::stop()
{

}

void repository_simu::pause()
{

}

void repository_simu::update()
{

}

std::vector<CInfoCollision> repository_simu::collide()
{
	std::vector<CInfoCollision> res;
	return res;
}

void repository_simu::updateCollisionObject(std::vector<std::shared_ptr<CFCLObject>> _colision_objects)
{
	m_colision_objects.clear();

	for (int i = 0; i < _colision_objects.size(); i++)
	{
		m_colision_objects.push_back(_colision_objects[i]);
	}

	m_if_update_collide = false;
}


