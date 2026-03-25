#pragma once

#include <QDialog>
#include "ui_CFormSetMobile.h"
#include "CMobileRecord.h"

class CFormSetMobile : public QDialog
{
	Q_OBJECT

public:
	CFormSetMobile(QDialog *parent = nullptr);
	~CFormSetMobile();

private:
	Ui::CFormSetMobileClass ui;

	void copyFile(QString originFilePath, QString destFilePath);

public slots:
	void slotAddFlange();
	void slotUploadPicture();
	void slotCheckX(bool _ifCheck);
	void slotCheckY(bool _ifCheck);
	void slotCheckZ(bool _ifCheck);
	void slotCheckRX(bool _ifCheck);
	void slotCheckRY(bool _ifCheck);
	void slotCheckRZ(bool _ifCheck);
	void slotInputModel();
	void slotEditColor(int row, int column);
	void slotSave();

private:
	CMobileRecord record_;
	QTableWidgetItem* clickedItem;

};
