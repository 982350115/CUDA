#pragma once
#include "CGeoPoint3D.h"
#include "CGeoSegment.h"

class robot_module;

class CInfoCollision
{
public:
	CInfoCollision();
	~CInfoCollision();

	std::shared_ptr<robot_module> m_thisObj;
	std::shared_ptr<robot_module> m_thatObj;

	CGeoSegment getSegment();
	InfoWarning getWarningInfo();

	std::string m_this_name;
	std::string m_that_name;
	CGeoPoint3D m_thisPoint;
	CGeoPoint3D m_thatPoint;
	double      m_distance = 0.0;
	int         m_state; //0:安全；1：警告；2：碰撞
};

class CInfoCollisions
{
public:
	CInfoCollisions() {}
	~CInfoCollisions() {}

	void reset();

	int G_id = -1;
	std::string Gcode_line;
	std::vector<CInfoCollision> all_infos;
};

