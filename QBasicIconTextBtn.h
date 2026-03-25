#pragma once
#include "camtoolsqilib_global.h"
#include "QBasicButton.h"
#include <QSpacerItem>
#include <QPushButton>
#include <QStylePainter>
#include <QStyleOptionButton>
#include <QLayout>
#include <QLabel>
#include "CFormInterfaceBase.h"

class CAMTOOLSQILIB_EXPORT QBasicIconTextBtn  : public QBasicButton
{
	Q_OBJECT

public:
	explicit QBasicIconTextBtn(QWidget* parent = nullptr, QBoxLayout::Direction dir = QBoxLayout::LeftToRight);
	~QBasicIconTextBtn();

public:
	virtual void onClickButton();
	virtual void onDoubleClickButton();

public:
	void setIconSize(QString iconPath, int width, int height);
	void setTextFont(QString text, QFont& font);
	void setText(QString text);
	void setDistance(int distance);
	void setTextStyle(QString style);
private:
	void getNextPos(QBoxLayout::Direction dir, int& row, int& colum);
	void initLayout(QBoxLayout::Direction dir);

protected:
	QPixmap* pix;
	QLabel* iconLab;
	QLabel* textLab;
	QSpacerItem* distanceItem;
	QLayout* layout;
	CFormInterfaceBase* parentForm;

};
