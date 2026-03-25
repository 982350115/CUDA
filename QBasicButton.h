#pragma once
#include "camtoolsqilib_global.h"
#include <QPushButton>
#include <QTimer>

class CAMTOOLSQILIB_EXPORT QBasicButton  : public QPushButton
{
	Q_OBJECT

public:
	QBasicButton(QWidget *parent = nullptr);
	~QBasicButton();

public:
	virtual void onClickButton();
	virtual void onDoubleClickButton();

protected:
	void paintEvent(QPaintEvent*);

	void mousePressEvent(QMouseEvent* e);
	void mouseDoubleClickEvent(QMouseEvent* event);

public slots :
	void slotTimerTimeOut();
	void mouseClicked();

protected:
	QTimer m_cTimer;
};
