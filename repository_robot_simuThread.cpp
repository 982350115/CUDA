#include "stdafx.h"
#include "repository_robot_simuThread.h"
#include "CAMToolsQiPlugin.h"

repository_robot_simuThread::repository_robot_simuThread(QObject *parent, QString _model_name)
	: repository_simu(parent, _model_name)
{
	//m_model_name = _model_name;
	//m_lock = std::shared_ptr<QReadWriteLock>();
	m_lock = new QReadWriteLock();
	m_if_simu = true;

	lines_collision = std::make_shared<VTK_Lines>();
}

repository_robot_simuThread::~repository_robot_simuThread()
{
	//delete m_lock;
	m_if_simu = false;
}

void repository_robot_simuThread::run()
{
	load_stl_model();

	set_if_simu(true);

	while (m_if_simu)
	{
		if (m_if_update)
		{
			// 更新模型与actor
			update();

			if (m_if_do_collide)
			{
				m_collision_result.clear();
				m_collision_result = collide();
			}

			// 复位更新标志位，表示本次更新完成
			m_if_update = false;

			// 发送给主线程robotica类，刷新显示。因为QOpenGLContext对象不能在两个线程内调用。
			//emit_signal();
		}
	}
}

void repository_robot_simuThread::stop()
{
	robot_basel->unload_robot_module_stl();
	robot_link1->unload_robot_module_stl();
	robot_link2->unload_robot_module_stl();
	robot_link3->unload_robot_module_stl();
	robot_link4->unload_robot_module_stl();
	robot_link5->unload_robot_module_stl();
	robot_link6->unload_robot_module_stl();
	robot_tool->unload_robot_module_stl();

	set_if_simu(false);

	emit sendUpdateSignal();
}

void repository_robot_simuThread::update()
{
	QReadLocker readLocker(&(*m_lock));

	robot_basel->set_current_matrix(m_jointMs.m_base);
	robot_link1->set_current_matrix(m_jointMs.mat[0]);
	robot_link2->set_current_matrix(m_jointMs.mat[1]);
	robot_link3->set_current_matrix(m_jointMs.mat[2]);
	robot_link4->set_current_matrix(m_jointMs.mat[3]);
	robot_link5->set_current_matrix(m_jointMs.mat[4]);
	robot_link6->set_current_matrix(m_jointMs.mat[5]);
	robot_tool = nullptr;

	set_if_update(true);

	emit sendUpdateSignal();
}

std::vector<CInfoCollision> repository_robot_simuThread::collide()
{
	std::vector<CInfoCollision> resInfos;

	std::vector<robot_module_ptr> robot_modules;
	robot_modules.push_back(robot_basel);
	robot_modules.push_back(robot_link1);
	robot_modules.push_back(robot_link2);
	robot_modules.push_back(robot_link3);
	robot_modules.push_back(robot_link4);
	robot_modules.push_back(robot_link5);
	robot_modules.push_back(robot_link6);
	robot_modules.push_back(robot_tool);
	robot_modules.push_back(robot_object);
	
	for (int i = 0; i < robot_modules.size(); i++)
	{
		if (robot_modules[i] != nullptr)
		{
			std::vector<CInfoCollision> tempInfo = collideSingleModel(robot_modules[i], m_colision_objects);

			for (int j = 0; j< tempInfo.size(); j++)
			{
				resInfos.push_back(tempInfo[j]);
			}
		}
	}

	return resInfos;
}

std::vector<CInfoCollision> repository_robot_simuThread::collideSingleModel(robot_module_ptr _p_model, std::vector<std::shared_ptr<CFCLObject>> _obstacles)
{
	std::vector<CInfoCollision> resInfos;

	//resInfos = _p_model->collide(_obstacles);
	
	return resInfos;
}

void repository_robot_simuThread::showCollisionLines()
{
	int num = m_collision_result.size();

	std::vector<CGeoSegment> _segments;
	for (int i = 0; i < num; i++)
	{
		_segments.push_back(m_collision_result[i].getSegment());
	}

	vtkRBG _rgb; 
	_rgb.R = 1.0;
	_rgb.G = 0.0;
	_rgb.B = 0.0;
	lines_collision->render(_segments, _rgb);
}

void repository_robot_simuThread::load_stl_model()
{
	// 颜色定义
	vtkRBG black_color;
	black_color.R = 0.0;
	black_color.G = 0.0;
	black_color.B = 0.0;

	vtkRBG orange_color;
	orange_color.R = 1.0;
	orange_color.G = 0.647;
	orange_color.B = 0.0;

	vtkRBG gold_color;
	gold_color.R = 1.0;
	gold_color.G = 0.84314;
	gold_color.B = 0.0;

	vtkRBG red_color;
	red_color.R = 1.0;
	red_color.G = 0.0;
	red_color.B = 0.0;

	vtkRBG blue_color;
	blue_color.R = 0.2549;
	blue_color.G = 0.41176;
	blue_color.B = 0.88235;

	vtkRBG grey_color;
	grey_color.R = 0.7451;
	grey_color.G = 0.7451;
	grey_color.B = 0.7451;

	vtkRBG snow_color;
	snow_color.R = 0.80392;
	snow_color.G = 0.78824;
	snow_color.B = 0.78824;

	vtkRBG green_color;
	green_color.R = 0.18039;
	green_color.G = 0.5451;
	green_color.B = 0.34118;

	// 模块初始化
	QString robot_module_filename = "../../Model/Robot/" + m_model_name + "/";

	robot_basel  = std::make_shared<robot_module>();
	robot_link1  = std::make_shared<robot_module>();
	robot_link2  = std::make_shared<robot_module>();
	robot_link3  = std::make_shared<robot_module>();
	robot_link4  = std::make_shared<robot_module>();
	robot_link5  = std::make_shared<robot_module>();
	robot_link6  = std::make_shared<robot_module>();
	robot_tool   = std::make_shared<robot_module>();
	robot_object = std::make_shared<robot_module>();

	QByteArray byteArr = robot_module_filename.toLocal8Bit();
	std::string str = std::string(byteArr);

	robot_basel->load_robot_module_stl(str + "base.STL", black_color);
	robot_link1->load_robot_module_stl(str + "link1.STL", orange_color);
	robot_link2->load_robot_module_stl(str + "link2.STL", gold_color);
	robot_link3->load_robot_module_stl(str + "link3.STL", orange_color);
	robot_link4->load_robot_module_stl(str + "link4.STL", gold_color);
	robot_link5->load_robot_module_stl(str + "link5.STL", orange_color);
	robot_link6->load_robot_module_stl(str + "link6.STL", gold_color);
	//robot_basel->load_robot_module_imp(str + "base.STL", black_color);
	//robot_link1->load_robot_module_imp(str + "link1.STL", orange_color);
	//robot_link2->load_robot_module_imp(str + "link2.STL", gold_color);
	//robot_link3->load_robot_module_imp(str + "link3.STL", orange_color);
	//robot_link4->load_robot_module_imp(str + "link4.STL", gold_color);
	//robot_link5->load_robot_module_imp(str + "link5.STL", orange_color);
	//robot_link6->load_robot_module_imp(str + "link6.STL", gold_color);

	m_if_module_input_done = true;

	robot_basel->set_initial_matrix(m_jointMs.m_base);
	robot_link1->set_initial_matrix(m_jointMs.mat[0]);
	robot_link2->set_initial_matrix(m_jointMs.mat[1]);
	robot_link3->set_initial_matrix(m_jointMs.mat[2]);
	robot_link4->set_initial_matrix(m_jointMs.mat[3]);
	robot_link5->set_initial_matrix(m_jointMs.mat[4]);
	robot_link6->set_initial_matrix(m_jointMs.mat[5]);

	set_joint_frame_visiable(0, false);
	set_joint_frame_visiable(1, false);
	set_joint_frame_visiable(2, false);
	set_joint_frame_visiable(3, false);
	set_joint_frame_visiable(4, false);
	set_joint_frame_visiable(5, false);
	set_joint_frame_visiable(6, false);
	set_joint_frame_visiable(7, false);

	emit sendUpdateSignal();
	emit sendInitializeDoneSignal();
}

void repository_robot_simuThread::set_joint_matrixes(CRobotParaMatrixes& _jointMs)
{
	QWriteLocker writeLocker(&(*m_lock));

	m_jointMs = _jointMs;
}

void repository_robot_simuThread::set_joint_frame_visiable(int _id, bool _if_visiable)
{
	QWriteLocker writeLocker(&(*m_lock));

	switch (_id)
	{
	case 0:
		robot_basel->set_frame_visiable(_if_visiable);
		break;
	case 1:
		robot_link1->set_frame_visiable(_if_visiable);
		break;
	case 2:
		robot_link2->set_frame_visiable(_if_visiable);
		break;
	case 3:
		robot_link3->set_frame_visiable(_if_visiable);
		break;
	case 4:
		robot_link4->set_frame_visiable(_if_visiable);
		break;
	case 5:
		robot_link5->set_frame_visiable(_if_visiable);
		break;
	case 6:
		robot_link6->set_frame_visiable(_if_visiable);
		break;
	case 7:
		//robot_tool->set_frame_visiable(_if_visiable);
		break;
	}

	emit sendUpdateSignal();
}

