#include "stdafx.h"
#include "CFormSetFix.h"
#include "repository_fixture.h"
#include "repository_fixtures.h"
#include "CStringTranslator.h"

CFormSetFix::CFormSetFix(QWidget* parent, robot_component* _cobject/*QWidget *parent*/)
	//: QWidget(parent)
{
	ui.setupUi(this);

	ctl_object = new repository_fixture();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();
	ui.lineEdit_NodeName->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
	setInitial();
}

CFormSetFix::~CFormSetFix()
{}

void CFormSetFix::setInitial()
{
	transform_matrix_ptr _local_m = ctl_object->get_local_transform();
	CRobotParaEuler local_euler = _local_m->GetRobotEuler();
	transform_matrix_ptr _inner_m = ctl_object->get_inner_transform();
	CRobotParaEuler inner_euler = _inner_m->GetRobotEuler();

	ui.lineEdit_X1->setText(QString::number(inner_euler.x_, 'f', 2));
	ui.lineEdit_Y1->setText(QString::number(inner_euler.y_, 'f', 2));
	ui.lineEdit_Z1->setText(QString::number(inner_euler.z_, 'f', 2));
	ui.lineEdit_RX1->setText(QString::number(inner_euler.rx_, 'f', 2));
	ui.lineEdit_RY1->setText(QString::number(inner_euler.ry_, 'f', 2));
	ui.lineEdit_RZ1->setText(QString::number(inner_euler.rz_, 'f', 2));

	ui.lineEdit_X2->setText(QString::number(local_euler.x_, 'f', 2));
	ui.lineEdit_Y2->setText(QString::number(local_euler.y_, 'f', 2));
	ui.lineEdit_Z2->setText(QString::number(local_euler.z_, 'f', 2));
	ui.lineEdit_RX2->setText(QString::number(local_euler.rx_, 'f', 2));
	ui.lineEdit_RY2->setText(QString::number(local_euler.ry_, 'f', 2));
	ui.lineEdit_RZ2->setText(QString::number(local_euler.rz_, 'f', 2));
}

void CFormSetFix::slotInputModel()
{
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(this,
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	ui.lineEdit_Address->setText(path);

	QFileInfo fileInfo(path);
	QString fileName = fileInfo.fileName();		//获取文件名，结果为"xxxx.stl"
	ui.lineEdit_NodeName->setText(fileName);
}

void CFormSetFix::slotSetDone()
{
	CStringTranslator trans_tool;
	// 复制模型到指定目录
	local_dir = "../../Model/Fixture/";

	QString path = ui.lineEdit_Address->text();
	QFileInfo fileInfo(path);
	QString fileName = fileInfo.fileName();		//获取文件名，结果为"xxxx.stl"

	if (!copyFileToPath(path, local_dir + fileName, true))
	{
		QMessageBox::warning(nullptr, "警告！", "导入模型失败！");
	}
	else
	{
		QMessageBox::warning(nullptr, "提示！", "导入模型成功！");
	}

	double x1 = ui.lineEdit_X1->text().toDouble();
	double y1 = ui.lineEdit_Y1->text().toDouble();
	double z1 = ui.lineEdit_Z1->text().toDouble();
	double rx1 = ui.lineEdit_RX1->text().toDouble();
	double ry1 = ui.lineEdit_RY1->text().toDouble();
	double rz1 = ui.lineEdit_RZ1->text().toDouble();

	double x2 = ui.lineEdit_X2->text().toDouble();
	double y2 = ui.lineEdit_Y2->text().toDouble();
	double z2 = ui.lineEdit_Z2->text().toDouble();
	double rx2 = ui.lineEdit_RX2->text().toDouble();
	double ry2 = ui.lineEdit_RY2->text().toDouble();
	double rz2 = ui.lineEdit_RZ2->text().toDouble();

	InfoSetting _input_setting;
	_input_setting.model_name = trans_tool.QString_To_stdString(fileName);
	_input_setting.trans_from_last.setValue(x1, y1, z1, rx1, ry1, rz1);
	_input_setting.trans_from_inner.setValue(x2, y2, z2, rx2, ry2, rz2);
	_input_setting.model_path = trans_tool.QString_To_stdString(local_dir + fileName);
	_input_setting.color.R = 0.0;
	_input_setting.color.G = 1.0;
	_input_setting.color.B = 0.0;

	static_cast<repository_machineNode*>(ctl_object)->set_InitialName(_input_setting);
	static_cast<repository_machineNode*>(ctl_object)->set_InitialState(_input_setting);

	singleton<repository_fixtures>::get_instance()->insert_fixture(_input_setting);

	close();
}

//拷贝文件：
bool CFormSetFix::copyFileToPath(QString sourceDir, QString toDir, bool coverFileIfExist)
{
	toDir.replace("\\", "/");
	if (sourceDir == toDir) {
		return true;
	}
	if (!QFile::exists(sourceDir)) {
		return false;
	}
	QDir* createfile = new QDir;
	bool exist = createfile->exists(toDir);
	if (exist) {
		if (coverFileIfExist) {
			createfile->remove(toDir);
		}
	}//end if

	if (!QFile::copy(sourceDir, toDir))
	{
		return false;
	}
	return true;
}
