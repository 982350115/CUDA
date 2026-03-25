#include "stdafx.h"
#include "CFormSetTool.h"
#include "repository_tool.h"
#include "CStringTranslator.h"

CFormSetTool::CFormSetTool(QWidget* parent, robot_component* _cobject/*QWidget *parent*/)
	//: QWidget(parent)
{
	ui.setupUi(this);

	ctl_object = new repository_tool();
	ctl_object = _cobject;

	setInitial();
}

CFormSetTool::~CFormSetTool()
{}

void CFormSetTool::setInitial()
{
	std::string str = ctl_object->get_name();

	InfoSetting info = std::static_pointer_cast<repository_tool>(ctl_object->shared_from_this())->get_info();

	ui.lineEdit_ToolName->setText(QString::fromUtf8(info.model_name.c_str()));
	ui.lineEdit_ToolLength->setText(QString::number(info.tool_length, 'f', 2));   // 总长度
	ui.lineEdit_ToolRadius->setText(QString::number(info.tool_radius, 'f', 2));   // 半径
	ui.lineEdit_ToolLength_Stretch->setText(QString::number(info.tool_stretch_length, 'f', 2));   // 半径

	//ui.lineEdit_ToolName->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
	//ui.lineEdit_ToolLength->setText(QString::number(std::static_pointer_cast<repository_tool>(ctl_object->shared_from_this())->get_length(), 'f', 2));   // 总长度
	//ui.lineEdit_ToolRadius->setText(QString::number(std::static_pointer_cast<repository_tool>(ctl_object->shared_from_this())->get_radius(), 'f', 2));   // 半径

	switch (typeChoose)
	{
	case Cylinder_FlatEnd:
		ui.radioBt_FlatEnd->setChecked(true);
		ui.radioBt_BallEnd->setChecked(false);
		break;
	case Cylinder_BallEnd:
		ui.radioBt_FlatEnd->setChecked(false);
		ui.radioBt_BallEnd->setChecked(true);
		break;
	default:
		break;
	}
}

void CFormSetTool::slotOnBtToolFlat()
{
	ui.radioBt_FlatEnd->setChecked(true);
	ui.radioBt_BallEnd->setChecked(false);
	typeChoose = Cylinder_FlatEnd;
}

void CFormSetTool::slotOnBtToolBall()
{
	ui.radioBt_FlatEnd->setChecked(false);
	ui.radioBt_BallEnd->setChecked(true);
	typeChoose = Cylinder_BallEnd;
}

void CFormSetTool::slotDone()
{
	InfoSetting _input_setting;

	CStringTranslator transTool;

	double _len_s = ui.lineEdit_ToolLength_Stretch->text().toDouble();   // 伸出长度
	double _len = ui.lineEdit_ToolLength->text().toDouble();   // 总长度
	double _rad = ui.lineEdit_ToolRadius->text().toDouble();   // 半径
	QString q_str = ui.lineEdit_ToolName->text();
	std::string s_str = transTool.QString_To_stdString(q_str);

	if (_len > 0.1 && _rad > 0.1 && _len_s > 0.1)
	{
		_input_setting.tool_stretch_length = _len_s;
		_input_setting.tool_length = _len;
		_input_setting.tool_radius = _rad;
		_input_setting.model_path = "../../Model/Tools/tool/" + s_str + ".STL";
		_input_setting.model_name = s_str + ".STL";
		_input_setting.color.R = 0.0;
		_input_setting.color.G = 1.0;
		_input_setting.color.B = 0.0;

		static_cast<repository_machineNode*>(ctl_object)->set_InitialName(_input_setting);
		static_cast<repository_machineNode*>(ctl_object)->set_InitialState(_input_setting);

		switch (typeChoose)
		{
		case Cylinder_FlatEnd:
			std::static_pointer_cast<repository_tool>(ctl_object->shared_from_this())->create_tool_flatEnd(_input_setting);
			break;
		case Cylinder_BallEnd:
			std::static_pointer_cast<repository_tool>(ctl_object->shared_from_this())->create_tool_ballEnd(_input_setting);
			break;
		default:
			break;
		}

		close();
	}
	else
	{
		QMessageBox::warning(nullptr, "警告！", "刀具长度和半径不应该为零！");
	}

}