#include "stdafx.h"
#include "CFormSetHandle.h"
#include "repository_handle.h"
#include "repository_handles.h"
#include "repository_handles_extension.h"
#include "repository_tools.h"
#include "defines_qt.h"
#include "CStringTranslator.h"

CFormSetHandle::CFormSetHandle(QWidget* parent, robot_component* _cobject/*QWidget *parent*/)
	//: QWidget(parent)
{
	ui.setupUi(this);
	//// 将widget设置成模态
	//this->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
	//this->setWindowModality(Qt::WindowModal);//阻挡父亲窗口内其他控件，除非本dialog关闭

	ctl_object = new repository_handle();
	ctl_object = _cobject;

	std::string str = ctl_object->get_name();
	ui.lineEdit_NodeName->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
	setInitial();

}

CFormSetHandle::~CFormSetHandle()
{}

void CFormSetHandle::setInitial()
{
	transform_matrix_ptr _local_m = ctl_object->get_local_transform();
	CRobotParaEuler local_euler = _local_m->GetRobotEuler();
	transform_matrix_ptr _inner_m = ctl_object->get_inner_transform();
	CRobotParaEuler inner_euler = _inner_m->GetRobotEuler();

	ui.lineEdit_HandleLength->setText(QString::number(-1*local_euler.z_, 'f', 2));
	ui.lineEdit_StretchLength->setText(QString::number(-1*local_euler.z_ - inner_euler.z_, 'f', 2));
}

void CFormSetHandle::slotInputModel()
{
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(this,
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	ui.lineEdit_Address->setText(path);

	QFileInfo fileInfo(path);
	QString fileName = fileInfo.baseName();		//获取文件名，结果为"xxxx"没有".stl"
	ui.lineEdit_NodeName->setText(fileName);
}

void CFormSetHandle::slotSetDone()
{
	// 复制模型到指定目录
	if (ctl_object->get_name() == "刀柄")
	{
		local_dir = "../../Model/Tools/handle/";
	}
	else if (ctl_object->get_name() == "加长杆")
	{
		local_dir = "../../Model/Tools/handle_e/";
	}
	else if (ctl_object->get_name() == "刀具")
	{
		local_dir = "../../Model/Tools/tool/";
	}

	QString path = ui.lineEdit_Address->text();
	QFileInfo fileInfo(path);
	QString fileName = fileInfo.fileName();		//获取文件名

	if (!copyFileToPath(path, local_dir + fileName + ".STL", true))
	{
		QMessageBox::warning(nullptr, "警告！", "导入模型失败！");
	}
	else
	{
		QMessageBox::warning(nullptr, "提示！", "导入模型成功！");
	}

	// 设置到刀具零件
	double _len = ui.lineEdit_HandleLength->text().toDouble();   // 总长度
	double _slen = ui.lineEdit_StretchLength->text().toDouble(); // 实际深处长度

	InfoSetting _input_setting;
	_input_setting.handle_length = _len;
	_input_setting.handle_stretch_length = _slen;
	_input_setting.color.R = 0.0;
	_input_setting.color.G = 1.0;
	_input_setting.color.B = 0.0;

	CStringTranslator tool;
	_input_setting.model_path = tool.QString_To_stdString(local_dir + fileName);
	_input_setting.model_name = tool.QString_To_stdString(fileName);

	if (ctl_object->get_name() == "刀柄")
	{
		singleton<repository_handles>::get_instance()->insert_handle(_input_setting);
	}
	else if (ctl_object->get_name() == "加长杆")
	{
		singleton<repository_handles_extension>::get_instance()->insert_handleE(_input_setting);
	}

	static_cast<repository_machineNode*>(ctl_object)->set_InitialName(_input_setting);
	static_cast<repository_machineNode*>(ctl_object)->set_InitialState(_input_setting);

	close();
}

//拷贝文件：
bool CFormSetHandle::copyFileToPath(QString sourceDir, QString toDir, bool coverFileIfExist)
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

