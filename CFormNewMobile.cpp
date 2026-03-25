#include "stdafx.h"
#include "CFormNewMobile.h"
#include <QScrollArea>
#include <QPushButton>
#include <QGridLayout>
#include <QtSql\QSqlTableModel>
#include "QBasicIconTextBtn.h"

CFormNewMobile::CFormNewMobile(QWidget *parent)
	//: QWidget(parent)
{
	ui.setupUi(this);

	tableName_ = "MobileBrand";
	imgPathStr_ = ".//Warehouse/Picture/mobile/";

	//readDatabase();
	readStreamFile();

	initialForm();
}

CFormNewMobile::~CFormNewMobile()
{}

void CFormNewMobile::receiveClickedInfo(QString _robotName)
{
	emit signal_NewMobileName(_robotName);
}

void CFormNewMobile::initialForm()
{
	// 总的控件个数
	int widget_count = brand_num;

	// 一行有多少个控件（列）
	int column_count = 3;

	// 一个控件的宽度(要求是个integer整数类型）
	btn_width = int((ui.scrollArea_Bts->width() - 50) / column_count);

	QGridLayout* pLayout = new QGridLayout();//网格布局

	int pos_x = ui.scrollArea_Bts->x();
	int pos_y = ui.scrollArea_Bts->y();

	for (int i = 0; i < widget_count; i++)
	{
		QBasicIconTextBtn* bt_p = new QBasicIconTextBtn(this, QBoxLayout::TopToBottom);

		int row = i / 3;
		int col = i % 3;

		bt_p->setFixedSize(btn_width, btn_width);

		// 设置位置
		bt_p->move(pos_x + col * btn_width, pos_y + row * btn_width);

		// 显示文本
		QString str = brand_names.at(i);
		QString imgPath = imgPathStr_ + str + ".png"; // 背景图片文件路径
		bt_p->setText(str);

		// 显示图片
		bt_p->setIconSize(imgPath, btn_width, btn_width);

		pLayout->addWidget(bt_p, row, col);//把按钮添加到布局控件中
	}

	ui.scrollArea_Bts->widget()->setLayout(pLayout);//把布局放置到QScrollArea的内部QWidget中
}

void CFormNewMobile::readDatabase()
{
	bool if_read = true;

	sql_brand = QSqlDatabase::addDatabase("QSQLITE", "BRAND");
	QString currentPath = QDir::currentPath();
	QString dataName = currentPath + "/sql_robot.db3";
	sql_brand.setDatabaseName(dataName);
	if (!sql_brand.open())
	{
		QMessageBox::information(NULL, "Warnning", dataName /*+ "无法打开数据库！"*/);
		qDebug() << "无法建立数据库连接";
		if_read = false;
	}

	if (if_read)
	{
		QSqlQuery query(sql_brand); //执行操作类对象

		QString order = "SELECT * FROM ";
		order = order + tableName_;
		query.prepare(order);
		query.exec(); //执行

		QSqlTableModel* tableModel = new QSqlTableModel(this, sql_brand);
		QString TableName = "MobileBrand";
		tableModel->setTable(TableName);
		tableModel->select();
		int nRecordCount = tableModel->rowCount();
		int nColumnCount = tableModel->columnCount();

		QSqlRecord recode = query.record(); //recode保存查询到一些内容信息，如表头、列数等等

		int column = recode.count(); //获取读取结果的列数

		brand_num = nRecordCount;

		QString s1 = recode.fieldName(0); //获取第0列的列名

		int i = 0;
		while (query.next())
		{
			QString str = query.value("name").toString();

			brand_names.push_back(str);

			i++;
		}
	}
}

void CFormNewMobile::resizeEvent(QResizeEvent* size)
{
	ui.scrollArea_Bts->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	ui.scrollArea_Bts->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void CFormNewMobile::readStreamFile()
{
	QString filePath = "../../model/Mobile/";

	QDir sysfile(filePath);
	QStringList names = sysfile.entryList(QDir::Dirs);

	brand_num = names.size();

	for (int i = 0; i < brand_num; i++)
	{
		brand_names.push_back(names.at(i));
	}
}