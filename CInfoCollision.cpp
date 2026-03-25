#include "stdafx.h"
#include "CInfoCollision.h"
#include "repository_machineNode.h"

CInfoCollision::CInfoCollision()
{

}

CInfoCollision::~CInfoCollision()
{

}

CGeoSegment CInfoCollision::getSegment()
{
	CGeoSegment res(m_thisPoint, m_thatPoint);

	return res;
}

InfoWarning CInfoCollision::getWarningInfo()
{
	InfoWarning res_info;

	//res_info.warn_info = std::static_pointer_cast<repository_machineNode>(m_thisObj)->get_name() + " AND " + std::static_pointer_cast<repository_machineNode>(m_thatObj)->get_name() + " 发生碰撞";
	res_info.warn_info = m_this_name + " AND " + m_that_name + " 发生碰撞";

	return res_info;
}

void CInfoCollisions::reset()
{
	G_id = -1;
	Gcode_line = "";
	all_infos.clear();
}
