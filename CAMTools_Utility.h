#pragma once
#include "camtoolsqilib_global.h"

class CAMTOOLSQILIB_EXPORT camtools_utility
{
public:
	camtools_utility();
	~camtools_utility();


	static std::wstring string2wstring(std::string str);
	static std::string wstring2string(std::wstring wstr);

	static QString		ToQString(const std::string& _str);
	static QString		ToQString(const std::wstring& _str);
	static std::wstring ToWString(const QString& _str);
};

