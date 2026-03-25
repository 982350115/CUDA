#include "stdafx.h"
#include "CFCLCollisionDetection.h"

#include <Eigen/Core>
#include <ccd/ccd.h>
#define FCL_EXPORT
#include <fcl/fcl.h>
#include <fcl/narrowphase/collision.h>
#include <fcl/narrowphase/distance.h>

CFCLCollisionDetection::CFCLCollisionDetection()
{

}

CFCLCollisionDetection::~CFCLCollisionDetection()
{

}

void CFCLCollisionDetection::CollideTest1()
{
	CFCLObject bhvMmodle;
	std::shared_ptr<fcl::BVHModel<fcl::OBBRSSd>> mesh_model = bhvMmodle.creatBVHModel_mesh("D:/Data/cubic.STL");

	///建立碰撞对象-stl ,并添加CollisionGeometry,坐标位置（0，0，0）
	fcl::CollisionObjectd obj(mesh_model);
	///建立碰撞对象-box ,坐标位置（0，0，10）
	std::shared_ptr<fcl::Boxd> box1 = std::make_shared<fcl::Boxd>(2.0, 2.0, 2.0);
	fcl::CollisionObjectd box(box1);
	box.setTranslation(fcl::Vector3d(0, 0, 2000));

	fcl::CollisionRequestd request;
	fcl::CollisionResultd result;

	/// 进行碰撞检测
	fcl::collide(&obj, &box, request, result);
	/// 输出碰撞结果
	if (result.isCollision()) {
		cout << "Collision detected!" << endl;
	}
	else {
		cout << "No collision detected." << endl;
	}
	///距离检测
	fcl::DistanceRequestd requestd;
	fcl::DistanceResultd resultd;
	fcl::distance(&obj, &box, requestd, resultd);
	cout << "min_distance:" << resultd.min_distance << endl;

}

CInfoCollisions CFCLCollisionDetection::collide_detect()
{
	CInfoCollisions all_info;
	all_info.all_infos.clear();

	int num_this = thisObjs_.size();
	int num_that = thatObjs_.size();

	for (int i = 0; i < num_this; i++)
	{
		robot_module_ptr this_one = thisObjs_.at(i);
		
		std::vector<CInfoCollision> local_infos = this_one->collide(thatObjs_);

		int num_local = local_infos.size();
		for (int j = 0; j < num_local; j++)
		{
			all_info.all_infos.push_back(local_infos.at(j));
		}
	}

	return all_info;
}

void CFCLCollisionDetection::pushBack_thisObjs(std::vector<robot_module_ptr>& _thisObjs)
{
	int num = _thisObjs.size();

	for (int i = 0; i < num; i++)
	{
		thisObjs_.push_back(_thisObjs[i]);
	}
}

void CFCLCollisionDetection::pushBack_thisObjs(robot_module_ptr& _thisObj)
{
	thisObjs_.push_back(_thisObj);
}

void CFCLCollisionDetection::pushBack_thatObjs(std::vector<robot_module_ptr>& _thatObjs)
{
	int num = _thatObjs.size();

	for (int i = 0; i < num; i++)
	{
		thatObjs_.push_back(_thatObjs[i]);
	}
}

void CFCLCollisionDetection::pushBack_thatObjs(robot_module_ptr& _thatObj)
{
	thatObjs_.push_back(_thatObj);
}

void CFCLCollisionDetection::clear()
{
	clear_thisObjs();
	clear_thatObjs();
}

void CFCLCollisionDetection::clear_thisObjs()
{
	thisObjs_.clear();
}

void CFCLCollisionDetection::clear_thatObjs()
{
	thatObjs_.clear();
}