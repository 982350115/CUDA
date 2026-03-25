#pragma once

#include <QWidget>
#include "ui_CFormSetHandle.h"
#include "CFormInterfaceBase.h"
#include "robot_component.h"
#include "defines_typedef.h"


class CFormSetHandle : public CFormInterfaceBase/* : public QWidget*/
{
	Q_OBJECT

public:
	CFormSetHandle(QWidget* parent = nullptr, robot_component* _cobject = nullptr/*QWidget *parent = nullptr*/);
	~CFormSetHandle();

	void setInitial();
	bool copyFileToPath(QString sourceDir, QString toDir, bool coverFileIfExist);

signals:
	//void signal_NewHandle(InfoSetting info_handle);

public slots:
	void slotSetDone();
	void slotInputModel();

private:
	Ui::CFormSetHandleClass ui;

private:
	QString local_dir;
};
typedef std::shared_ptr<CFormSetHandle> PTR_FormSetHandle;

