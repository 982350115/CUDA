#pragma once
#include "robot_component.h"
#include <QWidget>

class CFormInterfaceBase  : public QWidget
{
	Q_OBJECT

public:
	CFormInterfaceBase(QWidget*parent = nullptr, robot_component* _cobject = nullptr);
	~CFormInterfaceBase();

	virtual void receiveClickedInfo(QString) {};

	std::string toSTDString(QString _str);
	std::string gbk_to_utf8(const char* strGBK);
	int         GBKToUTF8(unsigned char* lpGBKStr, unsigned char* lpUTF8Str, int nUTF8StrLen);

protected:
	//PTR_robot_component ctl_object;
	robot_component*        ctl_object;
};

typedef std::shared_ptr<CFormInterfaceBase> PTR_FormInterfaceBase;
