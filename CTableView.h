#pragma once
#include "defines_qt.h"
#include <QTableView>
#include "BufferFile.h"
#include "Observer.h"

class CTableView  : public QTableView, Observer
{
	Q_OBJECT

public:
	CTableView(QWidget *parent = nullptr);
	~CTableView();

	void initialTable();
	void showPage(int _page_counter);
	void clearPage();

public slots:
	void slot_clicked(const QModelIndex& index);
	void slot_doubleClicked(const QModelIndex& index);

public:
	virtual void Update(SubjectRaw& subject);

private:
	QStandardItemModel model_view;

	std::vector<InfoGCodes> GCodeFile;

	int num_all = 0;
	int num_all_pages = 0;
	int counter_page  = 0;
	int num_every_page = 500;

public slots:
	void slot_update_page(int _pageVal);

signals:
	void sendMaxRang(int _maxVal);
	void sendSimuLineId(int _lineID);
};
