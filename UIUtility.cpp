#include "stdafx.h"
#include <windows.h>

#include <QTableView>
#include <QHeaderView>
//#include <QTextCodec.h>

#include "UIUtility.h"

//std::wstring UIUtility::string2wstring(std::string str)
//{
//	std::wstring wstr(str.length(), L' ');
//	std::copy(str.begin(), str.end(), wstr.begin());
//	return wstr;
//}
//
//std::string UIUtility::wstring2string(std::wstring wstr)
//{
//	std::string str(wstr.length(), ' ');
//	std::copy(wstr.begin(), wstr.end(), str.begin());
//	return str;
//}

UIUtility::UIUtility()
{
}


UIUtility::~UIUtility()
{
}

void UIUtility::initTableView(QTableView* _table, bool resize)
{
	QHeaderView* headerView = _table->horizontalHeader();
	if (resize)
	{
		headerView->setSectionResizeMode(QHeaderView::Stretch);
	}
	headerView->setHighlightSections(false);
	_table->setSelectionBehavior(QAbstractItemView::SelectRows);
	_table->setSelectionMode(QAbstractItemView::SingleSelection);
	_table->setStyleSheet("QHeaderView::section { background-color:rgba(230, 230, 230) }");
}

void UIUtility::ShowMessage(const std::wstring& _str)
{
	QString dlgTitle = QString::fromStdWString(L"消息框");
	QString strInfo = QString::fromStdWString(_str);
	QMessageBox::information(nullptr,
		dlgTitle,
		strInfo,
		QMessageBox::Ok, 
		QMessageBox::NoButton);
}

void UIUtility::ShowMessage(const std::string& _str)
{
	QString dlgTitle = QString::fromStdWString(L"消息框");
	QString strInfo = QString::fromStdString(_str);
	QMessageBox::information(nullptr,
		dlgTitle,
		strInfo,
		QMessageBox::Ok,
		QMessageBox::NoButton);
}

//QString UIUtility::ToQString(const std::wstring& _str)
//{
//	std::string name = UIUtility::wstring2string(_str);
//	QString q1 = QString::fromUtf8(name.data());
//	return q1;
//}
//
//
//QString UIUtility::ToQString(const std::string& _str)
//{
//	QString q1 = QString::fromUtf8(_str.data());
//	return q1;
//}
//
//std::wstring UIUtility::ToWString(const QString& _str)
//{
//	QByteArray a = _str.toUtf8();
//	std::string strrr(a.data());
//	std::wstring path_name = UIUtility::string2wstring(strrr);
//	return path_name;
//}
