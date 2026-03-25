#include "stdafx.h"
#include "repository_path_simuThread.h"
#include "repository_tools.h"
#include "BufferSetting.h"
#include "CStringTranslator.h"
#include "CDelaunayToolBall.h"
#include "CDelaunayToolCone.h"
#include "CDelaunayToolConeArc.h"
#include "CDelaunayToolFlat.h"
#include "CDelaunayToolRoundNose.h"
#include "CDelaunayToolTShape.h"
#include "repository_boolean_simu.h"
#include "repository_meshDexel_simu.h"
#include "..\CAMToolsCuda\CAMToolsCuda.h"
#include "CDexelObjectRaw.h"


//static std::vector<std::shared_ptr<CTriDexel>>		result_threads;
//static std::vector<std::shared_ptr<cuda::GMesh>>	result_Meshes;
//static std::shared_ptr<CTriDexel>				dexel_workpiece = std::make_shared<CTriDexel>();
std::mutex mtx;

std::mutex path_mutex;
std::shared_ptr<repository_path_simuThread_Buffer> repository_path_simuThread_Buffer::uniqueInstance;
std::mutex simuThread_Buffer_mutex;
std::mutex dexel_mutex;

void meshThread::Main()//每个线程对begin——end区间的数组赋值
{
	int num_pt = machineBlock.number();
	if (num_pt > 0)
	{
		if (machineBlock.if_all_in_machineCoord()/* && num_pt > 2*/)
		{
			std::vector<CDelaunayMesh> res_meshes = p_tool->outputToolMeshes(machineBlock);

			int num = res_meshes.size();
			for (int i = 0; i < num; i++)
			{
				// 准备工作
				double _inErr = 0.1;
				std::shared_ptr<cuda::GMesh> oneMesh = res_meshes.at(i).get_mesh_GPU();

				std::shared_ptr<CDexelObjectRaw> dexel_tool = std::make_shared<CDexelObjectRaw>(oneMesh->box, _inErr);
							
				std::lock_guard<std::mutex> lock(mtx);

				cuda::raysTrace3(dexel_tool->dexelVal, oneMesh, dexel_tool->startAA[0], dexel_tool->startAA[1], dexel_tool->startAA[2], dexel_tool->pixel[0], dexel_tool->pixel[1], dexel_tool->pixel[2], _inErr);
				repository_boolean_Buffer::get_instance()->push_dexels(dexel_tool);
				//repository_path_simuThread_Buffer::get_instance()->dexel_workpiece->cutByAnotherTriDexel(dexel_tool);

			}
			
		}
	}
	return;
}

void dexelThread::Main()//每个线程对begin——end区间的数组赋值
{
	std::shared_ptr<CTriDexel> dexel_tool = std::make_shared<CTriDexel>();
	dexel_tool->creatDexelModel2(this_mesh, 0.5);


	return;
}


repository_path_simuThread::repository_path_simuThread(QObject *parent, std::vector<InfoPosMachineToolBlock_Tool>& _path)
	: repository_simu(parent, _path)
{
	m_lock = new QReadWriteLock();

	m_if_simu = true;
	m_simu_path = _path;

	mp_tools_ = std::make_shared<repository_machineNode_S>();
	//dexel_workpiece = std::make_shared<CTriDexel>();
	//dexel_tool = std::make_shared<CTriDexel>();

	mesh_threads = std::make_unique<meshThread[]>(subThread_number);
}

repository_path_simuThread::~repository_path_simuThread()
{
	//delete m_lock;
	m_if_simu = false;
}


void repository_path_simuThread::run()
{
	set_if_simu(true);
	set_if_update(false);

	//std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
	//blank_actor = vtkActor::New();
	//blank_actor = repository_path_simuThread_Buffer::get_instance()->dexel_workpiece->creatDexelModel(obj_blank);
	//emit sendAddVTKSignal(blank_actor);

	//std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
	//blank_actor = vtkActor::New();
	//blank_actor = dexel_workpiece->creatDexelModel(obj_blank);
	//emit sendAddVTKSignal(blank_actor);

	// 初始化加工线程
	//subThread_number  = 20;
	//machining_threads = new dexelThread[subThread_number];
	//repository_mesh_Buffer::get_instance()->clearAll();

	cuda::openCUDAGPU();

	QString time_interval;
	QDateTime startTime; //= QDateTime::currentDateTime();
	bool if_started = false;

	while (m_if_simu)
	{
		if (m_if_update)
		{
			if (!if_started)
			{
				startTime = QDateTime::currentDateTime();
				if_started = true;
			}

			// 更新模型与actor
			path_mutex.lock();

			update();

			//干涉检验
			//if (m_if_do_collide)
			//{
			//	m_collision_result.clear();
			//	m_collision_result = collide();
			//}

			path_mutex.unlock();

			//m_if_update = false;
			// 实施更新
			//repository_path_simuThread_Buffer::get_instance()->dexel_workpiece->updateDexelActor_byPolydate();
			//emit sendUpdateSignal();
			//emit sendUpdateSignaltoBooleanThread();
		}
		else if (m_lineID > 0)
		{
			// 更新模型与actor
			path_mutex.lock();

			updateLine();

			path_mutex.unlock();

			// 实施更新
			emit sendUpdateSignal();
		}
		else
		{
			//QThread::msleep(simu_timer_period);//阻塞延时5ms
		}
	}

	// 记录时间终止
	QDateTime endTime = QDateTime::currentDateTime();
	// 计算时间差（毫秒）
	qint64 intervalTimeMS = startTime.msecsTo(endTime);
	// 显示时间
	time_interval = QString::number(intervalTimeMS);
	emit sendInfo("线素计算时间" + time_interval + "毫秒");

	cuda::closeCUDAGPU();

	path_mutex.lock();
	mp_tools_->unload_tool_sys_raw();
	path_mutex.unlock();
	//emit sendUpdateSignal();
	emit sendStopSignaltoBooleanThread();
	//emit sendCreateMeshDoneSignal();			// 发送给线程repository_meshDexel_simu，表明构造过程结束

}

void repository_path_simuThread::begin()
{
	m_if_update = true;
}

void repository_path_simuThread::stop()
{
	m_if_simu = false;
}

void repository_path_simuThread::pause()
{
	m_if_update = false;
}

void repository_path_simuThread::update()
{
	CInfoCollisions res_cols;

	if (path_tool_id < m_simu_path.size())
	{
		InfoPosMachineToolBlock_Tool current_path = m_simu_path.at(path_tool_id);

		if (current_path.tool_id != cur_tool_id)
		{
			updateTool(current_path.tool_id);
			updateToolinThreads(current_path.tool_id, 0.1);
			cur_tool_id = current_path.tool_id;
		}

		int num_block = current_path.number();
		if (path_block_id < num_block && cur_tool_id > 0)
		{
			if (path_block_id + subThread_number > num_block)
			{
				subThread_number = num_block - path_block_id;
			} 

			// 更新计算: (1)工件扫掠模型更新
			for (int i = 0; i < subThread_number; i++)
			{
				mesh_threads[i].machineBlock = current_path.one_tool_trace.at(path_block_id + i);
				mesh_threads[i].Start();
			}
			for (int i = 0; i < subThread_number; i++)//等待每个线程结束
			{
				mesh_threads[i].Wait();
			}

			// (2)刀具位置更新
			InfoPosMachineToolBlock current_block = current_path.one_tool_trace.at(path_block_id + subThread_number - 1);
			int num_pt = current_block.number();
			//2026InfoPosMachineTool current_point = current_block.get_point_by_id(num_pt - 1);
			//2026mp_tools_->set_Move_by_clp(current_point);
			
		    // 【修改】先判断点数是否大于 0
			if (num_pt > 0)
			{
				InfoPosMachineTool current_point = current_block.get_point_by_id(num_pt - 1);
				mp_tools_->set_Move_by_clp(current_point);
			}

			path_block_id = path_block_id + subThread_number;

			
			//repository_path_simuThread_Buffer::get_instance()->dexel_workpiece->updateDexelActor_byPolydate();
			//emit sendUpdateSignal();
		}
		else// 如果block的数量达到极限，就进行下一个toolPath
		{
			path_tool_id++;
			path_block_id = 0;
		}
	}
	else
	{
		// 停止仿真计数回零
		m_if_simu = false;
		path_tool_id = 0;
		path_block_id = 0;
		cur_tool_id = 0;
	}
}

std::vector<CInfoCollision> repository_path_simuThread::collide()
{
	std::vector<CInfoCollision> res_vec;

	return res_vec;
}

void repository_path_simuThread::updateToolinThreads(int _toolID, double _error)
{
	InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_toolID);
	InfoTool toolpara = tool_info.getToolInfo();

	for (int i = 0; i < subThread_number; i++)
	{
		mesh_threads[i].id = i;

		switch (toolpara.tool_type)
		{
		case cutter_end_milling_flat:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolFlat>();
			break;
		case cutter_end_milling_ball:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolBall>();
			break;
		case cutter_drill:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolFlat>();
			break;
		case cutter_chamfer:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolCone>();
			break;
		case cutter_round_nose:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolRoundNose>();
			break;
		case cutter_T_shape:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolTShape>();
			break;
		default:
			mesh_threads[i].p_tool = std::make_shared<CDelaunayToolFlat>();
			break;
		}

		mesh_threads[i].p_tool->inputToolInfo(toolpara, _error);
	}
}

void repository_path_simuThread::updateTool(int _toolID)
{
	if (_toolID > 0)
	{
		// 停止更新
		bool pre_if = m_if_update;
		set_if_update(false);

		// 根据名称到道具库中查找刀具信息             
		InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_toolID);

		// 根据刀具信息进行刀具自动加载
		mp_tools_->update_tool_sys_raw(tool_info);

		// 恢复更新
		set_if_update(pre_if);
	}
}

void repository_path_simuThread::slot_simuLine(int _lineID)
{
	if (!m_if_update)
	{
		int path_tool_counter = 0;

		// 仿真计算
		int path_size = m_simu_path.size();
		while (path_size != 0 && path_tool_counter < path_size) // 当有轨迹可仿真，并且仿真计数器也就是已经仿真的点数少于总点数时，也可以理解为还没仿真完整个轨迹时
		{
			InfoPosMachineToolBlock_Tool current_path = m_simu_path.at(path_tool_counter);

			if (_lineID > current_path.get_start_lineID() && _lineID < current_path.get_end_lineID())
			{
				m_line_block = current_path.get_block_by_id(_lineID);
				m_toolID = current_path.tool_id;
				break;
			}
			else
			{
				path_tool_counter++;
			}
		}

		m_lineID = _lineID;
	}

}

void repository_path_simuThread::updateLine()
{
	int point_size = m_line_block.one_block.size();

	if (m_toolID != cur_tool_id)
	{
		updateTool(m_toolID);
		cur_tool_id = m_toolID;
	}

	if (block_counter < point_size)
	{
		// 获取当前仿真点
		InfoPosMachineTool this_pt = m_line_block.one_block.at(block_counter);

		mp_tools_->set_Move_by_clp(this_pt);

		//// 碰撞测试
		//if (if_block_collide == false)
		//{
		//	mp_tools_->set_Move_by_clp(this_pt);
		//	//res_cols = collide_tool.collide_detect();
		//}

		//// 处理碰撞警告
		//if (res_cols.all_infos.size() != 0 && if_block_collide == false) //如果有碰撞信息，而且之前没有碰撞，就显示
		//{
		//	res_cols.G_id = m_line_block.Gcode_id;
		//	res_cols.Gcode_line = m_line_block.Gcode_line;

		//	BufferWarning::get_instance()->push_info(res_cols);
		//	res_cols.reset();
		//	if_block_collide = true; //这个模块已经有碰撞了
		//}

		//// 仿真更新
		//emit sendUpdateSignal();

		block_counter++;
	}
	else
	{
		m_lineID = -1;
		m_toolID = -1;
		block_counter = 0;
	}
}

void repository_path_simuThread::slotUpdateRenderDone()
{
	m_if_update = true;
}

void repository_path_simuThread::slot_outputResult_points()
{
	//CStringTranslator strTool;

	//std::vector<CGeoPoint3D> pts_out = dexel_workpiece->outputResult_PointCloud();
	//int num = pts_out.size();

	//std::ofstream outfile("resultPointCloud.txt"); // 创建ofstream对象，并打开文件

	//if (!outfile.is_open()) { // 检查文件是否成功打开
	//	std::cerr << "无法打开文件" << std::endl;
	//}

	//CRobotMatrix G54;
	//G54.SetRobotMatrix(244.14, -1195.59, 500, 0, 0, 0);

	//for (int i = 0; i < num; i++)
	//{
	//	CGeoPoint3D pts_ = G54 * pts_out.at(i);

	//	double x_ = pts_.xCoord();
	//	double y_ = pts_.yCoord();
	//	double z_ = pts_.zCoord();

	//	std::string str_x = strTool.Double_To_stdString(x_);
	//	std::string str_y = strTool.Double_To_stdString(y_);
	//	std::string str_z = strTool.Double_To_stdString(z_);

	//	outfile << str_x << " " << str_y << " " << str_z << std::endl; // 写入内容
	//}

	//outfile.close(); // 关闭文件

	//// 生成点云树的分枝

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

repository_path_simuThread_Buffer::repository_path_simuThread_Buffer()
{
	m_workpiece = std::make_shared<robot_module>();
	m_workblank = std::make_shared<robot_module>();
	mp_testBlank = std::make_shared<repository_workpiece>();
	dexel_workpiece = std::make_shared<CTriDexel>();
}

repository_path_simuThread_Buffer::~repository_path_simuThread_Buffer()
{

}

std::shared_ptr<repository_path_simuThread_Buffer> repository_path_simuThread_Buffer::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		simuThread_Buffer_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<repository_path_simuThread_Buffer> p(new repository_path_simuThread_Buffer);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		simuThread_Buffer_mutex.unlock();
	}

	return uniqueInstance;
}

void repository_path_simuThread_Buffer::importWorkpiece(std::string _path)
{
	vtkRBG _color; _color.R = 1.0; _color.G = 0.0; _color.B = 0.0;
	m_workpiece->load_robot_module_imp(_path, _color);
	m_workpiece->set_current_matrix(get_frame_defPart_in_W());
}

void repository_path_simuThread_Buffer::importWorkblank(std::string _path)
{
	vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	m_workblank->load_robot_module_imp(_path, _color);

	////家富改20260312
	//obj_blank = std::make_shared<CFCLObject>();
	//obj_blank = m_workblank->getCollisionObject();

	//CGeoPoint3D aaa = obj_blank->get_min_point();
	//CGeoPoint3D bbb = obj_blank->get_max_point();

	//CGeoPoint3D wjf = bbb - aaa;
	//CGeoPoint3D wjfadd = bbb + aaa;

	
	//int x_move = 0;
	//int y_move = 0; 
	//int z_move = 0;

	//CGPos6 g54Pos = BufferSetting::get_instance()->get_G54();
	////double x = g54Pos.p[0];
	////double y = g54Pos.p[1];
	////double z = g54Pos.p[2];
	//
	//if (wjfadd.xCoord() == 0 && wjfadd.yCoord() == 0)
	//{
	//	x_move = wjf.xCoord() / 2;
	//	y_move = -wjf.yCoord() / 2;
	//	z_move = wjf.zCoord();
	//}
	//else
	//{
	//	x_move = -wjfadd.xCoord() / 2;
	//	y_move = -wjfadd.yCoord() / 2;
	//	z_move = wjf.zCoord();
	//}

	//CRobotMatrix testM;
	//testM.SetRobotMatrix(x_move, y_move, z_move, 0, 0, 0);
	
	
	//testM.SetRobotMatrix(-53.632, 68.358, 0, 180, 0, 0);
	
	//testM.SetRobotMatrix(-50.0, 60, 14.6, 0, 0, 0);

	m_workblank->set_current_matrix(/*testM * */get_frame_defPart_in_W());////2026
	
	//家富20260313改
	//testM.SetRobotMatrix(0.0, 0,0,0,0,0);
	//m_workblank->set_current_matrix(testM );
}

CRobotMatrix repository_path_simuThread_Buffer::get_frame_defPart_in_W()
{
	CRobotMatrix T_def_in_M = singleton<BufferSetting>::get_instance()->get_default_Frame();
	return T_def_in_M;
}

void repository_path_simuThread_Buffer::importTestblank(QString _path)
{
	//vtkRBG _color; _color.R = 0.0; _color.G = 1.0; _color.B = 0.0;
	//m_workblank->load_robot_module_imp(_path, _color);

	//mp_testBlank->import_stl_model(_path);

	obj_blank = std::make_shared<CFCLObject>();
	obj_blank = m_workblank->getCollisionObject();

	CGeoPoint3D aaa = obj_blank->get_min_point();
	CGeoPoint3D bbb = obj_blank->get_max_point();

	// CGeoPoint3D temp = aaa - bbb;



	vtkActor_ptr blank_actor = dexel_workpiece->creatDexelModel(obj_blank, 1.0);
}


//void meshThread::Main()//每个线程对begin——end区间的数组赋值
//{
//	int num_pt = machineBlock.number();
//	if (num_pt > 0)
//	{
//		if (machineBlock.if_all_in_machineCoord()/* && num_pt > 2*/)
//		{
//			std::vector<CDelaunayMesh> res_meshes = p_tool->outputToolMeshes(machineBlock);
//
//			//int num = res_meshes.size();
//			//for (int i = 0; i < num; i++)
//			//{
//			//	std::lock_guard<std::mutex> lock(mtx);
//			//	repository_mesh_Buffer::get_instance()->pushBack_test(res_meshes.at(i));
//			//}
//
//			int num = res_meshes.size();
//			for (int i = 0; i < num; i++)
//			{
//				std::shared_ptr<CTriDexel> dexel_tool = std::make_shared<CTriDexel>();
//
//
//				// 准备工作
//				std::shared_ptr<cuda::GMesh> oneMesh = res_meshes.at(i).get_mesh_GPU();
//
//				double _inErr = 0.05;
//				GVec AA = oneMesh->box.AA;
//				GVec BB = oneMesh->box.BB;
//				AA.x = (AA.x >= 0) ? (float)ceil(AA.x / _inErr) * _inErr : (float)floor(AA.x / _inErr) * _inErr;
//				AA.y = (AA.y >= 0) ? (float)ceil(AA.y / _inErr) * _inErr : (float)floor(AA.y / _inErr) * _inErr;
//				AA.z = (AA.z >= 0) ? (float)ceil(AA.z / _inErr) * _inErr : (float)floor(AA.z / _inErr) * _inErr;
//				BB.x = (BB.x >= 0) ? (float)ceil(BB.x / _inErr) * _inErr : (float)floor(BB.x / _inErr) * _inErr;
//				BB.y = (BB.y >= 0) ? (float)ceil(BB.y / _inErr) * _inErr : (float)floor(BB.y / _inErr) * _inErr;
//				BB.z = (BB.z >= 0) ? (float)ceil(BB.z / _inErr) * _inErr : (float)floor(BB.z / _inErr) * _inErr;
//				float _startPt[3] = { AA.x, AA.y, AA.z };
//				unsigned pixelX = (unsigned)((BB.x - AA.x) / _inErr) + 1;
//				unsigned pixelY = (unsigned)((BB.y - AA.y) / _inErr) + 1;
//				unsigned pixelZ = (unsigned)((BB.z - AA.z) / _inErr) + 1;
//				unsigned numAllPixels = pixelY * pixelZ + pixelX * pixelZ + pixelX * pixelY;
//				int _pixel[3] = { pixelX , pixelY , pixelZ };
//
//				std::lock_guard<std::mutex> lock(mtx);
//				float* outVal_ = new float[numAllPixels * 4]();
//				cuda::raysTrace(outVal_, oneMesh, AA, pixelX, pixelY, pixelZ, 0.05);
//				dexel_tool->set_dexel(_startPt, _pixel, 0.05, outVal_);
//				repository_boolean_Buffer::get_instance()->push_dexels(dexel_tool);
//				//repository_path_simuThread_Buffer::get_instance()->dexel_workpiece->cutByAnotherTriDexel(dexel_tool);
//
//				delete[] outVal_;
//			}
//
//		}
//	}
//	return;
//}