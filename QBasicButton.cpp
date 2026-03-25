#include "stdafx.h"
#include "QBasicButton.h"

#include <QPushButton>
#include <QStylePainter>
#include <QStyleOptionButton>
#include <QLayout>
#include <QLabel>

QBasicButton::QBasicButton(QWidget *parent)
	: QPushButton(parent)
{
	connect(&m_cTimer, SIGNAL(timeout()), this, SLOT(slotTimerTimeOut()));
}

QBasicButton::~QBasicButton()
{}

void QBasicButton::paintEvent(QPaintEvent*)
{
	//Set the style of painting as a button and make it have some properties of the button
	QStylePainter p(this);
	QStyleOptionButton option;
	initStyleOption(&option);
	p.drawControl(QStyle::CE_PushButton, option);
}

void QBasicButton::mousePressEvent(QMouseEvent* e)
{
	qDebug() << "QBasicButton::mousePressEvent" ;
	m_cTimer.start(200);
}

void QBasicButton::mouseDoubleClickEvent(QMouseEvent* event)
{
	m_cTimer.stop();
	qDebug() << "QBasicButton::mouseDoubleClickEvent" ;
	onDoubleClickButton();
}

void QBasicButton::slotTimerTimeOut()
{
	m_cTimer.stop();
	mouseClicked();
}

void QBasicButton::mouseClicked()
{
	qDebug() << "QBasicButton::mouseClicked" ;
	onClickButton();
}

void QBasicButton::onClickButton()
{

}

void QBasicButton::onDoubleClickButton()
{

}


