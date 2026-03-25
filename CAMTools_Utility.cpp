#include "stdafx.h"


#include "camtools_utility.h"

camtools_utility::camtools_utility()
{
}

camtools_utility::~camtools_utility()
{
}

QString camtools_utility::ToQString(const std::wstring& _str)
{
	std::string name = camtools_utility::wstring2string(_str);
	QString q1 = QString::fromUtf8(name.data());
	return q1;
}


QString camtools_utility::ToQString(const std::string& _str)
{
	QString q1 = QString::fromUtf8(_str.data());
	return q1;
}

std::wstring camtools_utility::ToWString(const QString& _str)
{
	QByteArray a = _str.toUtf8();
	std::string strrr(a.data());
	std::wstring path_name = camtools_utility::string2wstring(strrr);
	return path_name;
}

std::wstring camtools_utility::string2wstring(std::string str)
{
	std::wstring wstr(str.length(), L' ');
	std::copy(str.begin(), str.end(), wstr.begin());
	return wstr;
}

std::string camtools_utility::wstring2string(std::wstring wstr)
{
	std::string str(wstr.length(), ' ');
	std::copy(wstr.begin(), wstr.end(), str.begin());
	return str;
}