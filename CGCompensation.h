#pragma once
#include "CGElement.h"

//转接类型：缩短型、伸长型、插入型
enum transType {
	SHORTER, LONGER, INSERT
};

//时间类型：刀补进行、刀补建立、刀补撤销
enum timeType {
	DOING, BUILDING, CANCEL
};

//连接元素类型：线线型、线弧型、弧线型、弧弧型
enum elemType {
	LINE_LINE, LINE_ARC, ARC_LINE, ARC_ARC
};

class CGCompensation
{
public:
	CGCompensation();
	~CGCompensation();

//刀具长度补偿
	void compensate_length(std::vector<GElement_Block>& _all_elems);

//刀具半径补偿
public:
	//输入数据
	void setVector(const std::vector<PTR_GElement>& elemVector);

	//开始刀补计算
	//std::vector<PTR_GElement> calulate(double _radius);         // 左刀补 _radius < 0; 右刀补 _radius > 0;
	std::vector<GElement_Block> calulate(double _radius);         // 左刀补 _radius < 0; 右刀补 _radius > 0;

private:
	// 找到下一个有效的元素，返回当前元素索引；
	//运行计算得主函数

	//判断转接类型
	enum transType transferType(PTR_GElement elem1, PTR_GElement elem2);

	//判断连接的元素类型
	enum elemType elemsType(PTR_GElement elem1, PTR_GElement elem2);

	//判断刀补所处的阶段类型
	//enum timeType stageType(PTR_GElement elem0, PTR_GElement elem1, PTR_GElement elem2);
	enum timeType stageType(PTR_GElement elem1, PTR_GElement elem2);

	//选择最终计算所用得公式算法
	void selectAlgorithm(PTR_GElement elem1, PTR_GElement elem2, transType trantyp, elemType elemtyp, timeType timetyp);

	//计算方向矢量
	CGPos3 directionVector(PTR_GElement elem, int pos);

	// 有效元素索引 如果XY平面内G代码编程，一个运动是纯的Z向运动，刀补就没办法处理因为这个元素没有矢量方向，它就不能作为有效元素索引
	bool if_effective_element(PTR_GElement elem1);
	PTR_GElement get_effective_this_element(int _current_id);
	PTR_GElement get_effective_next_element(int _current_id);
	PTR_GElement get_effective_last_compensation_element(int _current_id);
	PTR_GElement get_effective_last_compensation_element();

private:
	//输入
	std::vector<PTR_GElement> initElemVector;
	//刀具半径
	double tool_radius;
	//单链输出
	GElement_Block compensationElemVector;
	//总输出
	std::vector<GElement_Block> compensationElemVector_all;

private:
	void Long_LineLine_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Long_LineLine_End(PTR_GElement elem1, PTR_GElement elem2);
	void Long_LineLine_Doing(PTR_GElement elem1, PTR_GElement elem2);

	void Short_LineLine_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Short_LineLine_Doing(PTR_GElement elem1, PTR_GElement elem2);
	void Short_LineLine_End(PTR_GElement elem1, PTR_GElement elem2);

	void Insert_LineLine_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Insert_LineLine_End(PTR_GElement elem1, PTR_GElement elem2);
	void Insert_LineLine_Doing(PTR_GElement elem1, PTR_GElement elem2);

	void Short_LineArc_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Short_LineArc_Doing(PTR_GElement elem1, PTR_GElement elem2);

	void Long_LineArc_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Long_LineArc_Doing(PTR_GElement elem1, PTR_GElement elem2);

	void Insert_LineArc_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Insert_LineArc_Doing(PTR_GElement elem1, PTR_GElement elem2);

	void Short_ArcLine_Doing(PTR_GElement elem1, PTR_GElement elem2);
	void Short_ArcLine_End(PTR_GElement elem1, PTR_GElement elem2);

	void Long_ArcLine_Doing(PTR_GElement elem1, PTR_GElement elem2);
	void Long_ArcLine_End(PTR_GElement elem1, PTR_GElement elem2);

	void Insert_ArcLine_Doing(PTR_GElement elem1, PTR_GElement elem2);
	void Insert_ArcLine_End(PTR_GElement elem1, PTR_GElement elem2);

	void Short_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2);
	void Long_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2);
	void Insert_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2);

	void Short_ArcArc_Building(PTR_GElement elem1, PTR_GElement elem2);
	void Short_ArcArc_End(PTR_GElement elem1, PTR_GElement elem2);
};

