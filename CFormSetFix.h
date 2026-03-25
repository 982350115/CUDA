#pragma once

#include <QWidget>
#include "ui_CFormSetFix.h"

#include "CFormInterfaceBase.h"

class CFormSetFix : public CFormInterfaceBase/*: public QWidget*/
{
	Q_OBJECT

public:
	CFormSetFix(QWidget* parent = nullptr, robot_component* _cobject = nullptr/*QWidget *parent = nullptr*/);
	~CFormSetFix();

	void setInitial();
	bool copyFileToPath(QString sourceDir, QString toDir, bool coverFileIfExist);

public slots:
	void slotSetDone();
	void slotInputModel();

private:
	Ui::CFormSetFixClass ui;

private:
	QString local_dir;
};

typedef std::shared_ptr<CFormSetFix> PTR_FormSetFix;
