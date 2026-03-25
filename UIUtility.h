#pragma once
#include "camtoolsqilib_global.h"

class QTableView;

class CAMTOOLSQILIB_EXPORT UIUtility
{
public:
	UIUtility();
	~UIUtility();

	static void initTableView(QTableView* _table, bool resize = true);

	static void ShowMessage(const std::wstring& _str);
	static void ShowMessage(const std::string& _str);

	//static std::wstring string2wstring(std::string str);
	//static std::string wstring2string(std::wstring wstr);

	//static QString		ToQString(const std::string& _str);
	//static QString		ToQString(const std::wstring& _str);
	//static std::wstring ToWString(const QString& _str);
};

