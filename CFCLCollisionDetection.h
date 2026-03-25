#pragma once
#include "CFCLObject.h"
#include "robot_module.h"
#include "CInfoCollision.h"

class CFCLCollisionDetection
{
public:
	CFCLCollisionDetection();
	~CFCLCollisionDetection();

	void			CollideTest1();
	CInfoCollisions collide_detect();

	void pushBack_thisObjs(std::vector<robot_module_ptr>& _thisObjs);
	void pushBack_thisObjs(robot_module_ptr& _thisObj);

	void pushBack_thatObjs(std::vector<robot_module_ptr>& _thatObjs);
	void pushBack_thatObjs(robot_module_ptr& _thatObj);

	void clear();
	void clear_thisObjs();
	void clear_thatObjs();
public:
	std::vector<robot_module_ptr> thisObjs_;
	std::vector<robot_module_ptr> thatObjs_;
};

