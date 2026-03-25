#include "stdafx.h"
#include "CQScrollBar.h"

CQScrollBar::CQScrollBar(QWidget *parent) : QScrollBar(parent)
{
	this->setOrientation(Qt::Horizontal);
	this->setMinimum(0);
	connect(this, SIGNAL(valueChanged(int)), this, SLOT(scrollBarMoved(int)));
}

CQScrollBar::~CQScrollBar()
{}

void CQScrollBar::slot_setRang(int _maxVal)
{
	this->setMaximum(_maxVal);
}

void CQScrollBar::scrollBarMoved(int _scrVal)
{
	emit signal_setPage(_scrVal);
}
