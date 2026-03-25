#pragma once
#include <QString>

class CStringTranslator
{
public:
	CStringTranslator();
	~CStringTranslator();

	std::string      QString_To_stdString(QString _str);

	std::string      Double_To_stdString(double _val);

private:
	std::string      gbk_to_utf8(const char* strGBK);
	int              GBKToUTF8(unsigned char* lpGBKStr, unsigned char* lpUTF8Str, int nUTF8StrLen);
};

