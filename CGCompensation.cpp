#include "stdafx.h"
#include "CGCompensation.h"
#include "BufferSetting.h"

int sgn(double d) {
	return d >= 0 ? 1 : -1;
}

CGCompensation::CGCompensation()
{

}

CGCompensation::~CGCompensation()
{

}

void CGCompensation::compensate_length(std::vector<GElement_Block>& _all_elems)
{
	int block_num = _all_elems.size();
	for (int i = 0; i < block_num; i++)
	{
		int num_elem = _all_elems.at(i).size();
		for (int j = 0; j < num_elem; j++)
		{
			// 获取刀具长度补偿的ID地址
			int len_id = _all_elems.at(i).at(j)->Status().addressH;

			// 获取刀具长度
			double tool_len = BufferSetting::get_instance()->H_get(len_id);

			_all_elems.at(i).at(j)->offset_normal(tool_len);
		}
	}
}

//供外界输出数据
void CGCompensation::setVector(const std::vector<PTR_GElement>& elemVector) {
	
	initElemVector.clear();
	//int num = elemVector.size();
	//for (int i = 0; i < num; i++)
	//{
	//	initElemVector.push_back(elemVector[i]);
	//}
	
	initElemVector = elemVector;
}

//刀补主函数，设置每两个element之间得转接类型、元素连接类型、时间类型
// 
// 
////开始刀补计算
//std::vector<PTR_GElement> CGCompensation::calulate(double _radius){
//
//	this->tool_radius = _radius;
//
//	compensationElemVector.clear();
//	int num_elem = initElemVector.size();
//
//	int compensate_last = 0;
//	int compensate_this = 0;
//	PTR_GElement elem_last;
//	PTR_GElement elem_this;
//	PTR_GElement elem_next;
//
//	//遍历elementVector,进行刀补计算 //应该寻找shape去掉noshape补偿，
//	while (compensate_this < num_elem - 1) {
//
//		if (initElemVector[compensate_this]->isShape() && (initElemVector[compensate_this]->Status().isLeft != 0 || initElemVector[compensate_this+1]->Status().isLeft != 0))
//		{
//			elem_this = get_effective_this_element(compensate_this);
//			elem_next = get_effective_next_element(compensate_this);
//
//			//enum timeType timeTyp;
//			//if (compensate_this == 0) {
//			//	timeTyp = stageType(elem_this, elem_next);
//			//}
//			//else {
//			//	timeTyp = stageType(initElemVector[compensate_this - 1], elem_this, elem_next);
//			//}
//			enum timeType   timeTyp = stageType(elem_this, elem_next);
//			enum transType transtyp = transferType(elem_this, elem_next);
//			enum elemType  elemtyp  = elemsType(elem_this, elem_next);
//
//			selectAlgorithm(elem_this, elem_next, transtyp, elemtyp, timeTyp);
//		}
//		else
//		{
//			compensationElemVector.push_back(initElemVector[compensate_this]);
//		}
//
//		compensate_this++;
//	}
//
//	return compensationElemVector;
//}

//开始刀补计算
std::vector<GElement_Block> CGCompensation::calulate(double _radius) {

	compensationElemVector_all.clear();

	int num_elem = initElemVector.size();

	for (int i = 0; i < num_elem; i++)
	{
		GElement_Block temp_compElemVec;
		temp_compElemVec.push_back(initElemVector[i]);
		compensationElemVector_all.push_back(temp_compElemVec);
	}

	return compensationElemVector_all;
}

//std::vector<GElement_Block> CGCompensation::calulate(double _radius) {
//
//	this->tool_radius = _radius;
//
//	compensationElemVector_all.clear();
//
//	int num_elem = initElemVector.size();
//
//	int compensate_last = 0;
//	int compensate_this = 0;
//	PTR_GElement elem_last;
//	PTR_GElement elem_this;
//	PTR_GElement elem_next;
//
//	//遍历elementVector,进行刀补计算 //应该寻找shape去掉noshape补偿，
//	while (compensate_this < num_elem - 1) {
//
//		if (initElemVector[compensate_this]->isShape() && (initElemVector[compensate_this]->Status().isLeft != 0 || initElemVector[compensate_this + 1]->Status().isLeft != 0))
//		{
//			// 获取刀具半径补偿的半径ID地址
//			int r_id = initElemVector[compensate_this]->Status().addressD;
//
//			// 获取刀具半径,此处设置为零，取消刀具半径补偿功能
//			//this->tool_radius = BufferSetting::get_instance()->D_get(r_id);
//			this->tool_radius = 0.0;
//
//			elem_this = get_effective_this_element(compensate_this);
//			elem_next = get_effective_next_element(compensate_this);
//
//			enum timeType   timeTyp = stageType(elem_this, elem_next);
//			enum transType transtyp = transferType(elem_this, elem_next);
//			enum elemType  elemtyp = elemsType(elem_this, elem_next);
//
//			selectAlgorithm(elem_this, elem_next, transtyp, elemtyp, timeTyp);
//		}
//		else
//		{
//			GElement_Block temp_compElemVec;
//			temp_compElemVec.push_back(initElemVector[compensate_this]);
//			compensationElemVector_all.push_back(temp_compElemVec);
//
//			compensationElemVector.push_back(initElemVector[compensate_this]);
//		}
//
//		// 最后一个element也要存入
//		compensate_this++;
//
//	}
//
//	// 最后一个element也要存入
//	GElement_Block temp_compElemVec;
//	temp_compElemVec.push_back(initElemVector[compensate_this]);
//	compensationElemVector_all.push_back(temp_compElemVec);
//	compensationElemVector.push_back(initElemVector[compensate_this]);
//
//	return compensationElemVector_all;
//}

//判断转接类型
enum transType CGCompensation::transferType(PTR_GElement elem1, PTR_GElement elem2) {

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	double xl1, zl1, zl2, xl2;

	xl1 = std::static_pointer_cast<CGShape>(elem1)->isArc() ? directionVector(elem1, 2).p[elem1_axis1] : directionVector(elem1, 0).p[elem1_axis1];
	zl1 = std::static_pointer_cast<CGShape>(elem1)->isArc() ? directionVector(elem1, 2).p[elem1_axis2] : directionVector(elem1, 0).p[elem1_axis2];
	xl2 = std::static_pointer_cast<CGShape>(elem2)->isArc() ? directionVector(elem2, 1).p[elem2_axis1] : directionVector(elem2, 0).p[elem2_axis1];
	zl2 = std::static_pointer_cast<CGShape>(elem2)->isArc() ? directionVector(elem2, 1).p[elem2_axis2] : directionVector(elem2, 0).p[elem2_axis2];

	double a = elem1->Status().isLeft * (xl2* zl1 - xl1 * zl2);
	double b = xl1* xl2 + zl1 * zl2;
	if (a < 0.0001)
		a = 0;
	if (b < 0.0001)
		b = 0;

	enum transType type;
	if (a >= 0)               type = SHORTER;
	else if (a < 0 && b >= 0) type = LONGER;
	else if (a < 0 && b < 0)  type = INSERT;

	return type;
}

//判断连接元素类型
enum elemType CGCompensation::elemsType(PTR_GElement element1, PTR_GElement element2) {
	enum elemType type;
	PTR_GShape elem1 = std::static_pointer_cast<CGShape>(element1);
	PTR_GShape elem2 = std::static_pointer_cast<CGShape>(element2);
	if (!elem1->isArc() && !elem2->isArc()) type = LINE_LINE;
	else if (!elem1->isArc() && elem2->isArc()) type = LINE_ARC;
	else if (elem1->isArc() && !elem2->isArc()) type = ARC_LINE;
	else if (elem1->isArc() && elem2->isArc()) type = ARC_ARC;
	return type;
}

enum timeType CGCompensation::stageType(PTR_GElement elem1, PTR_GElement elem2) {
	enum timeType type;
	if      (elem1->Status().isLeft == 0 && elem2->Status().isLeft != 0) type = BUILDING;
	else if (elem1->Status().isLeft != 0 && elem2->Status().isLeft == 0) type = CANCEL;
	else if (elem1->Status().isLeft != 0 && elem2->Status().isLeft != 0) type = DOING;
	return type;
}

//enum timeType CGCompensation::stageType(PTR_GElement elem1, PTR_GElement elem2)
//{
//	enum timeType type;
//	if (elem1->Status().isLeft != 0) type = BUILDING;
//	else if (elem1->Status().isLeft != 0 && elem2->Status().isLeft != 0) type = DOING;
//	return type;
//}

//计算方向向量
CGPos3 CGCompensation::directionVector(PTR_GElement elem, int pos) {

	CGPos3 res;
	int axis = elem->Status().planeID; //x位置 p[axis1] 其中 
	int axis1 = (axis + 1) % 3;		   //y位置 p[axis2] 其中 
	int axis2 = (axis + 2) % 3;

	//计算圆弧起点的方向向量
	if (pos == 1) {
		//获取I,K
		CGPos3 centre = std::static_pointer_cast<CGArc>(elem)->Centre();
		CGPos6 start  = std::static_pointer_cast<CGArc>(elem)->Start();

		double I = centre.p[axis1] - start.p[axis1];
		double J = centre.p[axis2] - start.p[axis2];
		//获取R
		double R = std::static_pointer_cast<CGArc>(elem)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
		//圆弧起点得方向向量
		double xl = J / R;
		double yl = -I / R;

		res.p[axis1] = xl;
		res.p[axis2] = yl;
		res.p[axis]  = 0.0;

		return res;
		
	}//计算圆弧终点的方向向量
	else if (pos == 2) {
		//获取I,K
		CGPos3 centre = std::static_pointer_cast<CGArc>(elem)->Centre();
		CGPos6 end    = std::static_pointer_cast<CGArc>(elem)->End();

		double I = centre.p[axis1] - end.p[axis1];
		double J = centre.p[axis2] - end.p[axis2];
		//获取R
		double R = std::static_pointer_cast<CGArc>(elem)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
		//圆弧起点得方向向量
		double xl = J / R;
		double yl = -I / R;

		res.p[axis1] = xl;
		res.p[axis2] = yl;
		res.p[axis] = 0.0;

		return res;
	}
	else {//计算直线得方向向量
		CGPos6 start = std::static_pointer_cast<CGShape>(elem)->Start();
		CGPos6 end   = std::static_pointer_cast<CGShape>(elem)->End();
		double x0, y0, z0, x1, y1, z1;
		x0 = start.p[axis1]; y0 = start.p[axis2]; z0 = start.p[axis];
		x1 = end.p[axis1];   y1 = end.p[axis2];   z1 = end.p[axis];
		double d = sqrt(abs((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0) + (z1 - z0) * (z1 - z0)));

		if (d < 0.01)
		{
			res.p[axis1] = 0;
			res.p[axis2] = 0;
			res.p[axis]  = 0;
		}
		else
		{
			res.p[axis1] = (x1 - x0) / d;
			res.p[axis2] = (y1 - y0) / d;
			res.p[axis]  = (z1 - z0) / d;
		}

		return res;
	}
}

bool CGCompensation::if_effective_element(PTR_GElement elem1)
{
	bool if_res = true;

	int plane_id = elem1->Status().planeID;			//x位置 p[axis1] 其中 
	int elem1_axis1 = (plane_id + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (plane_id + 2) % 3;

	CGPos6 start = std::static_pointer_cast<CGShape>(elem1)->Start();
	CGPos6 end   = std::static_pointer_cast<CGShape>(elem1)->End();
	double x0, y0, x1, y1;
	x0 = start.p[elem1_axis1]; y0 = start.p[elem1_axis2];
	x1 = end.p[elem1_axis1];   y1 = end.p[elem1_axis2];

	double d = sqrt(abs((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0)));

	// (d < 0.01 && elem1->Status().isLeft != 0) 处理有一种情况就是刀补取消的时候XY原地不动
	// elem1->Status().isAcw == 0 表示必须是走直线的时候，弧的时候排除在外，因为弧的时候是整圆，起始点和终点重合
	// 这种情况没有刀补取消没有线段的矢量，需要考虑矢量长度为零时，直接保存非刀补原始点
	if ((d < 0.01 && elem1->Status().isLeft != 0 && elem1->Status().isAcw == 0) || !elem1->isShape()/* && elem1->Status().isLeft != 0 */)
	{
		if_res = false;
	}

	return if_res;
}

PTR_GElement CGCompensation::get_effective_this_element(int _current_id)
{
	if (if_effective_element(initElemVector[_current_id]))
	{
		return initElemVector[_current_id];
	}
	else
		return get_effective_this_element(_current_id - 1);
}

PTR_GElement CGCompensation::get_effective_next_element(int _current_id)
{
	// 有一种情况就是刀补取消的时候XY原地不动，
	if (if_effective_element(initElemVector[_current_id + 1]))
	{
		return initElemVector[_current_id + 1];
	}
	else
		return get_effective_next_element(_current_id + 1);
}

PTR_GElement CGCompensation::get_effective_last_compensation_element(int _current_id)
{
	if (if_effective_element(compensationElemVector[_current_id]))
	{
		return compensationElemVector[_current_id];
	}
	else
		return get_effective_last_compensation_element(_current_id - 1);
}

PTR_GElement CGCompensation::get_effective_last_compensation_element()
{
	int num = compensationElemVector.size();

	PTR_GElement res = get_effective_last_compensation_element(num - 1);

	return res;
}


//根据转接类型、元素连接类型、时间类型判断选用哪个公式进行补偿计算（未完成）
void CGCompensation::selectAlgorithm(PTR_GElement elem1, PTR_GElement elem2, transType trantyp, elemType elemtyp, timeType timetyp) {
	switch (trantyp) {
	case SHORTER:
		switch (elemtyp) {
		case LINE_LINE:
			switch (timetyp) {
			case BUILDING:   Short_LineLine_Building(elem1, elem2); break;
			case DOING:   Short_LineLine_Doing(elem1, elem2); break;
			case CANCEL:   Short_LineLine_End(elem1, elem2); break;
			}
			break;
		case LINE_ARC:
			switch (timetyp) {
			case BUILDING:   Short_LineArc_Building(elem1, elem2); break;
			case DOING:   Short_LineArc_Doing(elem1, elem2); break;
			case CANCEL:   break;
			}
			break;
		case ARC_LINE:
			switch (timetyp) {
			case BUILDING:   break;
			case DOING:   Short_ArcLine_Doing(elem1, elem2); break;
			case CANCEL:   Short_ArcLine_End(elem1, elem2); break;
			}break;
		case ARC_ARC:
			switch (timetyp) {
			case BUILDING:   Short_ArcArc_Building(elem1, elem2); break;
			case DOING:   Short_ArcArc_Doing(elem1, elem2); break;
			case CANCEL:   Short_ArcArc_End(elem1, elem2); break;
			}break;
		default:break;
		}
		break;
	case LONGER:
		switch (elemtyp) {
		case LINE_LINE:
			switch (timetyp) {
			case BUILDING:Long_LineLine_Building(elem1, elem2); break;
			case DOING:Long_LineLine_Doing(elem1, elem2); break;
			case CANCEL:Long_LineLine_End(elem1, elem2); break;
			default:break;
			}
			break;
		case LINE_ARC:
			switch (timetyp) {
			case BUILDING:Long_LineArc_Building(elem1, elem2); break;
			case DOING:Long_LineArc_Doing(elem1, elem2); break;
			default:break;
			}break;
		case ARC_LINE:
			switch (timetyp) {
			case CANCEL:Long_ArcLine_End(elem1, elem2); break;
			case DOING:Long_ArcLine_Doing(elem1, elem2); break;
			default:break;
			}break;
		case ARC_ARC:
			switch (timetyp) {
			case DOING:Long_ArcArc_Doing(elem1, elem2); break;
			default:break;
			}break;
		default:break;
		}
		break;
	case INSERT:
		switch (elemtyp) {
		case LINE_LINE:
			switch (timetyp) {
			case BUILDING:Insert_LineLine_Building(elem1, elem2); break;
			case DOING:Insert_LineLine_Doing(elem1, elem2); break;
			case CANCEL:Insert_LineLine_End(elem1, elem2); break;
			default:break;
			}
			break;
		case LINE_ARC:
			switch (timetyp) {
			case BUILDING:Insert_LineArc_Building(elem1, elem2); break;
			case DOING:Insert_LineArc_Doing(elem1, elem2); break;
			default:break;
			}
			break;
		case ARC_LINE:
			switch (timetyp) {
			case DOING:Insert_ArcLine_Doing(elem1, elem2); break;
			case CANCEL:Insert_ArcLine_End(elem1, elem2); break;
			default:break;
			}break;
		case ARC_ARC:
			switch (timetyp) {
			case DOING:Insert_ArcArc_Doing(elem1, elem2); break;
			default:break;
			}
			break;
		default:break;
		}
		break;
	default:
		break;
	}
}

//伸长型_线线_刀补建立
void CGCompensation::Long_LineLine_Building(PTR_GElement elem1, PTR_GElement elem2) {

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;
	xs2 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
	ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End(); 
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1; ps1.p[elem1_axis] = z1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem2)->End();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;

	//设置新的线条起点和终点
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(elem1)->Start());   //刀补建立的起点与第一个元素的起点是重合的
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	//将刀补计算后新的线加入数组中
	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);

	GElement_Block temp_compElemVec;
	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);

	compensationElemVector_all.push_back(temp_compElemVec);
}

//伸长型_线线_刀补撤销
void CGCompensation::Long_LineLine_End(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量

	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	xs1 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
	ys1 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
	xs2 = x1 + d * yl2;
	ys2 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem2)->End();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;

	if ((xl2 * xl2 + yl2 * yl2) < 0.01) // 这个代表结束的线段长度为零，原地取消刀补的情况
	{
		PTR_GLine newElem1 = std::make_shared<CGLine>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());   //刀补撤退的终点与最后一条线的终点是重合
		newElem1->setStatus(elem2->Status());
		newElem1->setSentence(elem2->Sentence());
		//newElem1->setLineId(elem2->LineId());

		compensationElemVector.push_back(newElem1);
	} 
	else
	{
		//刀补撤退需要画最后的三条线
		//第一条线
		PTR_GLine newElem1 = std::make_shared<CGLine>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
		//newElem1->setLineId(elem1->LineId());

		//第二条线
		PTR_GLine newElem2 = std::make_shared<CGLine>();
		newElem2->setStart(ps1);
		newElem2->setEnd(ps2);
		newElem2->setStatus(elem1->Status());
		newElem2->setSentence(elem1->Sentence());
		//newElem2->setLineId(elem1->LineId());

		//第三条线
		PTR_GLine newElem3 = std::make_shared<CGLine>();
		newElem3->setStart(ps2);
		newElem3->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());   //刀补撤退的终点与最后一条线的终点是重合
		newElem3->setStatus(elem1->Status());
		newElem3->setSentence(elem1->Sentence());
		//newElem3->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);
		compensationElemVector.push_back(newElem2);
		compensationElemVector.push_back(newElem3);

		temp_compElemVec.push_back(newElem1);
		temp_compElemVec.push_back(newElem2);
		temp_compElemVec.push_back(newElem3);
	}

	compensationElemVector_all.push_back(temp_compElemVec);
}

//伸长型_线线_刀补进行
void CGCompensation::Long_LineLine_Doing(PTR_GElement elem1, PTR_GElement elem2) {
	
	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0;
	xs1 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
	ys1 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	//刀补进行，画一条线
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);

	temp_compElemVec.push_back(newElem1);
	compensationElemVector_all.push_back(temp_compElemVec);

}

//缩短型_线线_刀补建立
void CGCompensation::Short_LineLine_Building(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;


	double d = tool_radius * elem2->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0;
	xs1 = x1 + d * yl2;
	ys1 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	//设置新的线条起点和终点
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(elem1)->Start());   //刀补建立的起点与第一个元素的起点是重合的
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	//将刀补计算后新的线加入数组中
	compensationElemVector.push_back(newElem1);

	temp_compElemVec.push_back(newElem1);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//缩短型_线线_刀补进行
void CGCompensation::Short_LineLine_Doing(PTR_GElement elem1, PTR_GElement elem2) {


	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0;
	if ((yl1 * xl2 - yl2 * xl1) < 0.001)
	{
		xs1 = x1 + d * yl1;
		ys1 = y1 - d * xl1;
	}
	else
	{
		xs1 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
		ys1 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
	}

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	//刀补进行，画一条线
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);

	GElement_Block temp_compElemVec;
	temp_compElemVec.push_back(newElem1);

	compensationElemVector_all.push_back(temp_compElemVec);
}

//缩短型_线线_刀补撤销
void CGCompensation::Short_LineLine_End(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	if ((xl2 * xl2 + yl2 * yl2) < 0.01) // 这个代表结束的线段长度为零，原地取消刀补的情况
	{
		PTR_GLine newElem1 = std::make_shared<CGLine>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());   //刀补撤退的终点与最后一条线的终点是重合
		newElem1->setStatus(elem2->Status());
		newElem1->setSentence(elem2->Sentence());
		//newElem1->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);
	}
	else
	{
		//刀补撤退需要画最后的两条线
		//第一条线
		PTR_GLine newElem1 = std::make_shared<CGLine>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
		//newElem1->setLineId(elem1->LineId());
		//qDebug() << std::static_pointer_cast<CGShape>(compensationElemVector.back())->End();
		//qDebug() << QPointF(xs1, zs1);
		// 
		//第二条线
		PTR_GLine newElem2 = std::make_shared<CGLine>();
		newElem2->setStart(ps1);
		newElem2->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());   //刀补撤退的终点与最后一条线的终点是重合
		newElem2->setStatus(elem1->Status());
		newElem2->setSentence(elem1->Sentence());
		//newElem2->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);
		compensationElemVector.push_back(newElem2);

		temp_compElemVec.push_back(newElem1);
		temp_compElemVec.push_back(newElem2);
	}

	compensationElemVector_all.push_back(temp_compElemVec);

}

//插入型_线线_刀补建立
void CGCompensation::Insert_LineLine_Building(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem2->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];


	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;
	xs2 = d * yl1 + qAbs(d) * xl1 + x1;
	ys2 = -d * xl1 + qAbs(d) * yl1 + z1;
	xs3 = d * yl2 - qAbs(d) * xl2 + x1;
	ys3 = -d * xl2 - qAbs(d) * yl2 + z1;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	CGPos6 ps3; ps3 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps3.p[elem2_axis1] = xs3; ps1.p[elem2_axis2] = ys3;

	//设置新的线条起点和终点
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(elem1)->Start());   //刀补建立的起点与第一个元素的起点是重合的
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem1->Status());
	newElem3->setSentence(elem1->Sentence());
	//newElem3->setLineId(elem1->LineId());

	//将刀补计算后新的线加入数组中
	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	compensationElemVector_all.push_back(temp_compElemVec);

}

//插入型_线线_刀补撤销
void CGCompensation::Insert_LineLine_End(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
	xs1 =  d * yl1 + qAbs(d) * xl1 + x1;
	ys1 = -d * xl1 + qAbs(d) * yl1 + y1;
	xs2 =  d * yl2 - qAbs(d) * xl2 + x1;
	ys2 = -d * xl2 - qAbs(d) * yl2 + y1;
	xs3 = x1 + d * yl2;
	ys3 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	CGPos6 ps3; ps3 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;

	if ((xl2 * xl2 + yl2 * yl2) < 0.01) // 这个代表结束的线段长度为零，原地取消刀补的情况
	{
		PTR_GLine newElem1 = std::make_shared<CGLine>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());   //刀补撤退的终点与最后一条线的终点是重合
		newElem1->setStatus(elem2->Status());
		newElem1->setSentence(elem2->Sentence());
		//newElem1->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);

		temp_compElemVec.push_back(newElem1);
	}
	else
	{
		//刀补撤退需要画最后的四条线
//第一条线
		PTR_GLine newElem1 = std::make_shared<CGLine>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
		//newElem1->setLineId(elem1->LineId());

		//第二条线
		PTR_GLine newElem2 = std::make_shared<CGLine>();
		newElem2->setStart(ps1);
		newElem2->setEnd(ps2);
		newElem2->setStatus(elem1->Status());
		newElem2->setSentence(elem1->Sentence());
		//newElem2->setLineId(elem1->LineId());

		//第三条线
		PTR_GLine newElem3 = std::make_shared<CGLine>();
		newElem3->setStart(ps2);
		newElem3->setEnd(ps3);
		newElem3->setStatus(elem1->Status());
		newElem3->setSentence(elem1->Sentence());
		//newElem3->setLineId(elem1->LineId());

		//第四条线
		PTR_GLine newElem4 = std::make_shared<CGLine>();
		newElem4->setStart(ps3);
		newElem4->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());
		newElem4->setStatus(elem1->Status());
		newElem4->setSentence(elem1->Sentence());
		//newElem4->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);
		compensationElemVector.push_back(newElem2);
		compensationElemVector.push_back(newElem3);
		compensationElemVector.push_back(newElem4);

		temp_compElemVec.push_back(newElem1);
		temp_compElemVec.push_back(newElem2);
		temp_compElemVec.push_back(newElem3);
		temp_compElemVec.push_back(newElem4);
		
	}

	compensationElemVector_all.push_back(temp_compElemVec);
}

//插入型_线线_刀补进行
void CGCompensation::Insert_LineLine_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];
	double xl2 = directionVector(elem2, 0).p[elem2_axis1];
	double yl2 = directionVector(elem2, 0).p[elem2_axis2];
	double zl2 = directionVector(elem2, 0).p[elem2_axis];
	double x1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis2];
	double z1 = std::static_pointer_cast<CGShape>(elem1)->End().p[elem1_axis];

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	xs1 =  d * yl1 + qAbs(d) * xl1 + x1;
	ys1 = -d * xl1 + qAbs(d) * yl1 + y1;
	xs2 =  d * yl2 - qAbs(d) * xl2 + x1;
	ys2 = -d * xl2 - qAbs(d) * yl2 + y1;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	//刀补进行，画两条线
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	//第二条线
	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//缩短型_线弧_刀补建立
void CGCompensation::Short_LineArc_Building(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem2->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
		//直线方向得向量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];

	//直线终点x1,z1
	double x1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis2];

	//获取I,J
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 start  = std::static_pointer_cast<CGArc>(elem2)->Start();
	double I = centre.p[elem2_axis1] - start.p[elem2_axis1]; 
	double J = centre.p[elem2_axis2] - start.p[elem2_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);

	//圆弧起点得方向向量
	double xl2 =  J / R;
	double yl2 = -I / R;

	//计算转接点
	double xs1 = 0, ys1 = 0;
	xs1 = x1 + d * yl2;
	ys1 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	//设置新的线条起点和终点
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(elem1)->Start());  //刀补建立的起点与第一个元素的起点是重合的
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	//将刀补计算后新的线加入数组中
	compensationElemVector.push_back(newElem1);

	temp_compElemVec.push_back(newElem1);
	compensationElemVector_all.push_back(temp_compElemVec);

}

//缩短型_线弧_刀补进行
void CGCompensation::Short_LineArc_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
		//直线方向得向量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];

	//直线终点x1,z1
	double x1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis2];

	//获取I,J
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 start = std::static_pointer_cast<CGArc>(elem2)->Start();
	double I = centre.p[elem2_axis1] - start.p[elem2_axis1];
	double J = centre.p[elem2_axis2] - start.p[elem2_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);

	//圆弧起点得方向向量
	double xl2 =  J / R;
	double yl2 = -I / R;

	//计算转接点
	double xs1 = 0, ys1 = 0;
	if ((yl1 * xl2 - yl2 * xl1) < 0.001) {
		xs1 = x1 + d * yl1;
		ys1 = y1 - d * xl1;
	}
	else {
		double f = sqrt(abs((R + d) * (R + d) - (yl2 * I - xl1 * J - d) * (yl2 * I - xl1 * J - d)));
		xs1 = xl1 * (xl1 * I + yl1 * J) + d * yl1 - sgn(yl1 * J + xl1 * I) * xl1 * f + x1;
		ys1 = yl1 * (xl1 * I + yl1 * J) - d * xl1 - sgn(yl1 * J + xl1 * I) * yl1 * f + y1;
	}

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);

	temp_compElemVec.push_back(newElem1);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//伸长型_线弧_刀补建立
void CGCompensation::Long_LineArc_Building(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem2->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
		//直线方向得向量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];

	//直线终点x1,z1
	double x1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis2];

	//获取I,J
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 start = std::static_pointer_cast<CGArc>(elem2)->Start();
	double I = centre.p[elem2_axis1] - start.p[elem2_axis1];
	double J = centre.p[elem2_axis2] - start.p[elem2_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);

	//圆弧起点得方向向量
	double xl2 =  J / R;
	double yl2 = -I / R;


	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;
	xs2 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
	ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
	xs3 = x1 + d * yl2;
	ys3 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	CGPos6 ps3; ps3 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps3.p[elem1_axis1] = xs3; ps3.p[elem1_axis2] = ys3;

	//设置新的线条起点和终点
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(elem1)->Start());  //刀补建立的起点与第一个元素的起点是重合的
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem1->Status());
	newElem3->setSentence(elem1->Sentence());
	//newElem3->setLineId(elem1->LineId());

	//将刀补计算后新的线加入数组中
	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//伸长型_线弧_刀补进行
void CGCompensation::Long_LineArc_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
		//直线方向得向量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];

	//直线终点x1,z1
	double x1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis2];

	//获取I,J
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 start = std::static_pointer_cast<CGArc>(elem2)->Start();
	double I = centre.p[elem2_axis1] - start.p[elem2_axis1];
	double J = centre.p[elem2_axis2] - start.p[elem2_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);

	//圆弧起点得方向向量
	double xl2 =  J / R;
	double yl2 = -I / R;

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;

	xs1 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
	ys1 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;

	xs2 = x1 + d * yl2;
	ys2 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	PTR_GLine newElem1 = std::make_shared<CGLine>();
	//起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End());
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//插入型_线弧_刀补建立
void CGCompensation::Insert_LineArc_Building(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem2->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
		//直线方向得向量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];

	//直线终点x1,z1
	double x1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis2];

	//获取I,J
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 start = std::static_pointer_cast<CGArc>(elem2)->Start();
	double I = centre.p[elem2_axis1] - start.p[elem2_axis1];
	double J = centre.p[elem2_axis2] - start.p[elem2_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);

	//圆弧起点得方向向量
	double xl2 =  J / R;
	double yl2 = -I / R;

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0, xs4 = 0, ys4 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;
	xs2 =  d * yl1 + qAbs(d) * xl1 + x1;
	ys2 = -d * xl1 + qAbs(d) * yl1 + y1;
	xs3 =  d * yl2 - qAbs(d) * xl2 + x1;
	ys3 = -d * xl2 - qAbs(d) * yl2 + y1;
	xs4 = x1 + d * yl2;
	ys4 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	CGPos6 ps3; ps3 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps3.p[elem1_axis1] = xs3; ps3.p[elem1_axis2] = ys3;

	CGPos6 ps4; ps4 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps4.p[elem1_axis1] = xs4; ps4.p[elem1_axis2] = ys4;

	//设置新的线条起点和终点
	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(elem1)->Start());  //刀补建立的起点与第一个元素的起点是重合的
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem1->Status());
	newElem3->setSentence(elem1->Sentence());
	//newElem3->setLineId(elem1->LineId());

	PTR_GLine newElem4 = std::make_shared<CGLine>();
	newElem4->setStart(ps3);
	newElem4->setEnd(ps4);
	newElem4->setStatus(elem1->Status());
	newElem4->setSentence(elem1->Sentence());
	//newElem4->setLineId(elem1->LineId());

	//将刀补计算后新的线加入数组中
	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);
	compensationElemVector.push_back(newElem4);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	temp_compElemVec.push_back(newElem4);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//插入型_线弧_刀补进行
void CGCompensation::Insert_LineArc_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
		//直线方向得向量
	double xl1 = directionVector(elem1, 0).p[elem1_axis1];
	double yl1 = directionVector(elem1, 0).p[elem1_axis2];
	double zl1 = directionVector(elem1, 0).p[elem1_axis];

	//直线终点x1,z1
	double x1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis1];
	double y1 = std::static_pointer_cast<CGLine>(elem1)->End().p[elem1_axis2];

	//获取I,J
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 start = std::static_pointer_cast<CGArc>(elem2)->Start();
	double I = centre.p[elem2_axis1] - start.p[elem2_axis1];
	double J = centre.p[elem2_axis2] - start.p[elem2_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);

	//圆弧起点得方向向量
	double xl2 = J / R;
	double yl2 = -I / R;

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
	xs1 =  d * yl1 + qAbs(d) * xl1 + x1;
	ys1 = -d * xl1 + qAbs(d) * yl1 + y1;
	xs2 =  d * yl2 - qAbs(d) * xl2 + x1;
	ys2 = -d * xl2 - qAbs(d) * yl2 + y1;
	xs3 = x1 + d * yl2;
	ys3 = y1 - d * xl2;

	CGPos6 ps1; ps1 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	CGPos6 ps2; ps2 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps2.p[elem1_axis1] = xs2; ps2.p[elem1_axis2] = ys2;

	CGPos6 ps3; ps3 = std::static_pointer_cast<CGShape>(elem1)->End();
	ps3.p[elem1_axis1] = xs3; ps3.p[elem1_axis2] = ys3;

	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem1->Status());
	newElem3->setSentence(elem1->Sentence());
	//newElem3->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	compensationElemVector_all.push_back(temp_compElemVec);
}


//缩短型_弧线_刀补进行
void CGCompensation::Short_ArcLine_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	CGPos6 start = std::static_pointer_cast<CGLine>(elem2)->Start();
	CGPos6 end   = std::static_pointer_cast<CGLine>(elem2)->End();
	double x2, y2, x1, y1;
	x1 = start.p[elem2_axis1]; y1 = start.p[elem2_axis2];
	x2 = end.p[elem2_axis1];   y2 = end.p[elem2_axis2];
	double D = sqrt(abs((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
	double cosalf = (x2 - x1) / D;		// cos(alf)
	double sinalf = (y2 - y1) / D;		// sin(alf)
	double x2_off = x2 - d * cosalf;	// 直线段末端偏移点x
	double y2_off = y2 + d * sinalf;    // 直线段末端偏移点y

	//获取I,K
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 start2 = std::static_pointer_cast<CGArc>(elem1)->Start();

	double I = centre.p[elem1_axis1] - start2.p[elem1_axis1];
	double J = centre.p[elem1_axis2] - start2.p[elem1_axis2];

	double dis_o_e2Off = sqrt(abs((centre.p[elem1_axis1] - x2_off) * (centre.p[elem1_axis1] - x2_off) + (centre.p[elem1_axis2] - y2_off) * (centre.p[elem1_axis2] - y2_off)));
	double cosbeta = (centre.p[elem1_axis1] - x2_off) / dis_o_e2Off;		// cos(beta)
	double sinbeta = (centre.p[elem1_axis2] - y2_off) / dis_o_e2Off;		// sin(beta)

	double cosgama = cosalf * cosbeta + sinalf * sinbeta;

	//获取R
	//double R = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
	double R = elem1->Status().isLeft * sqrtf(I * I + J * J);
	double x0 = start2.p[elem1_axis1], y0 = start2.p[elem1_axis2];
	double x01 = x0 + I - x1;
	double y01 = y0 + J - y1;
	double xl1 =  y01 / R;
	double yl1 = -x01 / R;

	//计算转接点
	double xs1 = 0, ys1 = 0;
	if ((yl1 * cosalf - sinalf * xl1) == 0) {
		xs1 = x1 + d * sinalf;
		ys1 = y1 - d * cosalf;
	}
	else {
		double f = sqrt(abs((R + d) * (R + d) - (sinalf * x01 - cosalf * y01 - d) * (sinalf * x01 - cosalf * y01 - d)));
		xs1 = cosalf * (sinalf * y01 + cosalf * x01) + d * sinalf - sgn(sinalf * y01 + cosalf * x01) * cosalf * f + x1;
		ys1 = sinalf * (sinalf * y01 + cosalf * x01) - d * cosalf - sgn(sinalf * y01 + cosalf * x01) * sinalf * f + y1;
	}

	CGPos6 ps1 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps1.p[elem1_axis1] = xs1; ps1.p[elem1_axis2] = ys1;

	//刀补进行，画一条线
	//从上条线的终点画条弧到转接点
	PTR_GArc newElem1 = std::make_shared<CGArc>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setCentre(centre);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);

	temp_compElemVec.push_back(newElem1);
	compensationElemVector_all.push_back(temp_compElemVec);
}


void CGCompensation::Short_ArcLine_End(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	//获取I,K
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 end    = std::static_pointer_cast<CGArc>(elem1)->End();

	double I = centre.p[elem1_axis1] - end.p[elem1_axis1];
	double J = centre.p[elem1_axis2] - end.p[elem1_axis2];

	//获取R 弧得终点方向向量
	double R = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
	double xl1 = -J / R;
	double yl1 =  I / R;

	CGPos6 start = std::static_pointer_cast<CGLine>(elem2)->Start();
	double x1, y1;
	x1 = start.p[elem2_axis1], y1 = start.p[elem2_axis2];

	//计算转接点
	double xs1 = 0, ys1 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;

	CGPos6 ps1 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;

	PTR_GArc newElem1 = std::make_shared<CGArc>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End());
	newElem1->setEnd(ps1);
	newElem1->setCentre(centre);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//伸长型_弧线_刀补撤销
void CGCompensation::Long_ArcLine_End(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	//获取I,K
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 end1   = std::static_pointer_cast<CGArc>(elem1)->End();

	double I = centre.p[elem1_axis1] - end1.p[elem1_axis1];
	double J = centre.p[elem1_axis2] - end1.p[elem1_axis2];
	//获取R 和弧得方向向量
	double R = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
	double xl1 =  J / R;
	double yl1 = -I / R;

	//获取直线得方向向量
	double x2, y2, x1, y1;
	CGPos6 start = std::static_pointer_cast<CGLine>(elem2)->Start();
	CGPos6 end2  = std::static_pointer_cast<CGLine>(elem2)->End();
	x1 = start.p[elem2_axis1], y1 = start.p[elem2_axis2];
	x2 = end2.p[elem2_axis1],  y2 = end2.p[elem2_axis2];
	double D = sqrt(abs((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
	double xl2 = (x2 - x1) / D;
	double yl2 = (y2 - y1) / D;


	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;
	xs2 = (xl1 - xl2) * d / (yl2 * xl1 - yl1 * xl2) + x1;
	ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
	xs3 = x1 + d * yl2;
	ys3 = y1 - d * xl2;

	CGPos6 ps1 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
	CGPos6 ps2 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;
	CGPos6 ps3 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;

	//第一条弧
	PTR_GArc newElem1 = std::make_shared<CGArc>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	//第二条线
	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	//第三条线
	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem1->Status());
	newElem3->setSentence(elem1->Sentence());
	//newElem3->setLineId(elem1->LineId());

	//第四条线
	PTR_GLine newElem4 = std::make_shared<CGLine>();
	newElem4->setStart(ps3);
	newElem4->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());
	newElem4->setStatus(elem1->Status());
	newElem4->setSentence(elem1->Sentence());
	//newElem4->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);
	compensationElemVector.push_back(newElem4);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	temp_compElemVec.push_back(newElem4);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//伸长型_弧线_刀补进行
void CGCompensation::Long_ArcLine_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	//获取I,K
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 end1   = std::static_pointer_cast<CGArc>(elem1)->End();
	double I = centre.p[elem1_axis1] - end1.p[elem1_axis1];
	double J = centre.p[elem1_axis2] - end1.p[elem1_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
	double xl1 =  J / R;
	double yl1 = -I / R;

	double x2, y2, x1, y1;
	CGPos6 start = std::static_pointer_cast<CGLine>(elem2)->Start();
	CGPos6 end2  = std::static_pointer_cast<CGLine>(elem2)->End();
	x1 = start.p[elem2_axis1], y1 = start.p[elem2_axis2];
	x2 = end2.p[elem2_axis1],  y2 = end2.p[elem2_axis2];
	double D = sqrt(abs((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
	double xl2 = (x2 - x1) / D;
	double yl2 = (y2 - y1) / D;

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;

	if ((yl1 * xl2 - yl2 * xl1) < 0.001)
	{
		xs2 = x1 + d * yl1;
		ys2 = y1 - d * xl1;
	}
	else
	{
		xs2 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
		ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
	}


	////计算转接点
	//double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
	//xs1 = x1 + d * yl1;
	//ys1 = y1 - d * xl1;
	//xs2 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
	//ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;

	CGPos6 ps1 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
	CGPos6 ps2 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;

	//从上条线的终点画条弧到转接点
	PTR_GArc newElem1 = std::make_shared<CGArc>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	//设置圆心
	newElem1->setCentre(centre);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//插入型_弧线_刀补撤销
void CGCompensation::Insert_ArcLine_End(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	//double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	CGPos6 start = std::static_pointer_cast<CGLine>(elem2)->Start();
	CGPos6 end   = std::static_pointer_cast<CGLine>(elem2)->End();
	double x2, y2, x1, y1;
	x1 = start.p[elem2_axis1], y1 = start.p[elem2_axis2];
	x2 = end.p[elem2_axis1],   y2 = end.p[elem2_axis2];

	double d = sqrt(abs((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));

	double xl2 = (x2 - x1) / d;
	double yl2 = (y2 - y1) / d;
	//获取I,K
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 start2 = std::static_pointer_cast<CGArc>(elem1)->Start();

	double I = centre.p[elem1_axis1] - start2.p[elem1_axis1];
	double J = centre.p[elem1_axis2] - start2.p[elem1_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
	double x0 = start2.p[elem1_axis1], y0 = start2.p[elem1_axis2];
	double x01 = x0 + I - x1;
	double y01 = y0 + J - y1;
	double xl1 = -y01 / R;
	double yl1 = x01 / R;

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0, xs4 = 0, ys4 = 0;
	xs1 = x1 + d * yl1;
	ys1 = y1 - d * xl1;
	xs2 = d * yl1 + qAbs(d) * xl1 + x1;
	ys2 = -d * xl1 + qAbs(d) * yl1 + y1;
	xs3 = d * yl2 - qAbs(d) * xl2 + x1;
	ys3 = -d * xl2 - qAbs(d) * yl2 + y1;
	xs4 = x1 + d * yl2;
	ys4 = y1 - d * xl2;

	CGPos6 ps1 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
	CGPos6 ps2 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;
	CGPos6 ps3 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;
	CGPos6 ps4 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps4.p[elem2_axis1] = xs4; ps4.p[elem2_axis2] = ys4;

	//第一条弧
	PTR_GArc newElem1 = std::make_shared<CGArc>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem2->Status());
	newElem1->setSentence(elem2->Sentence());
	//newElem1->setLineId(elem2->LineId());

	//第二条线
	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem2->Status());
	newElem2->setSentence(elem2->Sentence());
	//newElem2->setLineId(elem2->LineId());

	//第三条线
	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem2->Status());
	newElem3->setSentence(elem2->Sentence());
	//newElem3->setLineId(elem2->LineId());

	//第四条线
	PTR_GLine newElem4 = std::make_shared<CGLine>();
	newElem4->setStart(ps3);
	newElem4->setEnd(ps4);
	newElem4->setStatus(elem2->Status());
	newElem4->setSentence(elem2->Sentence());
	//newElem4->setLineId(elem2->LineId());

	//第五条线
	PTR_GLine newElem5 = std::make_shared<CGLine>();
	newElem4->setStart(ps4);
	newElem4->setEnd(std::static_pointer_cast<CGShape>(elem2)->End());
	newElem4->setStatus(elem2->Status());
	newElem4->setSentence(elem2->Sentence());
	//newElem4->setLineId(elem2->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);
	compensationElemVector.push_back(newElem4);
	compensationElemVector.push_back(newElem5);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	temp_compElemVec.push_back(newElem4);
	temp_compElemVec.push_back(newElem5);
	compensationElemVector_all.push_back(temp_compElemVec);
}

//插入型_弧线_刀补进行
void CGCompensation::Insert_ArcLine_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double r = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	CGPos6 start = std::static_pointer_cast<CGLine>(elem2)->Start();
	CGPos6 end   = std::static_pointer_cast<CGLine>(elem2)->End();
	double x2, y2, x1, y1;
	x1 = start.p[elem2_axis1], y1 = start.p[elem2_axis2];
	x2 = end.p[elem2_axis1],   y2 = end.p[elem2_axis2];

	double d = sqrt(abs((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
	double xl2 = (x2 - x1) / d;
	double yl2 = (y2 - y1) / d;
	//获取I,K
	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 start2 = std::static_pointer_cast<CGArc>(elem1)->Start();
	double I = centre.p[elem1_axis1] - start2.p[elem1_axis1];
	double J = centre.p[elem1_axis2] - start2.p[elem1_axis2];

	//获取R
	double R = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I * I + J * J) : -sqrtf(I * I + J * J);
	double x0 = start2.p[elem1_axis1], y0 = start2.p[elem1_axis2];
	double x01 = x0 + I - x1;
	double y01 = y0 + J - y1;
	double xl1 = -y01 / R;
	double yl1 =  x01 / R;

	//计算转接点
	double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
	xs1 = x1 + r * yl1;
	ys1 = y1 - r * xl1;
	xs2 =  r * yl1 + qAbs(r) * xl1 + x1;
	ys2 = -r * xl1 + qAbs(r) * yl1 + y1;
	xs3 =  r * yl2 - qAbs(r) * xl2 + x1;
	ys3 = -r * xl2 - qAbs(r) * yl2 + y1;

	CGPos6 ps1 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
	CGPos6 ps2 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;
	CGPos6 ps3 = std::static_pointer_cast<CGLine>(elem2)->Start();
	ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;

	//从上条线的终点画条弧到转接点
	PTR_GArc newElem1 = std::make_shared<CGArc>();
	newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GLine newElem2 = std::make_shared<CGLine>();
	newElem2->setStart(ps1);
	newElem2->setEnd(ps2);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	PTR_GLine newElem3 = std::make_shared<CGLine>();
	newElem3->setStart(ps2);
	newElem3->setEnd(ps3);
	newElem3->setStatus(elem1->Status());
	newElem3->setSentence(elem1->Sentence());
	//newElem3->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);
	compensationElemVector.push_back(newElem3);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	temp_compElemVec.push_back(newElem3);
	compensationElemVector_all.push_back(temp_compElemVec);
}

void CGCompensation::Short_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	CGPos6 start = std::static_pointer_cast<CGArc>(elem1)->Start();
	CGPos6 end   = std::static_pointer_cast<CGArc>(elem1)->End();
	double x0 = start.p[elem1_axis1], y0 = start.p[elem1_axis2];
	double x1 = end.p[elem1_axis1], y1 = end.p[elem1_axis2];

	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	double I1 = centre.p[elem1_axis1] - start.p[elem1_axis1];
	double J1 = centre.p[elem1_axis2] - start.p[elem1_axis2];

	CGPos3 centre2 = std::static_pointer_cast<CGArc>(elem2)->Centre();
	double I2 = centre2.p[elem2_axis1] - end.p[elem2_axis1];
	double J2 = centre2.p[elem2_axis2] - end.p[elem2_axis2];

	// 后加入的一种特殊情况，程序员胡来，或CAM软件有问题，生成两个同心、半径相同的圆弧（本来应该是一段圆弧），要做半径补偿
	if (centre.ifSame(centre2))
	{
		// 在第一段末端求取对应的半径偏执点
		// 求取第一段半径
		double r1 = sqrt(I1 * I1 + J1 * J1);
		// 补偿的矢量方向
		CGeoVector3D v_ep_to_cp;
		v_ep_to_cp.SetVector3D(end.p[0] - centre.p[0], end.p[1] - centre.p[1], end.p[2] - centre.p[2]);
		v_ep_to_cp.Normalize();
		v_ep_to_cp = r1 * v_ep_to_cp;

		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem1)->End();
		ps1.p[0] = ps1.p[0] + v_ep_to_cp.x();
		ps1.p[1] = ps1.p[1] + v_ep_to_cp.y();
		ps1.p[2] = ps1.p[2] + v_ep_to_cp.z();
		PTR_GArc newElem1 = std::make_shared<CGArc>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setCentre(centre);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
	} 
	else
	{
		double x01 = (x0 + I1) - x1;
		double y01 = (y0 + J1) - y1;
		double x02 = I2;
		double y02 = J2;
		double R1 = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I1 * I1 + J1 * J1) : -sqrtf(I1 * I1 + J1 * J1);
		double R2 = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I2 * I2 + J2 * J2) : -sqrtf(I2 * I2 + J2 * J2);
		double xl1 = y01 / R1;
		double yl1 = -x01 / R1;
		double xl2 = y02 / R2;
		double yl2 = -x02 / R2;
		//计算转接点
		double d1 = sqrt(abs((x02 - x01) * (x02 - x01) + (y02 - y01) * (y02 - y01)));
		double d2 = d * (R1 - R2) / d1;
		double xl = -(y02 - y01) / d1;
		double yl = (x02 - x01) / d1;
		double f1 = (R1 + d) * (R1 + d);
		double f2 = (yl * x01 - xl * y01 - d2) * (yl * x01 - xl * y01 - d2);
		double f = sqrt(abs(f1-f2));
		double xs1 = 0, ys1 = 0;
		xs1 = xl * (yl * y01 + xl * x01) + d2 * yl - sgn(yl * y01 + xl * x01) * xl * f + x1;
		ys1 = yl * (yl * y01 + xl * x01) - d2 * yl - sgn(yl * y01 + xl * x01) * yl * f + y1;

		if (isnan(xs1) || isnan(ys1))
		{
			compensationElemVector.push_back(elem1);
			temp_compElemVec.push_back(elem1);
			compensationElemVector_all.push_back(temp_compElemVec);
		} 
		else
		{
			CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem2)->Start();
			ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
			//CGPos6 psc = ps1;
			//psc.p[0] = centre.p[0]; psc.p[1] = centre.p[1]; psc.p[2] = centre.p[2];

			PTR_GArc newElem1 = std::make_shared<CGArc>();
			newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
			newElem1->setEnd(ps1);
			newElem1->setCentre(centre);
			newElem1->setStatus(elem1->Status());
			newElem1->setSentence(elem1->Sentence());
			//newElem1->setLineId(elem1->LineId());

			compensationElemVector.push_back(newElem1);
			temp_compElemVec.push_back(newElem1);
			compensationElemVector_all.push_back(temp_compElemVec);
		}
	}


}


void CGCompensation::Long_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2)
{
	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	CGPos6 start = std::static_pointer_cast<CGArc>(elem1)->Start();
	CGPos6 end   = std::static_pointer_cast<CGArc>(elem1)->End();
	double x0 = start.p[elem1_axis1], y0 = start.p[elem1_axis2];
	double x1 = end.p[elem1_axis1], y1 = end.p[elem1_axis2];

	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	double I1 = centre.p[elem1_axis1] - start.p[elem1_axis1];
	double J1 = centre.p[elem1_axis2] - start.p[elem1_axis2];
	CGPos3 centre2 = std::static_pointer_cast<CGArc>(elem2)->Centre();
	double I2 = centre2.p[elem2_axis1] - end.p[elem2_axis1];
	double J2 = centre2.p[elem2_axis2] - end.p[elem2_axis2];

	// 后加入的一种特殊情况，程序员胡来，或CAM软件有问题，生成两个同心、半径相同的圆弧（本来应该是一段圆弧），要做半径补偿
	if (centre.ifSame(centre2))
	{
		// 在第一段末端求取对应的半径偏执点
		// 求取第一段半径
		double r1 = sqrt(I1* I1 + J1* J1);
		// 补偿的矢量方向
		CGeoVector3D v_ep_to_cp; 
		v_ep_to_cp.SetVector3D(end.p[0]- centre.p[0], end.p[1] - centre.p[1], end.p[2] - centre.p[2]);
		v_ep_to_cp.Normalize();
		v_ep_to_cp = r1 * v_ep_to_cp;

		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem1)->End();
		ps1.p[0] = ps1.p[0] + v_ep_to_cp.x();
		ps1.p[1] = ps1.p[1] + v_ep_to_cp.y();
		ps1.p[2] = ps1.p[2] + v_ep_to_cp.z();
		PTR_GArc newElem1 = std::make_shared<CGArc>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setCentre(centre);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
	}
	else
	{
		double R1 = sqrt(I1 * I1 + J1 * J1);
		double R2 = sqrt(I2 * I2 + J2 * J2);
		double o12 = centre.dis(centre2);
		double r = tool_radius;

		double cos_theta = (o12 * o12 + (R1 + r) * (R1 + r) - (R2 + r) * (R2 + r)) / (2 * o12 * (R1 + r));
		if (abs(cos_theta) - 1 < 0.01 )
		{
			cos_theta = 1.0;
		}
		double sin_theta = sqrt(1 - cos_theta * cos_theta);
		double cos_alf   = (x1 - x0) / o12;
		double sin_alf   = (y1 - y0) / o12;



		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem1)->End();
		if (isnan(sin_theta))
		{
			PTR_GLine newElem2 = std::make_shared<CGLine>();
			newElem2->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End());
			newElem2->setEnd(std::static_pointer_cast<CGArc>(elem2)->Start());
			newElem2->setStatus(elem1->Status());
			newElem2->setSentence(elem1->Sentence());
		} 
		else
		{
			double cos_gama = cos_alf * cos_theta - sin_alf * sin_theta;
			double sin_gama = sin_alf * cos_theta + cos_alf * sin_theta;

			//计算转接点
			double xs1 = (R1 + r) * cos_gama + ps1.p[elem2_axis1];
			double ys1 = (R1 + r) * sin_gama + ps1.p[elem2_axis2];

			ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;

			PTR_GArc newElem1 = std::make_shared<CGArc>();
			newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
			newElem1->setEnd(ps1);
			newElem1->setCentre(centre);
			newElem1->setStatus(elem1->Status());
			newElem1->setSentence(elem1->Sentence());
			//newElem1->setLineId(elem1->LineId());

			compensationElemVector.push_back(newElem1);
			temp_compElemVec.push_back(newElem1);
			compensationElemVector_all.push_back(temp_compElemVec);
		}


	}
}

//void CGCompensation::Long_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2) {
//
//	GElement_Block temp_compElemVec;
//
//	double d = tool_radius * elem1->Status().isLeft;
//
//	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
//	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
//	int elem1_axis2 = (elem1_axis + 2) % 3;
//
//	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
//	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
//	int elem2_axis2 = (elem2_axis + 2) % 3;
//
//	//获取计算公式所需要的变量
//	CGPos6 start = std::static_pointer_cast<CGArc>(elem1)->Start();
//	CGPos6 end   = std::static_pointer_cast<CGArc>(elem1)->End();
//	double x0 = start.p[elem1_axis1], y0 = start.p[elem1_axis2];
//	double x1 = end.p[elem1_axis1], y1 = end.p[elem1_axis2];
//
//	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
//	double I1 = centre.p[elem1_axis1] - start.p[elem1_axis1];
//	double J1 = centre.p[elem1_axis2] - start.p[elem1_axis2];
//	CGPos3 centre2 = std::static_pointer_cast<CGArc>(elem2)->Centre();
//	double I2 = centre2.p[elem2_axis1] - end.p[elem2_axis1];
//	double J2 = centre2.p[elem2_axis2] - end.p[elem2_axis2];
//
//	// 后加入的一种特殊情况，程序员胡来，或CAM软件有问题，生成两个同心、半径相同的圆弧（本来应该是一段圆弧），要做半径补偿
//	if (centre.ifSame(centre2))
//	{
//		// 在第一段末端求取对应的半径偏执点
//		// 求取第一段半径
//		double r1 = sqrt(I1* I1 + J1* J1);
//		// 补偿的矢量方向
//		CGeoVector3D v_ep_to_cp; 
//		v_ep_to_cp.SetVector3D(end.p[0]- centre.p[0], end.p[1] - centre.p[1], end.p[2] - centre.p[2]);
//		v_ep_to_cp.Normalize();
//		v_ep_to_cp = r1 * v_ep_to_cp;
//
//		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem1)->End();
//		ps1.p[0] = ps1.p[0] + v_ep_to_cp.x();
//		ps1.p[1] = ps1.p[1] + v_ep_to_cp.y();
//		ps1.p[2] = ps1.p[2] + v_ep_to_cp.z();
//		PTR_GArc newElem1 = std::make_shared<CGArc>();
//		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
//		newElem1->setEnd(ps1);
//		newElem1->setCentre(centre);
//		newElem1->setStatus(elem1->Status());
//		newElem1->setSentence(elem1->Sentence());
//	}
//	else
//	{
//		double x01 = (x0 + I1) - x1;
//		double y01 = (y0 + J1) - y1;
//		double x02 = I2;
//		double y02 = J2;
//		double R1 = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I1 * I1 + J1 * J1) : -sqrtf(I1 * I1 + J1 * J1);
//		double R2 = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I2 * I2 + J2 * J2) : -sqrtf(I2 * I2 + J2 * J2);
//		double xl1 = -y01 / R1;
//		double yl1 = x01 / R1;
//		double xl2 = y02 / R2;
//		double yl2 = -x02 / R2;
//		//计算转接点
//		double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0;
//		xs1 = x1 + d * yl1;
//		ys1 = y1 - d * xl1;
//		xs2 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
//		ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
//		xs3 = x1 + d * yl2;
//		ys3 = y1 - d * xl2;
//
//		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem2)->Start();
//		ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
//		CGPos6 ps2 = std::static_pointer_cast<CGArc>(elem2)->Start();
//		ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;
//		CGPos6 ps3 = std::static_pointer_cast<CGArc>(elem2)->Start();
//		ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;
//
//		PTR_GArc newElem1 = std::make_shared<CGArc>();
//		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
//		newElem1->setEnd(ps1);
//		newElem1->setCentre(centre);
//		newElem1->setStatus(elem1->Status());
//		newElem1->setSentence(elem1->Sentence());
//		//newElem1->setLineId(elem1->LineId());
//
//		PTR_GLine newElem2 = std::make_shared<CGLine>();
//		newElem2->setStart(ps1);
//		newElem2->setEnd(ps2);
//		newElem2->setStatus(elem1->Status());
//		newElem2->setSentence(elem1->Sentence());
//		//newElem2->setLineId(elem1->LineId());
//
//		PTR_GLine newElem3 = std::make_shared<CGLine>();
//		newElem3->setStart(ps2);
//		newElem3->setEnd(ps3);
//		newElem3->setStatus(elem1->Status());
//		newElem3->setSentence(elem1->Sentence());
//		//newElem3->setLineId(elem1->LineId());
//
//		compensationElemVector.push_back(newElem1);
//		compensationElemVector.push_back(newElem2);
//		compensationElemVector.push_back(newElem3);
//
//		temp_compElemVec.push_back(newElem1);
//		temp_compElemVec.push_back(newElem2);
//		temp_compElemVec.push_back(newElem3);
//		compensationElemVector_all.push_back(temp_compElemVec);
//	}
//
//}

void CGCompensation::Insert_ArcArc_Doing(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	//获取计算公式所需要的变量
	CGPos6 start = std::static_pointer_cast<CGArc>(elem1)->Start();
	CGPos6 end   = std::static_pointer_cast<CGArc>(elem1)->End();
	double x0 = start.p[elem1_axis1], y0 = start.p[elem1_axis2];
	double x1 = end.p[elem1_axis1], y1 = end.p[elem1_axis2];

	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	double I1 = centre.p[elem1_axis1] - start.p[elem1_axis1];
	double J1 = centre.p[elem1_axis2] - start.p[elem1_axis2];

	CGPos3 centre2 = std::static_pointer_cast<CGArc>(elem2)->Centre();
	double I2 = centre2.p[elem2_axis1] - end.p[elem2_axis1];
	double J2 = centre2.p[elem2_axis2] - end.p[elem2_axis2];

	// 后加入的一种特殊情况，程序员胡来，或CAM软件有问题，生成两个同心、半径相同的圆弧（本来应该是一段圆弧），要做半径补偿
	if (centre.ifSame(centre2))
	{
		// 在第一段末端求取对应的半径偏执点
		// 求取第一段半径
		double r1 = sqrt(I1 * I1 + J1 * J1);
		// 补偿的矢量方向
		CGeoVector3D v_ep_to_cp;
		v_ep_to_cp.SetVector3D(end.p[0] - centre.p[0], end.p[1] - centre.p[1], end.p[2] - centre.p[2]);
		v_ep_to_cp.Normalize();
		v_ep_to_cp = r1 * v_ep_to_cp;

		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem1)->End();
		ps1.p[0] = ps1.p[0] + v_ep_to_cp.x();
		ps1.p[1] = ps1.p[1] + v_ep_to_cp.y();
		ps1.p[2] = ps1.p[2] + v_ep_to_cp.z();
		PTR_GArc newElem1 = std::make_shared<CGArc>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setCentre(centre);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
	}
	else
	{
		double x01 = (x0 + I1) - x1;
		double y01 = (y0 + J1) - y1;
		double x02 = I2;
		double y02 = J2;
		double R1 = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I1 * I1 + J1 * J1) : -sqrtf(I1 * I1 + J1 * J1);
		double R2 = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I2 * I2 + J2 * J2) : -sqrtf(I2 * I2 + J2 * J2);
		double xl1 = -y01 / R1;
		double yl1 = x01 / R1;
		double xl2 = y02 / R2;
		double yl2 = -x02 / R2;
		//计算转接点
		double xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0, xs3 = 0, ys3 = 0, xs4 = 0;
		xs1 = x1 + d * yl1;
		ys1 = y1 - d * xl1;
		xs2 = d * yl1 + qAbs(d) * xl1 + x1;
		ys2 = -d * xl1 + qAbs(d) * yl1 + y1;
		xs3 = d * yl2 - qAbs(d) * xl2 + x1;
		ys3 = -d * xl2 - qAbs(d) * yl2 + y1;
		xs4 = x1 + d * yl2;

		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
		CGPos6 ps2 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;
		CGPos6 ps3 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;

		PTR_GArc newElem1 = std::make_shared<CGArc>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setCentre(centre);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
		//newElem1->setLineId(elem1->LineId());

		PTR_GLine newElem2 = std::make_shared<CGLine>();
		newElem2->setStart(ps1);
		newElem2->setEnd(ps2);
		newElem2->setStatus(elem1->Status());
		newElem2->setSentence(elem1->Sentence());
		//newElem2->setLineId(elem1->LineId());

		PTR_GLine newElem3 = std::make_shared<CGLine>();
		newElem3->setStart(ps2);
		newElem3->setEnd(ps3);
		newElem3->setStatus(elem1->Status());
		newElem3->setSentence(elem1->Sentence());
		//newElem3->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);
		compensationElemVector.push_back(newElem2);
		compensationElemVector.push_back(newElem3);

		temp_compElemVec.push_back(newElem1);
		temp_compElemVec.push_back(newElem2);
		temp_compElemVec.push_back(newElem3);
		compensationElemVector_all.push_back(temp_compElemVec);
	}

}

void CGCompensation::Short_ArcArc_Building(PTR_GElement elem1, PTR_GElement elem2) {

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem2->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	CGPos3 centre = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos6 start  = std::static_pointer_cast<CGArc>(elem1)->Start();
	CGPos6 end    = std::static_pointer_cast<CGArc>(elem1)->End();
	double x0, y0, x1, y1;
	x0 = start.p[elem1_axis1]; y0 = start.p[elem1_axis2];
	x1 = end.p[elem1_axis1];   y1 = end.p[elem1_axis2];

	//计算elem1得起点向量和终点向量
	double I1 = centre.p[elem1_axis1] - start.p[elem1_axis1];
	double J1 = centre.p[elem1_axis2] - start.p[elem1_axis2];
	double I2 = centre.p[elem1_axis1] - end.p[elem1_axis1];
	double J2 = centre.p[elem1_axis2] - end.p[elem1_axis2];
	double R1 = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I1 * I1 + J1 * J1) : -sqrtf(I1 * I1 + J1 * J1);
	double R2 = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I2 * I2 + J2 * J2) : -sqrtf(I2 * I2 + J2 * J2);

	double xl1 =  J1 / R1;
	double yl1 = -I1 / R1;
	double xl2 =  J2 / R2;
	double yl2 = -I2 / R2;

	//计算两个转接点
	double xs1 = x0 + d * yl1;
	double ys1 = y0 - d * xl1;
	double xs2 = x1 + d * yl2;
	double ys2 = y1 - d * xl2;

	CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem2)->Start();
	ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
	CGPos6 ps2 = std::static_pointer_cast<CGArc>(elem2)->Start();
	ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;

	PTR_GLine newElem1 = std::make_shared<CGLine>();
	newElem1->setStart(start);
	newElem1->setEnd(ps1);
	newElem1->setStatus(elem1->Status());
	newElem1->setSentence(elem1->Sentence());
	//newElem1->setLineId(elem1->LineId());

	PTR_GArc newElem2 = std::make_shared<CGArc>();
	newElem2->setStart(ps1); //起点是上条线的终点，compensationElemVector.back()指上一条线
	newElem2->setEnd(ps2);
	newElem2->setCentre(centre);
	newElem2->setStatus(elem1->Status());
	newElem2->setSentence(elem1->Sentence());
	//newElem2->setLineId(elem1->LineId());

	compensationElemVector.push_back(newElem1);
	compensationElemVector.push_back(newElem2);

	temp_compElemVec.push_back(newElem1);
	temp_compElemVec.push_back(newElem2);
	compensationElemVector_all.push_back(temp_compElemVec);
}

void CGCompensation::Short_ArcArc_End(PTR_GElement elem1, PTR_GElement elem2) {
	qDebug() << "缩短型_弧弧_刀补撤销";

	GElement_Block temp_compElemVec;

	double d = tool_radius * elem1->Status().isLeft;

	int elem1_axis = elem1->Status().planeID;       //x位置 p[axis1] 其中 
	int elem1_axis1 = (elem1_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem1_axis2 = (elem1_axis + 2) % 3;

	int elem2_axis = elem2->Status().planeID;       //x位置 p[axis1] 其中 
	int elem2_axis1 = (elem2_axis + 1) % 3;		    //y位置 p[axis2] 其中 
	int elem2_axis2 = (elem2_axis + 2) % 3;

	CGPos3 centre  = std::static_pointer_cast<CGArc>(elem1)->Centre();
	CGPos3 centre2 = std::static_pointer_cast<CGArc>(elem2)->Centre();
	CGPos6 end     = std::static_pointer_cast<CGArc>(elem1)->End();
	CGPos6 end2    = std::static_pointer_cast<CGArc>(elem2)->End();
	double x1, y1, x2, y2;
	x1 = end.p[elem1_axis1];  y1 = end.p[elem1_axis2];
	x2 = end2.p[elem1_axis1]; y2 = end2.p[elem1_axis2];

	// 后加入的一种特殊情况，程序员胡来，或CAM软件有问题，生成两个同心、半径相同的圆弧（本来应该是一段圆弧），要做半径补偿
	if (centre.ifSame(centre2))
	{
		// 在第一段末端求取对应的半径偏执点
		// 求取第一段半径
		double I1 = centre.p[elem1_axis1] - end.p[elem1_axis1];
		double J1 = centre.p[elem1_axis2] - end.p[elem1_axis2];
		double r1 = sqrt(I1 * I1 + J1 * J1);
		// 补偿的矢量方向
		CGeoVector3D v_ep_to_cp;
		v_ep_to_cp.SetVector3D(end.p[0] - centre.p[0], end.p[1] - centre.p[1], end.p[2] - centre.p[2]);
		v_ep_to_cp.Normalize();
		v_ep_to_cp = r1 * v_ep_to_cp;

		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem1)->End();
		ps1.p[0] = ps1.p[0] + v_ep_to_cp.x();
		ps1.p[1] = ps1.p[1] + v_ep_to_cp.y();
		ps1.p[2] = ps1.p[2] + v_ep_to_cp.z();
		PTR_GArc newElem1 = std::make_shared<CGArc>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End()); //起点是上条线的终点，compensationElemVector.back()指上一条线
		newElem1->setEnd(ps1);
		newElem1->setCentre(centre);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
	}
	else
	{
		//计算elem1终点向量
		double I1 = centre.p[elem1_axis1] - end.p[elem1_axis1];
		double J1 = centre.p[elem1_axis2] - end.p[elem1_axis2];
		double R1 = std::static_pointer_cast<CGArc>(elem1)->isArc() ? sqrtf(I1 * I1 + J1 * J1) : -sqrtf(I1 * I1 + J1 * J1);
		double xl1 = J1 / R1;
		double yl1 = -I1 / R1;
		//计算elem2起点向量
		double I2 = centre2.p[elem2_axis1] - end.p[elem1_axis1];
		double J2 = centre2.p[elem2_axis2] - end.p[elem1_axis2];
		double R2 = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I2 * I2 + J2 * J2) : -sqrtf(I2 * I2 + J2 * J2);
		double xl2 = J2 / R2;
		double yl2 = -I2 / R2;
		//计算elem2终点向量
		double I3 = centre2.p[elem2_axis1] - end2.p[elem2_axis1];
		double J3 = centre2.p[elem2_axis2] - end2.p[elem2_axis2];
		double R3 = std::static_pointer_cast<CGArc>(elem2)->isArc() ? sqrtf(I3 * I3 + J3 * J3) : -sqrtf(I3 * I3 + J3 * J3);
		double xl3 = J3 / R3;
		double yl3 = -I3 / R3;


		//计算两个转接点
		double xs1 = x1 + d * yl1;
		double ys1 = y1 - d * xl1;
		double xs2, ys2;
		if (yl1 * xl2 - yl2 * xl1) {
			xs2 = (xl2 - xl1) * d / (yl1 * xl2 - yl2 * xl1) + x1;
			ys2 = (yl2 - yl1) * d / (yl1 * xl2 - yl2 * xl1) + y1;
		}
		else {
			xs2 = x1 + d * yl1;
			ys2 = y1 - d * xl1;
		}

		double xs3 = x1 + d * yl2;
		double ys3 = y1 - d * xl2;
		double xs4 = x2 + d * yl3;
		double ys4 = y2 - d * xl3;

		CGPos6 ps1 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps1.p[elem2_axis1] = xs1; ps1.p[elem2_axis2] = ys1;
		CGPos6 ps2 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps2.p[elem2_axis1] = xs2; ps2.p[elem2_axis2] = ys2;
		CGPos6 ps3 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps3.p[elem2_axis1] = xs3; ps3.p[elem2_axis2] = ys3;
		CGPos6 ps4 = std::static_pointer_cast<CGArc>(elem2)->Start();
		ps4.p[elem2_axis1] = xs4; ps4.p[elem2_axis2] = ys4;

		//新建4个elem
		PTR_GArc newElem1 = std::make_shared<CGArc>();
		newElem1->setStart(std::static_pointer_cast<CGShape>(get_effective_last_compensation_element())->End());
		newElem1->setEnd(ps1);
		newElem1->setCentre(centre);
		newElem1->setStatus(elem1->Status());
		newElem1->setSentence(elem1->Sentence());
		//newElem1->setLineId(elem1->LineId());

		PTR_GLine newElem2 = std::make_shared<CGLine>();
		newElem2->setStart(ps1);
		newElem2->setEnd(ps2);
		newElem2->setStatus(elem1->Status());
		newElem2->setSentence(elem1->Sentence());
		//newElem2->setLineId(elem1->LineId());

		PTR_GLine newElem3 = std::make_shared<CGLine>();
		newElem3->setStart(ps2);
		newElem3->setEnd(ps3);
		newElem3->setStatus(elem1->Status());
		newElem3->setSentence(elem1->Sentence());
		//newElem3->setLineId(elem1->LineId());

		PTR_GArc newElem4 = std::make_shared<CGArc>();
		newElem4->setStart(ps3);
		newElem4->setEnd(ps4);
		newElem4->setCentre(centre2);
		newElem4->setStatus(elem1->Status());
		newElem4->setSentence(elem1->Sentence());
		//newElem4->setLineId(elem1->LineId());

		PTR_GLine newElem5 = std::make_shared<CGLine>();
		newElem5->setStart(ps4);
		newElem5->setEnd(end2);
		newElem5->setStatus(elem1->Status());
		newElem5->setSentence(elem1->Sentence());
		//newElem5->setLineId(elem1->LineId());

		compensationElemVector.push_back(newElem1);
		compensationElemVector.push_back(newElem2);
		compensationElemVector.push_back(newElem3);
		compensationElemVector.push_back(newElem4);
		compensationElemVector.push_back(newElem5);

		temp_compElemVec.push_back(newElem1);
		temp_compElemVec.push_back(newElem2);
		temp_compElemVec.push_back(newElem3);
		temp_compElemVec.push_back(newElem4);
		temp_compElemVec.push_back(newElem5);
		compensationElemVector_all.push_back(temp_compElemVec);
	}

}