#pragma once

#include <QScrollBar>

class CQScrollBar  : public QScrollBar
{
	Q_OBJECT

public:
	CQScrollBar(QWidget *parent = nullptr);
	~CQScrollBar();

public slots:
	void slot_setRang(int _maxVal);
	void scrollBarMoved(int _scrVal);

signals:
	void signal_setPage(int _pageVal);
};
