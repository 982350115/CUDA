#include "stdafx.h"
#include "CFormRename.h"

CFormRename::CFormRename(QWidget *parent, robot_component* _cobject)
	//: QDialog(parent)
{
	ui.setupUi(this);
	ctl_object = _cobject;
}

CFormRename::~CFormRename()
{}

void CFormRename::showEvent(QShowEvent* event)
{
	ui.lineEdit_name->setText(QString::fromUtf8(ctl_object->get_name().c_str()));
}

void CFormRename::slotRenameOK()
{
	QString edit_text = ui.lineEdit_name->text();

	if (edit_text.isEmpty())
	{
		QMessageBox::information(this, "warning", "名字不能为空");
	} 
	else
	{
		std::string str = toSTDString(edit_text);
		ctl_object->set_name(str);
	}

	close();
}
