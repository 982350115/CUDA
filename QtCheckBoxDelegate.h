#pragma once


#include <QStyledItemDelegate>

class QPixmap;
class QtCheckBoxDelegate  : public QStyledItemDelegate
{
	Q_OBJECT

//public:
//	QtCheckBoxDelegate(QObject *parent);
//	~QtCheckBoxDelegate();

public:
	enum class CheckBoxPaintType : quint8
	{
		SysControl = 0, // 系统控件
		OwnerDraw = 1, // 自绘CheckBox
		DrawImage = 2, // 绘制图片
	};

public:
	explicit QtCheckBoxDelegate(CheckBoxPaintType type = CheckBoxPaintType::SysControl, QWidget* parent = nullptr);
	~QtCheckBoxDelegate();

	void initCheckBoxPixmaps(CheckBoxPaintType type);
	void initCheckBoxPixmapBySysControl(const QString& key, bool checked);
	void initCheckBoxPixmapByOwnerDraw(const QString& key, bool checked);
	void initCheckBoxPixmapByDrawImage(const QString& key, bool checked);

	// 虚函数
	void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
	bool editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index) override;

signals:

private:
	QPixmap* mCheckedPix = nullptr;
	QPixmap* mUnCheckedPix = nullptr;
};
