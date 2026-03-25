#ifndef CAMTOOLSTREEVIEW_H
#define CAMTOOLSTREEVIEW_H

#include <QTreeView>

class QDocTreeViewObserver;
class CAMToolsTreeView : public QTreeView
{
	Q_OBJECT

public:
	CAMToolsTreeView(QWidget* parent);
	~CAMToolsTreeView();

	virtual void mouseDoubleClickEvent(QMouseEvent* event) override;
	virtual void mousePressEvent(QMouseEvent* event) override;
	virtual void keyPressEvent(QKeyEvent* event) override;

	QDocTreeViewObserver* observer_ = nullptr;

private:

private slots:
	void onCustomContextMenu(const QPoint& point);
};


class QDocTreeViewObserver
{
public:
	QDocTreeViewObserver();
	~QDocTreeViewObserver();

	virtual void OnUpdate(robot_component* _compopnent) = 0;
};

#endif // CAMTOOLSTREEVIEW_H
