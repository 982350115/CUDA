#pragma once

#include <QWidget>
#include "ui_CFormFrameSet.h"
#include "repository_station.h"
#include "repository_frame.h"
#include "CFormInterfaceBase.h"

class CFormFrameSet : public CFormInterfaceBase//QWidget
{
	Q_OBJECT

public:
	CFormFrameSet(QWidget* parent = nullptr, robot_component* _cobject = nullptr);
	~CFormFrameSet();

	void init();
	void updateComboxFrame(int _last_id);

public slots:
	void showEvent(QShowEvent* event);
	void slot_comboxChange(int _index);
	void slot_finishEdit();
	void updateEdit();

private:
	Ui::CFormFrameSetClass ui;

	std::vector<PTR_robot_component> frames_;
	CRobotMatrix           temp_reference;
};

typedef std::shared_ptr<CFormFrameSet> PTR_FormFrameSet;
