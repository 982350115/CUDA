#include "stdafx.h"
#include "CFormFrameSet.h"
#include "singleton.h"
#include "repository_station.h"
#include "robot_component.h"
#include "CRobotMatrix.h"
#include "CRobotParaEuler.h"

CFormFrameSet::CFormFrameSet(QWidget* parent, robot_component* _cobject)
	//: QWidget(parent)
{
	ui.setupUi(this);

	ctl_object = _cobject;
	init();
}

CFormFrameSet::~CFormFrameSet()
{
	int a = 1;
}

void CFormFrameSet::init()
{
	ui.lineEdit_R2T1->setStyleSheet("background-color: rgb(255, 85, 127); ""color: rgb(85,85,127);");
	ui.lineEdit_R2T2->setStyleSheet("background-color: rgb(255, 170, 127);""color: rgb(85,85,127);");
	ui.lineEdit_R2T3->setStyleSheet("background-color: rgb(255, 255, 0);  ""color: rgb(85,85,127);");
	ui.lineEdit_R2T4->setStyleSheet("background-color: rgb(170, 255, 0);  ""color: rgb(85,85,127);");
	ui.lineEdit_R2T5->setStyleSheet("background-color: rgb(170, 255, 255);""color: rgb(85,85,127);");
	ui.lineEdit_R2T6->setStyleSheet("background-color: rgb(170, 170, 255);""color: rgb(85,85,127);");
}

void CFormFrameSet::updateComboxFrame(int _last_id)
{
	ui.comboBox_frames->clear();
	frames_.clear();

	frames_ = singleton<repository_station>::get_instance()->collectAllFrames();
	for (int i = 0; i < frames_.size(); i++)
	{
		ui.comboBox_frames->addItem(QString::fromUtf8(frames_.at(i)->get_name().c_str()));
	}

	ui.comboBox_frames->setCurrentIndex(_last_id);
}

void CFormFrameSet::showEvent(QShowEvent* event)
{
	ui.lineEdit_Name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));

	ui.comboBox_referCoordUnit->clear();
	ui.comboBox_referCoordUnit->addItem("XYZ位置+ZYX欧拉角");

	//ui.comboBox_frames->clear();
	//frames_.clear();

	//frames_ = singleton<repository_station>::get_instance()->collectAllFrames();
	//for (int i = 0; i < frames_.size(); i++)
	//{
	//	ui.comboBox_frames->addItem(QString::fromUtf8(frames_.at(i)->get_name().c_str()));
	//}

	//ui.comboBox_frames->setCurrentIndex(0);

	updateComboxFrame(0);
}

void CFormFrameSet::slot_comboxChange(int _index)
{
	transform_matrix_ptr myM_ptr = ctl_object->get_global_transform();
	transform_matrix_ptr reM_ptr = frames_.at(_index)->get_global_transform();

	CRobotMatrix inv_reM = reM_ptr->get_inverse_matrix();
	CRobotMatrix detM = inv_reM * (*myM_ptr);
	CRobotParaEuler euler_val = detM.GetRobotEuler();

	ui.lineEdit_R2T1->setText(QString::number(euler_val.x_, 'f', 3));
	ui.lineEdit_R2T2->setText(QString::number(euler_val.y_, 'f', 3));
	ui.lineEdit_R2T3->setText(QString::number(euler_val.z_, 'f', 3));
	ui.lineEdit_R2T4->setText(QString::number(euler_val.rx_, 'f', 3));
	ui.lineEdit_R2T5->setText(QString::number(euler_val.ry_, 'f', 3));
	ui.lineEdit_R2T6->setText(QString::number(euler_val.rz_, 'f', 3));

	temp_reference = *reM_ptr;

	updateEdit();
}

void CFormFrameSet::slot_finishEdit()
{
	QString s_x = ui.lineEdit_R2T1->text();
	QString s_y = ui.lineEdit_R2T2->text();
	QString s_z = ui.lineEdit_R2T3->text();
	QString s_rz = ui.lineEdit_R2T4->text();
	QString s_ry = ui.lineEdit_R2T5->text();
	QString s_rx = ui.lineEdit_R2T6->text();

	CRobotParaEuler input_val;
	input_val.x_  = s_x.toDouble();
	input_val.y_  = s_y.toDouble();
	input_val.z_  = s_z.toDouble();
	input_val.rz_ = s_rz.toDouble();
	input_val.ry_ = s_ry.toDouble();
	input_val.rx_ = s_rx.toDouble();

	// 需要移动的变换矩阵
	CRobotMatrix dM;
	dM.SetRobotMatrix(input_val);

	int _index = ui.comboBox_frames->currentIndex();

	// 参考系的坐标系 temp_reference
	//transform_matrix_ptr reM_ptr   = frames_.at(_index)->get_global_transform();
	// 当前被操作坐标系
	transform_matrix_ptr curM_ptr  = static_cast<repository_frame*>(ctl_object)->get_global_transform();
	// 新的坐标位置
	CRobotMatrix gTr = temp_reference;
	CRobotMatrix rTg = temp_reference.get_inverse_matrix();

	transform_matrix_ptr global_ptr = std::make_shared<CRobotMatrix>();
	(*global_ptr) = gTr * dM * rTg * temp_reference;

	//transform_matrix_ptr local_ptr = std::make_shared<CRobotMatrix>();
	//(*local_ptr) = curM_ptr->get_inverse_matrix() * (*global_ptr);

	static_cast<repository_frame*>(ctl_object)->set_frame_matrix(global_ptr);
	updateEdit();
}

void CFormFrameSet::updateEdit()
{
	transform_matrix_ptr local_ptr = static_cast<repository_frame*>(ctl_object)->get_global_transform();

	int _index = ui.comboBox_frames->currentIndex();
	//transform_matrix_ptr reM_ptr = frames_.at(_index)->get_global_transform();

	CRobotMatrix temp_m = temp_reference.get_inverse_matrix() * (*local_ptr);
	CRobotParaEuler euler = temp_m.GetRobotEuler();

	ui.lineEdit_R2T1->setText(QString::number(euler.x_, 'f', 3));
	ui.lineEdit_R2T2->setText(QString::number(euler.y_, 'f', 3));
	ui.lineEdit_R2T3->setText(QString::number(euler.z_, 'f', 3));
	ui.lineEdit_R2T4->setText(QString::number(euler.rz_, 'f', 3));
	ui.lineEdit_R2T5->setText(QString::number(euler.ry_, 'f', 3));
	ui.lineEdit_R2T6->setText(QString::number(euler.rx_, 'f', 3));
}