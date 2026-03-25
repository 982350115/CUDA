#include "stdafx.h"
#include "repository_mobile_simuThread.h"

#include "defines_qt.h"

repository_mobile_simuThread::repository_mobile_simuThread(QObject *parent, QString _model_name)
	: repository_simu(parent, _model_name)
{
	m_lock = new QReadWriteLock();
	m_if_simu = true;
}

repository_mobile_simuThread::repository_mobile_simuThread(QObject* parent, CMobileRecord* _record)
	: repository_simu(parent, _record)
{
	m_lock = new QReadWriteLock();
	m_if_simu = true;
	mobile_record = _record;

	QString path1 = QCoreApplication::applicationDirPath();
	QString path2 = QDir::currentPath();
}

repository_mobile_simuThread::~repository_mobile_simuThread()
{
	m_if_simu = false;
}

void repository_mobile_simuThread::run()
{
	load_stl_model();

	set_if_simu(true);

	while (m_if_simu)
	{
		if (m_if_update)
		{
			// 更新模型与actor
			update();

			// 复位更新标志位，表示本次更新完成
			m_if_update = false;

			// 发送给主线程robotica类，刷新显示。因为QOpenGLContext对象不能在两个线程内调用。
			//emit_signal();
		}
	}
}

void repository_mobile_simuThread::stop()
{
	int num = mobile_parts_static.size();
	for (int i = 0; i < num; i++)
	{
		mobile_parts_static.at(i)->unload_robot_module_stl();
	}

	num = mobile_parts_dynamic.size();
	for (int i = 0; i < num; i++)
	{
		mobile_parts_dynamic.at(i)->unload_robot_module_stl();
	}
	
	set_if_simu(false);

	emit sendUpdateSignal();
}

void repository_mobile_simuThread::update()
{
	QReadLocker readLocker(&(*m_lock));

	int num = mobile_parts_dynamic.size();
	for (int i = 0; i < num; i++)
	{
		mobile_parts_dynamic.at(i)->set_current_matrix(m_current);
	}

	set_if_update(true);

	emit sendUpdateSignal();
}

void repository_mobile_simuThread::load_stl_model()
{
	// 模块初始化
	//QString robot_module_filename = "../../Model/Mobile/" + mobile_record->name_ + "/";
	
	int num = mobile_record->parts_.size();
	for (int i = 0; i < num; i++)
	{
		robot_module_ptr one_part = std::make_shared<robot_module>();

		vtkRBG vtk_color;
		vtk_color.R = (double)mobile_record->parts_.at(i).part_color.red()   / 255;
		vtk_color.G = (double)mobile_record->parts_.at(i).part_color.green() / 255;
		vtk_color.B = (double)mobile_record->parts_.at(i).part_color.blue()  / 255;
		
		QString str = mobile_record->parts_.at(i).part_file;
		QByteArray byteArr = str.toLocal8Bit();
		std::string _path  = std::string(byteArr);

		one_part->load_robot_module_stl(_path, vtk_color);
		//one_part->load_robot_module_imp(_path, vtk_color);
		CRobotMatrix _m = mobile_record->base_.getMatrix();
		one_part->set_initial_matrix(_m);

		if (mobile_record->parts_.at(i).if_move)
		{
			mobile_parts_dynamic.push_back(one_part);
		}
		else
		{
			mobile_parts_static.push_back(one_part);
		}

	}

	m_if_module_input_done = true;

	emit sendUpdateSignal();
}

void repository_mobile_simuThread::set_mobile_matrixes(CRobotMatrix& _moveMs)
{
	QWriteLocker writeLocker(&(*m_lock));

	m_current = _moveMs;
}

