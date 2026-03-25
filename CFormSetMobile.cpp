#include "stdafx.h"
#include "CFormSetMobile.h"
#include "defines_qt.h"

CFormSetMobile::CFormSetMobile(QDialog *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	ui.tableWidget_flange->setColumnCount(6);
	ui.tableWidget_inputModel->setColumnCount(4);

	connect(ui.tableWidget_inputModel, SIGNAL(cellDoubleClicked(int, int)), this, SLOT(slotEditColor(int, int)));
	//QSize table_flange_size =  ui.tableWidget_flange->size();
	//int table_flange_size_width = table_flange_size.rwidth();
	//for (int i = 0; i < 6; i++)
	//{
	//	ui.tableWidget_flange->setColumnWidth(i, table_flange_size_width / 6);
	//}
	//ui.tableWidget_flange->setRowCount(1);
}

CFormSetMobile::~CFormSetMobile()
{}

void CFormSetMobile::slotUploadPicture()
{
	QFileDialog fileDialog;
	QString curPath = QDir::currentPath();
	QString saveDir = fileDialog.getOpenFileName(this, "打开一个文件", curPath, "图片文件(*.png *.jpg *.jpeg *.bmp)");

	if (saveDir.isEmpty())
		return; //如果未选择文件，退出

	record_.picture_path_ = saveDir;

	QPixmap originalPixmap(saveDir);
	// 获取 QLabel 控件的大小
	QSize labelSize = ui.label_graph_mobile->size();
	// 根据 QLabel 控件的大小进行缩放
	QPixmap scaledPixmap = originalPixmap.scaled(labelSize, Qt::KeepAspectRatio);
	// 将缩放后的图片设置到 QLabel 上
	ui.label_graph_mobile->setPixmap(scaledPixmap);

	ui.label_graph_mobile->show();
}

void CFormSetMobile::slotCheckX(bool _ifCheck)
{
	record_.setFreedom(0, _ifCheck);
}

void CFormSetMobile::slotCheckY(bool _ifCheck)
{
	record_.setFreedom(1, _ifCheck);
}

void CFormSetMobile::slotCheckZ(bool _ifCheck)
{
	record_.setFreedom(2, _ifCheck);
}

void CFormSetMobile::slotCheckRX(bool _ifCheck)
{
	record_.setFreedom(3, _ifCheck);
}

void CFormSetMobile::slotCheckRY(bool _ifCheck)
{
	record_.setFreedom(4, _ifCheck);
}

void CFormSetMobile::slotCheckRZ(bool _ifCheck)
{
	record_.setFreedom(5, _ifCheck);
}

void CFormSetMobile::slotAddFlange()
{
	// 获取当前行数
	int row = ui.tableWidget_flange->rowCount();

	ui.tableWidget_flange->insertRow(row);
	QTableWidgetItem* newItem0 = new QTableWidgetItem(ui.lineEdit_Fx->text());
	QTableWidgetItem* newItem1 = new QTableWidgetItem(ui.lineEdit_Fy->text());
	QTableWidgetItem* newItem2 = new QTableWidgetItem(ui.lineEdit_Fz->text());
	QTableWidgetItem* newItem3 = new QTableWidgetItem(ui.lineEdit_Frx->text());
	QTableWidgetItem* newItem4 = new QTableWidgetItem(ui.lineEdit_Fry->text());
	QTableWidgetItem* newItem5 = new QTableWidgetItem(ui.lineEdit_Frz->text());
	ui.tableWidget_flange->setItem(row, 0, newItem0);
	ui.tableWidget_flange->setItem(row, 1, newItem1);
	ui.tableWidget_flange->setItem(row, 2, newItem2);
	ui.tableWidget_flange->setItem(row, 3, newItem3);
	ui.tableWidget_flange->setItem(row, 4, newItem4);
	ui.tableWidget_flange->setItem(row, 5, newItem5);

	CRobotParaEuler flange_para;
	flange_para.setValue(ui.lineEdit_Fx->text().toDouble(), ui.lineEdit_Fy->text().toDouble(), ui.lineEdit_Fz->text().toDouble(), ui.lineEdit_Frx->text().toDouble(), ui.lineEdit_Fry->text().toDouble(), ui.lineEdit_Frz->text().toDouble());

	record_.pushFlange(flange_para);
}

void CFormSetMobile::slotInputModel()
{
	QFileDialog fileDialog;
	
	QString     curPath  = QDir::currentPath();
	QStringList saveDir  = fileDialog.getOpenFileNames(this, "打开一个或多个文件", curPath, "图片文件(*.stl)");

	int fileNum = saveDir.size();
	for (int i = 0; i < fileNum; i++)
	{
		QFileInfo   fileinfo(saveDir.at(i));

		if (saveDir.isEmpty())
			return; //如果未选择文件，退出

		CMobilePart one_part;
		one_part.part_name = fileinfo.baseName();
		one_part.part_file = saveDir.at(i);

		QTableWidgetItem* newItem0 = new QTableWidgetItem(one_part.part_name);
		QTableWidgetItem* newItem1 = new QTableWidgetItem(one_part.part_file);
		int red   = one_part.part_color.red();
		int green = one_part.part_color.green();
		int blue  = one_part.part_color.blue();
		QTableWidgetItem* newItem2 = new QTableWidgetItem(QString::number(red) + ", " + QString::number(green) + ", " + QString::number(blue));
		int row = ui.tableWidget_inputModel->rowCount();

		QTableWidgetItem* newItem3;
		if (one_part.if_move)
		{
			newItem3 = new QTableWidgetItem(QString::number(1));
		}
		else
		{
			newItem3 = new QTableWidgetItem(QString::number(0));
		}
		
		ui.tableWidget_inputModel->insertRow(row);
		ui.tableWidget_inputModel->setItem(row, 0, newItem0);
		ui.tableWidget_inputModel->setItem(row, 1, newItem1);
		ui.tableWidget_inputModel->setItem(row, 2, newItem2);
		ui.tableWidget_inputModel->setItem(row, 3, newItem3);

		record_.pushPart(one_part);
	}

}

void CFormSetMobile::slotEditColor(int row, int column)
{
	if (column == 2)
	{
		QTableWidgetItem* clicked_item = ui.tableWidget_inputModel->item(row, column);

		QColor _color = QColorDialog::getColor(Qt::white, this);

		//判断返回的颜色是否有效
		if (_color.isValid())
		{
			//有效则改变颜色并发送信号
			int red   = _color.red();
			int green = _color.green();
			int blue  = _color.blue();

			clicked_item->setText(QString::number(red) + ", " + QString::number(green) + ", " + QString::number(blue));
			QBrush brush;
			brush.setColor(_color);
			clicked_item->setBackground(brush);

			record_.parts_.at(row).part_color = _color;
		}
	}
}

void CFormSetMobile::slotSave()
{
	record_.name_ = ui.lineEdit_fileName->text();
	
	if (!record_.name_.isEmpty())
	{
		QString filePath = "../../Model/Mobile/" + record_.name_;
		QDir dir(filePath);
		bool success = dir.mkdir(dir.absolutePath());

		if (success)
		{
			// 把STL文件复制进来
			int num_parts = record_.parts_.size();
			for (int i = 0; i < num_parts; i++)
			{
				QString originFilePath = record_.parts_.at(i).part_file;
				qDebug() << "originFilePath==" << originFilePath;
				QString destFilePath = filePath + "/" + record_.parts_.at(i).part_name + ".stl";
				qDebug() << "destFilePath==" << destFilePath;
				//如果已经存在，则删除原来的文件

				copyFile(originFilePath, destFilePath);

				record_.parts_.at(i).part_file = destFilePath;
			}

			// 把图片复制进来
			QString originFilePath = record_.picture_path_;
			//QString destFilePath = "./Warehouse/Picture/mobile/";
			QString destFilePath = filePath;
			copyFile(originFilePath, destFilePath + "/" + record_.name_ + ".png");

			// 设置基座坐标
			double _x  = ui.lineEdit_Gx->text().toDouble();
			double _y  = ui.lineEdit_Gy->text().toDouble();
			double _z  = ui.lineEdit_Gz->text().toDouble();
			double _rx = ui.lineEdit_Grx->text().toDouble();
			double _ry = ui.lineEdit_Gry->text().toDouble();
			double _rz = ui.lineEdit_Grz->text().toDouble();
			record_.base_.setValue(_x, _y, _z, _rx, _ry, _rz);

			// 设置运动情况
			int row = ui.tableWidget_inputModel->rowCount();
			for (int i = 0; i < row; i++)
			{
				QTableWidgetItem* clicked_item = ui.tableWidget_inputModel->item(i, 3);
				QString str = clicked_item->text();

				int id = str.toInt();

				if (id == 1)
				{
					record_.parts_.at(i).if_move = true;
				}
				else
				{
					record_.parts_.at(i).if_move = false;
				}
			}

			// 序列化
			if (success)
			{
				record_.serializeData(filePath + "/" + record_.name_ + ".mobile");
			}

			QMessageBox::information(this, "Info", "Save is done, OK!");
		}
		else
		{
			QMessageBox::information(this, "Info", "创建文件夹失败!");
		}
	}
}

void CFormSetMobile::copyFile(QString originFilePath, QString destFilePath)
{
	//QString originFilePath = record_.parts_.at(i).part_file;
	//qDebug() << "originFilePath==" << originFilePath;
	//QString destFilePath = filePath + record_.parts_.at(i).part_name;
	//qDebug() << "destFilePath==" << destFilePath;
	// 
	//如果已经存在，则删除原来的文件
	if (QFile::exists(destFilePath))
	{
		QFile::remove(destFilePath);
	}
	//开始复制
	QFile::copy(originFilePath, destFilePath);
}