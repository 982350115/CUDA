#include "stdafx.h"
#include "QBasicIconTextBtn.h"
#include <QBoxLayout>
#include "CFormNewRobot.h"

QBasicIconTextBtn::QBasicIconTextBtn(QWidget* parent, QBoxLayout::Direction dir) : QBasicButton(parent)
{
	parentForm = dynamic_cast<CFormInterfaceBase*>(parent);
	//this->setCheckable(true);
	int row = -1;
	int colum = -1;

	//根据传入的位置设置布局
	initLayout(dir);

	//初始化TextLabel和IconLabel
	pix = new QPixmap();
	iconLab = new QLabel(this);
	textLab = new QLabel(this);
	distanceItem = new QSpacerItem(10, 10, QSizePolicy::Expanding, QSizePolicy::Expanding);

	iconLab->setAlignment(Qt::AlignCenter);
	iconLab->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	textLab->setAlignment(Qt::AlignCenter);
	textLab->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

	getNextPos(dir, row, colum);

	//将文字和图片控件装进布局里面，布局会自动排列，并在这里添加了QSpacerItem，来控制文字和图片之间的间距
	layout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding));
	if (dir == QBoxLayout::BottomToTop || dir == QBoxLayout::RightToLeft) {
		layout->addWidget(textLab);
		layout->addItem(distanceItem);
		layout->addWidget(iconLab);
	}
	else {
		layout->addWidget(iconLab);
		layout->addItem(distanceItem);
		layout->addWidget(textLab);
	}

	layout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding));
	layout->setSpacing(0);
	layout->setContentsMargins(0, 0, 0, 0);

	this->setLayout(layout);
}

QBasicIconTextBtn::~QBasicIconTextBtn()
{}

void QBasicIconTextBtn::setIconSize(QString iconPath, int width, int height)
{
	pix->load(iconPath);
	iconLab->setMaximumSize(width, height);
	iconLab->setPixmap(*pix);
	iconLab->setScaledContents(true);
	//设置图片大小和是否填充满整个label,这里是保持原大小，不夸大填充
	pix->scaled(QSize(width, height), Qt::KeepAspectRatioByExpanding);
}

void QBasicIconTextBtn::setTextFont(QString text, QFont& font)
{
	//设置文字和字体大小
	textLab->setText(text);
	textLab->setFont(font);
}

void QBasicIconTextBtn::setText(QString text)
{
	//设置文字
	textLab->setText(text);
}

void QBasicIconTextBtn::setDistance(int distance)
{
	//设置文字和图片之间的间隙，重载spacer
	distanceItem->changeSize(distance, distance, QSizePolicy::Fixed, QSizePolicy::Fixed);
}

void QBasicIconTextBtn::setTextStyle(QString style)
{
	textLab->setStyleSheet(style);
}

void QBasicIconTextBtn::getNextPos(QBoxLayout::Direction dir, int& row, int& colum)
{
	if (row >= 0 && colum >= 0)
	{
		switch (dir)
		{
		case QBoxLayout::LeftToRight:
			colum++;
			break;
		case QBoxLayout::RightToLeft:
			colum--;
			break;
		case QBoxLayout::TopToBottom:
			row++;
			break;
		case QBoxLayout::BottomToTop:
			row--;
			break;
		}
	}
	else
	{
		switch (dir)
		{
		case QBoxLayout::LeftToRight:
		case QBoxLayout::TopToBottom:
			row = 0;
			colum = 0;
			break;
		case QBoxLayout::RightToLeft:
			row = 0;
			colum = 4;
			break;
		case QBoxLayout::BottomToTop:
			row = 4;
			colum = 0;
			break;
		}
	}
}

void QBasicIconTextBtn::initLayout(QBoxLayout::Direction dir)
{
	switch (dir)
	{
	case QBoxLayout::LeftToRight:
	case QBoxLayout::RightToLeft:
		layout = new QHBoxLayout();
		break;
	case QBoxLayout::TopToBottom:
	case QBoxLayout::BottomToTop:
		layout = new QVBoxLayout();
		break;
	default:
		//        qDebug()<<"out of range";
		layout = new QHBoxLayout();
		break;
	}
}

void QBasicIconTextBtn::onClickButton()
{
	// 单击事件
}

void QBasicIconTextBtn::onDoubleClickButton()
{
	// 双击事件
	QString str = textLab->text();

	//CFormNewRobot* fp = dynamic_cast<CFormNewRobot*>(parentForm);

	parentForm->receiveClickedInfo(str);
}

