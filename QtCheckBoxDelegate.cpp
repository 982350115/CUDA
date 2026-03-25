#include "stdafx.h"

#include <QCheckBox>
#include <QApplication>
#include <QMouseEvent>
#include <QPixmapCache>
#include <QPainter>
#include "QtCheckBoxDelegate.h"

//QtCheckBoxDelegate::QtCheckBoxDelegate(QObject *parent)
//	: QStyledItemDelegate(parent)
//{}
//
//QtCheckBoxDelegate::~QtCheckBoxDelegate()
//{}


QtCheckBoxDelegate::QtCheckBoxDelegate(QtCheckBoxDelegate::CheckBoxPaintType type, QWidget* parent)
	: QStyledItemDelegate(parent)
{
	initCheckBoxPixmaps(type);
}

QtCheckBoxDelegate::~QtCheckBoxDelegate()
{
	delete mCheckedPix;
	delete mUnCheckedPix;
}

void QtCheckBoxDelegate::initCheckBoxPixmaps(QtCheckBoxDelegate::CheckBoxPaintType type)
{
	switch (type)
	{
	case CheckBoxPaintType::SysControl:
		initCheckBoxPixmapBySysControl("checked", true);
		initCheckBoxPixmapBySysControl("unchecked", false);
		break;
	case CheckBoxPaintType::OwnerDraw:
		initCheckBoxPixmapByOwnerDraw("checked", true);
		initCheckBoxPixmapByOwnerDraw("unchecked", false);
		break;
	case CheckBoxPaintType::DrawImage:
		initCheckBoxPixmapByDrawImage("checked", true);
		initCheckBoxPixmapByDrawImage("unchecked", false);
		break;
	default:
		break;
	}
}

void QtCheckBoxDelegate::initCheckBoxPixmapBySysControl(const QString& key, bool checked)
{
	QPixmap* pix = new QPixmap(13, 13);
	QPainter painter(pix);

	QStyleOptionToolButton style;
	style.iconSize = QSize(13, 13);
	style.state = checked ? QStyle::State_On : QStyle::State_Off;
	style.state |= QStyle::State_Enabled;
	style.rect = QRect(0, 0, 13, 13);
	QCheckBox box;
	QApplication::style()->drawPrimitive(QStyle::PE_IndicatorCheckBox, &style, &painter, &box);

	if (checked)
		mCheckedPix = pix;
	else
		mUnCheckedPix = pix;
}

void QtCheckBoxDelegate::initCheckBoxPixmapByOwnerDraw(const QString& key, bool checked)
{
	QPixmap* pix = new QPixmap(13, 13);
	QPainter painter(pix);
	painter.setPen(QColorConstants::Green);

	QRect rect(0, 0, 13, 13);
	// 抗锯齿
	painter.setRenderHint(QPainter::Antialiasing);
	painter.setBrush(QBrush(QColorConstants::White));
	painter.drawRect(rect);

	if (checked)
	{
		QPointF points[3] = {
			QPointF(rect.x() + rect.width() * 2 / 11, rect.y() + rect.height() * 6 / 11),
			QPointF(rect.x() + rect.width() * 4 / 11, rect.y() + rect.height() * 8 / 11),
			QPointF(rect.x() + rect.width() * 9 / 11, rect.y() + rect.height() * 3 / 11),
		};

		painter.setPen(QPen(QBrush(QColorConstants::Green), 2));
		painter.drawPolyline(points, 3);
	}

	if (checked)
		mCheckedPix = pix;
	else
		mUnCheckedPix = pix;
	// 也可直接放入QPixmapCache中去，此处就简单处理更高效些
	//QPixmapCache::insert(key, pix);
}

void QtCheckBoxDelegate::initCheckBoxPixmapByDrawImage(const QString& key, bool checked)
{
	QPixmap* pix = new QPixmap(checked ? ":/image/checked.png" : ":/image/unchecked.png");

	if (checked)
		mCheckedPix = pix;
	else
		mUnCheckedPix = pix;
}


void QtCheckBoxDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
	QStyleOptionViewItem viewOption(option);
	initStyleOption(&viewOption, index);
	if (viewOption.state.testFlag(QStyle::State_HasFocus))
		viewOption.state ^= QStyle::State_HasFocus;

	QStyledItemDelegate::paint(painter, option, index);

	bool checked = index.data(Qt::UserRole).toBool();

	QPixmap* pix = checked ? mCheckedPix : mUnCheckedPix;
	if (pix)
	{
		// 居中显示
		QRect rect = pix->rect();
		int offsetX = option.rect.width() / 2 - rect.width() / 2;
		int offsetY = option.rect.height() / 2 - rect.height() / 2;
		rect.translate(option.rect.x() + offsetX, option.rect.y() + offsetY);
		painter->drawPixmap(rect, *pix);
	}
}

bool QtCheckBoxDelegate::editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index)
{
	if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick)
	{
		// 鼠标单双击切换选中状态
		QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
		if (option.rect.contains(mouseEvent->pos()))
		{
			model->setData(index, !model->data(index, Qt::UserRole).toBool(), Qt::UserRole);
		}
	}
	return QStyledItemDelegate::editorEvent(event, model, option, index);
}
