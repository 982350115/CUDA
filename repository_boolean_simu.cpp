#include "stdafx.h"
#include "repository_boolean_simu.h"
#include "CTriDexel.h"
#include "repository_path_simuThread.h"
#include "CStringTranslator.h"


std::shared_ptr<repository_boolean_Buffer> repository_boolean_Buffer::uniqueInstance;
std::mutex boolean_Buffer_mutex;
std::mutex get_mutex;

repository_boolean_Buffer::repository_boolean_Buffer(){}
repository_boolean_Buffer::~repository_boolean_Buffer(){}

std::shared_ptr<repository_boolean_Buffer> repository_boolean_Buffer::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		boolean_Buffer_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<repository_boolean_Buffer> p(new repository_boolean_Buffer);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		boolean_Buffer_mutex.unlock();
	}

	return uniqueInstance;
}

void repository_boolean_Buffer::cut_pixels(std::shared_ptr<CDexelObjectRaw> _pixel_in)
{
	//dexel_workpiece->cutByAnotherTriDexel(_pixel_in);
}

void repository_boolean_Buffer::push_dexels(std::shared_ptr<CDexelObjectRaw> _dexel_in)
{
	result_dexels.push(_dexel_in);
}

std::shared_ptr<CDexelObjectRaw> repository_boolean_Buffer::pop_dexel()
{
	std::shared_ptr<CDexelObjectRaw> res = result_dexels.front();
	result_dexels.pop();
	return res;
}

int  repository_boolean_Buffer::num_dexels()
{
	return result_dexels.size();
}

//void repository_boolean_Buffer::cut_pixels(std::shared_ptr<CTriDexel> _pixel_in)
//{
//	dexel_workpiece->cutByAnotherTriDexel(_pixel_in);
//}
//
//void repository_boolean_Buffer::push_dexels(std::shared_ptr<CTriDexel> _dexel_in)
//{
//	result_dexels.push(_dexel_in);
//}
//
//std::shared_ptr<CTriDexel> repository_boolean_Buffer::pop_dexel()
//{
//	std::shared_ptr<CTriDexel> res = result_dexels.front();
//	result_dexels.pop();
//	return res;
//}

///////////////////////////////////////////////////////////////////////////////

repository_boolean_simu::repository_boolean_simu(QObject* parent)
{

}

repository_boolean_simu::~repository_boolean_simu()
{

}

void repository_boolean_simu::run()
{
	//repository_boolean_Buffer::get_instance()->dexel_workpiece = std::make_shared<CTriDexel>();
	//std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
	//blank_actor = vtkActor::New();
	//blank_actor = repository_boolean_Buffer::get_instance()->dexel_workpiece->creatDexelModel(obj_blank);
	//emit sendAddVTKSignal(blank_actor);

	dexel_workpiece = std::make_shared<CTriDexel>();
	std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
	blank_actor = vtkActor::New();
	blank_actor = dexel_workpiece->creatDexelModel(obj_blank, 0.1);
	emit sendAddVTKSignal(blank_actor);

	QString time_interval;
	QDateTime startTime; 
	bool if_started = false;

	while (if_run || repository_boolean_Buffer::get_instance()->num_dexels() > 0)
	{
		int num_dexel = repository_boolean_Buffer::get_instance()->num_dexels();
		if (num_dexel > 0)
		{
			if (!if_started)
			{
				startTime = QDateTime::currentDateTime();
				if_started = true;
			}

			std::shared_ptr<CDexelObjectRaw> one_dexels_ = repository_boolean_Buffer::get_instance()->pop_dexel();

			if (one_dexels_ != nullptr)
			{
				dexel_workpiece->cutByAnotherTriDexel(one_dexels_);
				counter++;

				//dexel_workpiece->updateDexelActor_byPolydate();
				//emit sendUpdateSignal();



				//if(counter == 10)
				//	break;
			}

			//vtkSmartPointer<vtkActor> aa = one_dexels_->updateDexelActor();
			//emit sendAddVTKSignal(aa);
		}

		//if (counter > 20)
		//{
		//	dexel_workpiece->updateDexelActor_byPolydate();
		//	counter = 0;
		//	emit sendUpdateSignal();
		//}
	}

	// 记录时间终止
	QDateTime endTime = QDateTime::currentDateTime();
	// 计算时间差（毫秒）
	qint64 intervalTimeMS = startTime.msecsTo(endTime);
	// 显示时间
	time_interval = QString::number(intervalTimeMS);

	time_interval = "布尔运算时间" + time_interval + "毫秒";

	emit sendInfo(time_interval);

	dexel_workpiece->updateDexelActor_byPolydate();
	emit sendUpdateSignal();
}

void repository_boolean_simu::update()
{

}

void repository_boolean_simu::stop()
{
	if_run = false;
}

void repository_boolean_simu::slot_outputResult_points()
{
	CStringTranslator strTool;

	std::vector<CGeoPoint3D> pts_out = repository_boolean_Buffer::get_instance()->dexel_workpiece->outputResult_PointCloud();
	int num = pts_out.size();

	std::ofstream outfile("resultPointCloud.txt"); // 创建ofstream对象，并打开文件

	if (!outfile.is_open()) { // 检查文件是否成功打开
		std::cerr << "无法打开文件" << std::endl;
	}

	CRobotMatrix G54;
	G54.SetRobotMatrix(244.14, -1195.59, 500, 0, 0, 0);

	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D pts_ = G54 * pts_out.at(i);

		double x_ = pts_.xCoord();
		double y_ = pts_.yCoord();
		double z_ = pts_.zCoord();

		std::string str_x = strTool.Double_To_stdString(x_);
		std::string str_y = strTool.Double_To_stdString(y_);
		std::string str_z = strTool.Double_To_stdString(z_);

		outfile << str_x << " " << str_y << " " << str_z << std::endl; // 写入内容
	}

	outfile.close(); // 关闭文件
}

void repository_boolean_simu::slotStopRenderAfterBoolean()
{
	//if_simu_done = true;
	stop();
}

void repository_boolean_simu::slotUpdateRenderDone()
{
	if_last_update_done = true;
}


//void repository_boolean_simu::run()
//{
//	//repository_boolean_Buffer::get_instance()->dexel_workpiece = std::make_shared<CTriDexel>();
//	//std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
//	//blank_actor = vtkActor::New();
//	//blank_actor = repository_boolean_Buffer::get_instance()->dexel_workpiece->creatDexelModel(obj_blank);
//	//emit sendAddVTKSignal(blank_actor);
//
//	dexel_workpiece = std::make_shared<CTriDexel>();
//	std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
//	blank_actor = vtkActor::New();
//	blank_actor = dexel_workpiece->creatDexelModel(obj_blank, 0.05);
//	emit sendAddVTKSignal(blank_actor);
//
//	while (if_run || repository_boolean_Buffer::get_instance()->num_dexels() > 0)
//	{
//		int num_dexel = repository_boolean_Buffer::get_instance()->num_dexels();
//		if (num_dexel > 0)
//		{
//			std::shared_ptr<CTriDexel> one_dexels_ = repository_boolean_Buffer::get_instance()->pop_dexel();
//
//			if (one_dexels_ != nullptr)
//			{
//				dexel_workpiece->cutByAnotherTriDexel(one_dexels_);
//				counter++;
//			}
//
//			//vtkSmartPointer<vtkActor> aa = one_dexels_->updateDexelActor();
//			//emit sendAddVTKSignal(aa);
//		}
//
//		if (counter > 20)
//		{
//			dexel_workpiece->updateDexelActor_byPolydate();
//			counter = 0;
//			emit sendUpdateSignal();
//		}
//	}
//
//	dexel_workpiece->updateDexelActor_byPolydate();
//	emit sendUpdateSignal();
//
//}