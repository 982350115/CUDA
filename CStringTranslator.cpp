#include "stdafx.h"
#include "CStringTranslator.h"
#include <iostream>
#include <sstream>
#include <iomanip>

CStringTranslator::CStringTranslator()
{

}

CStringTranslator::~CStringTranslator()
{

}

std::string  CStringTranslator::QString_To_stdString(QString _str)
{
	std::string res;
	//res = std::string(_str.toLocal8Bit().data());
	res = gbk_to_utf8(_str.toLocal8Bit().data()).c_str();
	return res;
}

std::string CStringTranslator::Double_To_stdString(double _val)
{
	std::ostringstream streamObj;
	// 设置浮点数的精度为precision，并且不进行舍入操作
	streamObj << std::fixed << std::setprecision(5) << _val;
	return streamObj.str();
}

int CStringTranslator::GBKToUTF8(unsigned char* lpGBKStr, unsigned char* lpUTF8Str, int nUTF8StrLen)
{
	UINT codepage = 936;
	wchar_t* lpUnicodeStr = NULL;
	int nRetLen = 0;

	if (!lpGBKStr)  //如果GBK字符串为NULL则出错退出
		return 0;

	nRetLen = ::MultiByteToWideChar(codepage, 0, (char*)lpGBKStr, -1, NULL, NULL);  //获取转换到Unicode编码后所需要的字符空间长度
	lpUnicodeStr = new WCHAR[nRetLen + 1];  //为Unicode字符串空间
	nRetLen = ::MultiByteToWideChar(codepage, 0, (char*)lpGBKStr, -1, lpUnicodeStr, nRetLen);  //转换到Unicode编码
	if (!nRetLen)  //转换失败则出错退出
		return 0;

	nRetLen = ::WideCharToMultiByte(65001, 0, lpUnicodeStr, -1, NULL, 0, NULL, NULL);  //获取转换到UTF8编码后所需要的字符空间长度

	if (!lpUTF8Str)  //输出缓冲区为空则返回转换后需要的空间大小
	{
		if (lpUnicodeStr)
			delete[]lpUnicodeStr;
		return nRetLen;
	}

	if (nUTF8StrLen < nRetLen)  //如果输出缓冲区长度不够则退出
	{
		if (lpUnicodeStr)
			delete[]lpUnicodeStr;
		return 0;
	}

	nRetLen = ::WideCharToMultiByte(65001, 0, lpUnicodeStr, -1, (char*)lpUTF8Str, nUTF8StrLen, NULL, NULL);  //转换到UTF8编码

	if (lpUnicodeStr)
		delete[]lpUnicodeStr;

	return nRetLen;
}

//gbk转utf-8
std::string CStringTranslator::gbk_to_utf8(const char* strGBK)
{
	int nRetLen = 0;
	char* lpUTF8Str = NULL;

	nRetLen = GBKToUTF8((unsigned char*)strGBK, NULL, NULL);
	lpUTF8Str = new char[nRetLen + 1];
	nRetLen = GBKToUTF8((unsigned char*)strGBK, (unsigned char*)lpUTF8Str, nRetLen);
	if (nRetLen) {
		std::string res = std::string(lpUTF8Str);
		delete[] lpUTF8Str;
		return res;
	}
	else {
		if (lpUTF8Str)
			delete[]lpUTF8Str;
	}
	return "";
}