#pragma once
#include <QPoint>
#include "CRobotMatrix.h"
//状态结构体：储存元素的状态信息

const int planeXY = 2;
const int planeZX = 1;
const int planeYZ = 0;

// 这样的好处就是：如果G17，可以令axis=2；x位置 p[axis1] 其中 axis1 = (axis + 1) % 3; y位置 p[axis2] 其中 axis2 = (axis + 2) % 3;
//                如果G18，可以令axis=1；z位置 p[axis1] 其中 axis1 = (axis + 1) % 3; x位置 p[axis2] 其中 axis2 = (axis + 2) % 3;
//                如果G18，可以令axis=0；y位置 p[axis1] 其中 axis1 = (axis + 1) % 3; z位置 p[axis2] 其中 axis2 = (axis + 2) % 3;

class CGPos3
{
public:
	CGPos3() {}
	~CGPos3() {}

	void   trans(CRobotMatrix _M);
	bool   ifSame(CGPos3 _otherP);
	double dis(CGPos3 _otherP);

	double p[3] = { 0 };
};

class CGPos6
{
public:
	CGPos6() {};
	~CGPos6() {};

	void   trans(CRobotMatrix _M);
	void   getPt(CGeoPoint3D _pt);
	bool   ifSamePosition(CGPos6 _otherP);
	double distance(CGPos6 _p6);
	double distance(CGPos3 _p3);
	CGPos3 getPt();

	double p[3] = { 0, 0, 0 };
	double v[3] = { 0, 0, 1 };
	double a = 0;
	double b = 0;
	double c = 0;
	// 是否是参考点
	//bool if_ref = true;
	int  G_frame_id = 0;
};

struct CGStatus
{
	// 行号
	int lineID = 0;

	// 是否设置了刀具和所设置的刀具号
	bool ifToolSet = false;
	//QString toolID = "cutIn";
	int  toolID = -1;

	// 运动平面相关
	bool ifPlane = false;       // G17、G18、G19平面
	int  planeID = 2;           // 2:XY平面加工，1：ZY平面加工；0：YZ平面加工
	bool ifLocalPlane = false;  // G68.2建立局部平面 G69取消
	CGPos6 locakPlaneCoord;

	// 运动特性
	bool isRelative = true;
	bool isMeter = true;

	// 刀具补偿
	int  isLeft = 0;			// 0: 无刀具半径补偿；   -1：刀具半径左补偿；   1：刀具半径右补偿
	int  isLong = 0;			// 0: 无刀具长度补偿；   -1：刀具长度负补偿；   1：刀具长度正补偿
	int  addressD = 0;          // 刀具半径补偿和长度补偿地址： D：直径；H:长度
	int  addressH = 0;          // 刀具半径补偿和长度补偿地址： D：直径；H:长度

	// 切削运动相关
	bool isQuickLine = true;
	int  isAcw = -1;

	// 返回参考点相关
	bool   isReferenceBack = false;

	// 循环相关
	int    ref_type  = 0;            // 0:初始位置; 1：参考位置
	bool   isCycle  = false;
	double safe_val = 0.0;
	double deep_val = 0.0;
	double initZ_val = 0.0;

	// 局部坐标系相关
	CRobotMatrix local_frame;
	int    localCoordID = 0;        // G54~G59: 1-6; G68.2:7;
	int    gradiCoordID = 0;        // G68.2 :1;
};


//指令的类型
enum CodeType {
	NO_USE_CODE, RELATIVE_CODE, ABSOLUTE_CODE, INCH_CODE, METER_CODE,
	L_KERF_CODE, R_KERF_CODE, CANCEL_KERF_CODE, 
	P_LENG_CODE, N_LENG_CODE, CANCEL_LENG_CODE,
	FIRE_ON_CODE, FIRE_OFF_CODE, FINISH_CODE, 
	PLANE_XY_CODE, PLANE_ZX_CODE, PLANE_YZ_CODE,
	BACK_TO_START, BACK_TO_REF, CIRCLE_CODE, CANCEL_CIRCLE_CODE,
	WORKPIECE_COORD54, WORKPIECE_COORD55, WORKPIECE_COORD56, WORKPIECE_COORD57, WORKPIECE_COORD58, WORKPIECE_COORD59, 
	GRADIENT_COORD_CODE, CANCEL_GRADIENT_COORD_CODE,  
};

enum MoveType {
	NO_MOVE, QUICK_LINE_CODE, LINE_CODE, CW_ARC_CODE, ACW_ARC_CODE, QUICK_LINE_CODE_NO_Z, REF_BACK, DWELL_CODE,
};

//enum CycleType {
//	CIRCLE_CODE, CANCEL_CIRCLE_CODE,
//};

struct CodeMeaning
{
	//CycleType cycletyp = CANCEL_CIRCLE_CODE;
	MoveType  movetyp  = NO_MOVE;
	CodeType  codetyp  = NO_USE_CODE;
};

class CGCommonFunc
{
public:
	CGCommonFunc();
	~CGCommonFunc();

	//根据字符串ch分段
	static QStringList splitBy(QString text, QString ch);
	//将坐标值沿x轴反转处理
	static void reversePointByX_Axis(QPointF& point);
	//将坐标值按scale比例系数进行放缩
	static void expandPointByScale(QPointF& point, double scale);
	//将坐标值按xoff,yoff进行偏移
	static void offsetPoint(QPointF& point, int xoff, int yoff);
	static void offsetPoint1(QPointF& point, int xoff, int yoff);
	//弧度转为角度
	static void radianToAngle(double&);
};

