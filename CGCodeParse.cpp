#include "stdafx.h"
#include "CGCodeParse.h"
#pragma warning(disable:4834)


CGCodeParse::CGCodeParse() : text(""),
sentenceList(QStringList(0)),
lastPoint(CGPos6()),
status(CGStatus())
{
	unstd_std_orders = singleton<BufferSetting>::get_instance()->get_standard_orders();

	vec_words_unstd.clear();
	vec_words_std.clear();
	int num = unstd_std_orders.size();
	if (num > 0)
	{
		for (int i = 0; i < num; i++)
		{
			// 对第i个宏指令的变换
			QString line1 = unstd_std_orders.at(i).order_unstd;
			QString line2 = unstd_std_orders.at(i).order_std;

			QList<QString> unstd_words = line1.split(";", Qt::SkipEmptyParts);
			QList<QString> std_words   = line2.split(";", Qt::SkipEmptyParts);

			vec_words_unstd.push_back(unstd_words);
			vec_words_std.push_back(std_words);
		}
	}
}

CGCodeParse::~CGCodeParse()
{

}

void CGCodeParse::setToolExpression()
{
	QString match_letter_1 = "T(\\d+)M6";
	QString match_letter_2 = "T(\\d)M6";
	QString match_letter_3 = "T(\\d+)M06";
	QString match_letter_4 = "T(\\d)M06";

	addExpression(match_letter_1, tool_matching_standards);
	addExpression(match_letter_2, tool_matching_standards);
	addExpression(match_letter_3, tool_matching_standards);
	addExpression(match_letter_4, tool_matching_standards);
}

void CGCodeParse::setCodeExpression()
{
	QString match_letter_1 = "\\w\\d+";
	QString match_letter_2 = "\\w\\d+\\.\\d+";
	QString match_letter_3 = "\\w\\.\\d+";
	QString match_letter_4 = "\\w(-?\\d)";
	QString match_letter_5 = "\\w(-?\\d+)\\.\\d+";
	QString match_letter_6 = "\\w\\-?.\\d+";
	addExpression(match_letter_1, code_matching_standards);
	addExpression(match_letter_2, code_matching_standards);
	addExpression(match_letter_3, code_matching_standards);
	addExpression(match_letter_4, code_matching_standards);
	addExpression(match_letter_5, code_matching_standards);
	addExpression(match_letter_6, code_matching_standards);
}

void CGCodeParse::setXyzabcExpression()
{
	QString match_letter_1 = "(X|Y|Z|A|B|C)\\d+";
	QString match_letter_2 = "(X|Y|Z|A|B|C)\\d+\\.\\d+";
	QString match_letter_3 = "(X|Y|Z|A|B|C)\\.\\d+";
	QString match_letter_4 = "(X|Y|Z|A|B|C)(-?\\d)";
	QString match_letter_5 = "(X|Y|Z|A|B|C)(-?\\d+)\\.\\d+";
	QString match_letter_6 = "(X|Y|Z|A|B|C)\\-?.\\d+";
	addExpression(match_letter_1, xyzabc_matching_standards);
	addExpression(match_letter_2, xyzabc_matching_standards);
	addExpression(match_letter_3, xyzabc_matching_standards);
	addExpression(match_letter_4, xyzabc_matching_standards);
	addExpression(match_letter_5, xyzabc_matching_standards);
	addExpression(match_letter_6, xyzabc_matching_standards);
}

void CGCodeParse::addExpression(QString& match_word, std::vector<QRegularExpression>& _expression_)
{
	QRegularExpression new_exp;
	new_exp.setPattern(match_word);
	_expression_.push_back(new_exp);
}

//解析代码入口，返回element数组
std::vector<PTR_GElement> CGCodeParse::ParseFrom(const QString& textEdit) {
	//每次解析的开始，对状态值和上一点坐标初始化
	lastPoint = CGPos6();
	status = CGStatus();

	//PTR_GElement tmpElement = std::make_shared<CGElement>();
	std::vector<PTR_GElement> res_elemList_all;
	PTR_GElement element_;

	//预处理：将文本内容分割成一行一行的存入sentenceList列中
	if (!PreProcces(textEdit)) {
		qDebug() << "文件为空...";
		return res_elemList_all;
	}

	//使用堆内存返回指针是正确的，但是注意可能产生内存泄露问题，在使用完毕后主函数中释放该段内存
	//遍历每一行并解析每一行
	for (int row = 0; row < sentenceList.length(); row++)
	{
		//element_ = parseSentence(row, sentenceList[row]);
		std::vector<PTR_GElement> elements_get = parseSentence2(row, sentenceList[row]);
		int num_get = elements_get.size();

		for (int i = 0; i < num_get; i++)
		{
			element_ = elements_get.at(i);
			res_elemList_all.push_back(element_);
		}
	}

	//删除这句就能解决使用纯虚函数的bug？？？
	//delete tmpElement;

	return res_elemList_all;
}

//预处理
bool CGCodeParse::PreProcces(const QString& textEdit) {
	this->text = textEdit;

	if (!text.isEmpty()) {
		//去前后空格
		text = text.trimmed();

		//全部大写
		text = text.toUpper();

		//按换行符\n分割文本内容
		CGCommonFunc com_tool;
		sentenceList = com_tool.splitBy(text, "\n");
		return true;
	}
	else {
		return false;
	}
}

bool CGCodeParse::MatchXyzabcSet(QString& _word)
{
	bool res = false;

	for (int i = 0; i < xyzabc_matching_standards.size(); i++)
	{
		QRegularExpression re_exp = xyzabc_matching_standards[i];

		QRegularExpressionMatch match = re_exp.match(_word);

		bool hasMatch = match.hasMatch();

		if (hasMatch)
		{
			res = true;
			return res;
		}
	}

	return res;
}

bool CGCodeParse::MatchToolSet(QString& _sentence)
{
	QString letter_layer = "M06";

	if (_sentence.contains(letter_layer, Qt::CaseInsensitive))
	{
		_sentence = _sentence.remove(letter_layer, Qt::CaseInsensitive);
		//_sentence = _sentence.remove("T", Qt::CaseInsensitive);

		_sentence = _sentence.trimmed();

		return true;
	}

	letter_layer = "M6";
	if (_sentence.contains(letter_layer, Qt::CaseInsensitive))
	{
		_sentence = _sentence.remove(letter_layer, Qt::CaseInsensitive);
		//_sentence = _sentence.remove("T", Qt::CaseInsensitive);

		_sentence = _sentence.trimmed();

		return true;
	}

	return false;
}

bool CGCodeParse::if_effective_sentence(QString& sentence)
{
	bool res = false;

	sentence = sentence.trimmed();
	sentence = sentence.toUpper();
	sentence = toStringWithSpaceSplit(sentence);
	QStringList strList = sentence.split(" ");

	int num = strList.count();

	if (!sentence.isEmpty() && (strList[0].at(0) == 'N' || strList[0].at(0) == 'X' || strList[0].at(0) == 'Y' || strList[0].at(0) == 'Z' || strList[0].at(0) == 'A' || strList[0].at(0) == 'B' || strList[0].at(0) == 'C' || strList[0].at(0) == 'S' || strList[0].at(0) == 'F' || strList[0].at(0) == 'G' || strList[0].at(0) == 'M' || strList[0].at(0) == 'T' || strList[0].at(0) == 'I' || strList[0].at(0) == 'J' || strList[0].at(0) == 'K'))
	{
		return true;
	}

	return res;
}

QString CGCodeParse::trans_unstandard_to_standard(QString& _sentence)
{
	QString res_sentence = _sentence;

	int num_cp = vec_words_unstd.size();
	if (num_cp > 0)
	{
		for (int i = 0; i < num_cp; i++)
		{
			QList<QString> words_unstd = vec_words_unstd.at(i);
			QList<QString> words_std   = vec_words_std.at(i);

			if (res_sentence.contains(words_unstd.at(0), Qt::CaseInsensitive))
			{
				for (int j = 0; j < words_unstd.size(); j++)
				{
					res_sentence.replace(words_unstd.at(j), words_std.at(j));
				}
			}
		}
	}

	return res_sentence;
}

QString CGCodeParse::toStringWithSpaceSplit(QString _preString)
{
	QString res_str;

	QStringList list = _preString.split(""); // 这里分割为每个字符，实际上分割为空字符串，相当于每个字符单独处理
	QRegularExpression ZIMU("[A-Za-z]"); // 匹配一个或多个字母
	QRegularExpression SHUZI("^-?\\d+(\\.\\d+)?$"); // 匹配一个或多个字母
	QRegularExpression DIAN("[.]"); // 匹配一个或多个字母
	for (int i = 0; i < list.size(); ++i) {
		if (i > 0 && ZIMU.match(list[i]).hasMatch() && (DIAN.match(list[i - 1]).hasMatch() || SHUZI.match(list[i - 1]).hasMatch())) { // 跳过第一个元素，因为它前面没有空格
			list[i].prepend(" "); // 在每个元素前插入空格
		}
	}
	res_str = list.join(""); // 重新连接字符串

	return res_str;
}

std::vector<PTR_GElement> CGCodeParse::parseSentence2(int _id, QString sentence)
{
	std::vector<PTR_GElement> res_element_all;

	PTR_GElement res_element = nullptr;

	if (sentence.isEmpty()) return res_element_all;

	status.lineID = _id;
	//每一行进行预处理,两头去空格
	sentence = sentence.trimmed();
	//每一行进行预处理,去掉；后面的注释
	int bpos = sentence.indexOf(";");//从前面开始查找
	sentence = sentence.left(bpos);//输出左边第N个字符串

	// 判定是否为刀具设定行
	if (MatchToolSet(sentence))
	{
		status.ifToolSet = true;
		QString number = sentence.remove("T", Qt::CaseInsensitive);
		status.toolID = number.toInt();
		res_element = createNoShapeElement(sentence, status, lastPoint);

		res_element_all.push_back(res_element);
		return res_element_all;
	}
	else
	{
		QStringList strList = sentence.split(" ");
		int num = strList.count();
		//提取指令参数

		//CodeMeaning _type;
		for (int i = 0; i < num; i++)
		{
			// 预备
			QString cmd = strList[i];
			cmd = cmd.trimmed();
			cmd = cmd.toUpper();

			// 确定指令类型
			//CodeType(cmd, _type);codeType
			CodeType(cmd, codeType);

			//根据指令类型更新状态信息，然后创建元素
			switch (codeType.codetyp)
			{
			case RELATIVE_CODE:
				status.isRelative = true;
				break;
			case ABSOLUTE_CODE:
				status.isRelative = false;
				break;
			case INCH_CODE:
				status.isMeter = true;
				break;
			case METER_CODE:
				status.isMeter = false;
				break;
			case L_KERF_CODE:
				status.isLeft = -1;
				status.addressD = extractDValFrom(sentence);
				break;
			case R_KERF_CODE:
				status.isLeft = 1;
				status.addressD = extractDValFrom(sentence);
				break;
			case CANCEL_KERF_CODE:
				status.isLeft = 0;
				status.addressD = 0;
				break;
			case P_LENG_CODE:
				status.isLong = 1;
				status.addressH = extractHValFrom(sentence);
				break;
			case N_LENG_CODE:
				status.isLong = -1;
				status.addressH = extractHValFrom(sentence);
				break;
			case CANCEL_LENG_CODE:
				status.isLong = 0;
				status.addressH = 0;
				break;
			case PLANE_XY_CODE:
				status.ifPlane = true;
				status.planeID = 2;
				break;
			case PLANE_ZX_CODE:
				status.ifPlane = true;
				status.planeID = 1;
				break;
			case PLANE_YZ_CODE:
				status.ifPlane = true;
				status.planeID = 0;
				break;
			case BACK_TO_START:
				status.ref_type = 0;
				break;
			case BACK_TO_REF:
				status.ref_type = 1;
				break;
			case CIRCLE_CODE:
				status.isCycle = true;
				status.isQuickLine = false;
				status.safe_val = extractRValFrom(sentence);
				status.deep_val = extractZValFrom(sentence);
				status.initZ_val = lastPoint.p[2];
				break;
			case CANCEL_CIRCLE_CODE:
				status.isCycle = false;
				break;
			case WORKPIECE_COORD54:
				status.localCoordID = 1;
				break;
			case WORKPIECE_COORD55:
				status.localCoordID = 2;
				break;
			case WORKPIECE_COORD56:
				status.localCoordID = 3;
				break;
			case WORKPIECE_COORD57:
				status.localCoordID = 4;
				break;
			case WORKPIECE_COORD58:
				status.localCoordID = 5;
				break;
			case WORKPIECE_COORD59:
				status.localCoordID = 6;
				break;
			case GRADIENT_COORD_CODE:
				status.gradiCoordID = 1;
				status.local_frame = extractCoordValFrom(sentence);
				break;
			case CANCEL_GRADIENT_COORD_CODE:
				status.gradiCoordID = 0;
				status.local_frame.SetRobotMatrix(0, 0, 0, 0, 0, 0);
				break;
			default:
				qDebug() << "未知命令";
				break;
			}
		}

		if (status.isCycle == false)
		{
			switch (codeType.movetyp)
			{
			case QUICK_LINE_CODE:
				status.isQuickLine = true;
				if (ifHas(sentence, 'X') || ifHas(sentence, 'Y') || ifHas(sentence, 'Z'))
				{
					res_element = createLineElement(sentence, status, lastPoint);
					res_element_all.push_back(res_element);
				}
				break;
			case LINE_CODE:
				status.isQuickLine = false;
				res_element = createLineElement(sentence, status, lastPoint);
				res_element_all.push_back(res_element);
				break;
			case ACW_ARC_CODE:
				status.isQuickLine = false;
				status.isAcw = 1;
				res_element = createArcElement(sentence, status, lastPoint);
				res_element_all.push_back(res_element);
				break;
			case CW_ARC_CODE:
				status.isQuickLine = false;
				status.isAcw = 0;
				res_element = createArcElement(sentence, status, lastPoint);
				res_element_all.push_back(res_element);
				break;
			case QUICK_LINE_CODE_NO_Z:
				status.isQuickLine = false;
				res_element = createLineElement_withoutZ(sentence, status, lastPoint);
				res_element_all.push_back(res_element);
				lastPoint = std::static_pointer_cast<CGShape>(res_element)->End();
				break;
			case REF_BACK:
				status.isQuickLine = true;
				res_element = createLineElement_runtimeEnd(sentence, status, lastPoint);  // 加载起始点为最后一点，终点为空的element
				res_element_all.push_back(res_element);
				status.isReferenceBack = true;
				break;
			default:
				qDebug() << "未知命令";
				res_element = createNoShapeElement(sentence, status, lastPoint);
				res_element_all.push_back(res_element);
				break;
			}
		}
	}

	if (res_element == nullptr)
	{
		res_element = createNoShapeElement(sentence, status, lastPoint);
		res_element_all.push_back(res_element);
	}

	//如果是图元类则将此元素的终点记录下来，作为下一个元素的起点使用
	if (res_element->isShape())
	{
		lastPoint = std::static_pointer_cast<CGShape>(res_element)->End();
	}

	if (status.isCycle == true)
	{
		// 加工
		// 得到当前打孔位置
		res_element = createLineElement(sentence, status, lastPoint);
		// 先到位置再下刀
		CGPos6 holePoint = std::static_pointer_cast<CGShape>(res_element)->End();
		double z_pos = 0.0;
		if (status.ref_type == 1)
		{
			z_pos = status.safe_val;
		}
		if (status.ref_type == 0)
		{
			z_pos = status.initZ_val;
		}
		holePoint.p[2] = z_pos;
		holePoint.G_frame_id = status.localCoordID;
		std::static_pointer_cast<CGShape>(res_element)->setEnd(holePoint);
		res_element_all.push_back(res_element);

		lastPoint = std::static_pointer_cast<CGShape>(res_element)->End();
		res_element = createLineElement(sentence, status, lastPoint);
		// 将打孔深度设置给终点，从上一个定位点向下加工
		CGPos6 holedeep = std::static_pointer_cast<CGShape>(res_element)->End();
		holedeep.p[2] = status.deep_val;
		//holePoint.G_frame_id = status.localCoordID;
		std::static_pointer_cast<CGShape>(res_element)->setEnd(holedeep);
		res_element_all.push_back(res_element);
		lastPoint = std::static_pointer_cast<CGShape>(res_element)->End();

		// 退回，按照G98、G99不同，分为两种退回点
		CGPos6 backPoint = lastPoint;
		if (status.ref_type == 1)
		{
			backPoint.p[2] = status.safe_val;
		}
		if (status.ref_type == 0)
		{
			backPoint.p[2] = status.initZ_val;
		}

		backPoint.G_frame_id = status.localCoordID;
		res_element = createLineElement(sentence, backPoint, status, holePoint);
		res_element_all.push_back(res_element);
	}

	//如果是图元类则将此元素的终点记录下来，作为下一个元素的起点使用
	if (res_element->isShape())
	{
		lastPoint = std::static_pointer_cast<CGShape>(res_element)->End();
	}

	return res_element_all;

}

void CGCodeParse::CodeType(const QString& cmd, CodeMeaning& res)
{
	//CodeMeaning res;

	if (cmd == "G91")//相对坐标
		res.codetyp = RELATIVE_CODE;
	else if (cmd == "G90")//绝对坐标
		res.codetyp = ABSOLUTE_CODE;
	else if (cmd == "G20")//英制
		res.codetyp = INCH_CODE;
	else if (cmd == "G21")//米制
		res.codetyp = METER_CODE;
	else if (cmd == "G40")//割缝补偿取消
		res.codetyp = CANCEL_KERF_CODE;
	else if (cmd == "G41")//左割缝补偿
		res.codetyp = L_KERF_CODE;
	else if (cmd == "G42")//右割缝补偿
		res.codetyp = R_KERF_CODE;
	else if (cmd == "G43")//刀具长度正补偿
		res.codetyp = P_LENG_CODE;
	else if (cmd == "G44")//刀具长度负补偿
		res.codetyp = N_LENG_CODE;
	else if (cmd == "G49")//刀具长度补偿取消
		res.codetyp = CANCEL_LENG_CODE;
	else if (cmd == "G17")//XY面
		res.codetyp = PLANE_XY_CODE;
	else if (cmd == "G18")//ZX面
		res.codetyp = PLANE_ZX_CODE;
	else if (cmd == "G19")//ZX面
		res.codetyp = PLANE_YZ_CODE;
	else if (cmd == "G98")//循环加工
		res.codetyp = BACK_TO_START;
	else if (cmd == "G99")//循环加工
		res.codetyp = BACK_TO_REF;
	else if (cmd == "G81" || cmd == "G82" || cmd == "G83" || cmd == "G84")
	{
		res.codetyp = CIRCLE_CODE;
		res.movetyp = QUICK_LINE_CODE_NO_Z;
	}
	else if (cmd == "G80")
		res.codetyp = CANCEL_CIRCLE_CODE;
	else if (cmd == "G54")
		res.codetyp = WORKPIECE_COORD54;
	else if (cmd == "G55")
		res.codetyp = WORKPIECE_COORD55;
	else if (cmd == "G56")
		res.codetyp = WORKPIECE_COORD56;
	else if (cmd == "G57")
		res.codetyp = WORKPIECE_COORD57;
	else if (cmd == "G58")
		res.codetyp = WORKPIECE_COORD58;
	else if (cmd == "G59")
		res.codetyp = WORKPIECE_COORD59;
	else if (cmd == "G68.2")
	{
		res.codetyp = GRADIENT_COORD_CODE;
		lastMoveCmd = "G68.2";
	}
	else if (cmd == "G69")
		res.codetyp = CANCEL_GRADIENT_COORD_CODE;
	else//处理其他情况
		res.codetyp = NO_USE_CODE;


	if (cmd == "G00" || cmd == "G0")//空车快移
	{
		lastMoveCmd = cmd;
		res.movetyp = QUICK_LINE_CODE;
	}
	if (cmd == "G28")//空车快移返回参考点
	{
		//lastMoveCmd = cmd; // 不作为模态保存
		res.movetyp = REF_BACK;
	}
	else if (cmd == "G01" || cmd == "G1" || cmd == "G81" || cmd == "G82" || cmd == "G83")//直线切割 钻孔
	{
		lastMoveCmd = cmd;
		res.movetyp = LINE_CODE;
	}
	else if (cmd == "G02" || cmd == "G2")//顺时针圆弧
	{
		lastMoveCmd = cmd;
		res.movetyp = CW_ARC_CODE;
	}
	else if (cmd == "G03" || cmd == "G3")//逆时针圆弧
	{
		lastMoveCmd = cmd;
		res.movetyp = ACW_ARC_CODE;
	}
	else if (cmd == "G04")
	{
		//lastMoveCmd = cmd; // 不作为模态保存
		res.movetyp = DWELL_CODE;
	}
	else if (!cmd.isEmpty() && (cmd.at(0) == 'X' || cmd.at(0) == 'Y' || cmd.at(0) == 'Z' || cmd.at(0) == 'A' || cmd.at(0) == 'B' || cmd.at(0) == 'C' || cmd.at(0) == 'I' || cmd.at(0) == 'J' || cmd.at(0) == 'K'))
	{
		if (lastMoveCmd == "G00" || lastMoveCmd == "G0")
		{
			res.movetyp = QUICK_LINE_CODE;
		}
		else if (lastMoveCmd == "G01" || lastMoveCmd == "G1")
		{
			res.movetyp = LINE_CODE;
		}
		else if (lastMoveCmd == "G02" || lastMoveCmd == "G2")
		{
			res.movetyp = CW_ARC_CODE;
		}
		else if (lastMoveCmd == "G03" || lastMoveCmd == "G3")
		{
			res.movetyp = ACW_ARC_CODE;
		}
		else
		{
			qDebug() << "GCode Wrong in CGCodeParse.cpp function CodeType";
		}
	}


	//if (res.movetyp == NO_MOVE)
	//{
	//	if (cmd == "G00" || cmd == "G0")//空车快移
	//	{
	//		lastMoveCmd = cmd;
	//		res.movetyp = QUICK_LINE_CODE;
	//	}
	//	if (cmd == "G28")//空车快移返回参考点
	//	{
	//		lastMoveCmd = cmd;
	//		res.movetyp = REF_BACK;
	//	}
	//	else if (cmd == "G01" || cmd == "G1" || cmd == "G81" || cmd == "G82" || cmd == "G83")//直线切割 钻孔
	//	{
	//		lastMoveCmd = cmd;
	//		res.movetyp = LINE_CODE;
	//	}
	//	else if (cmd == "G02" || cmd == "G2")//顺时针圆弧
	//	{
	//		lastMoveCmd = cmd;
	//		res.movetyp = CW_ARC_CODE;
	//	}
	//	else if (cmd == "G03" || cmd == "G3")//逆时针圆弧
	//	{
	//		lastMoveCmd = cmd;
	//		res.movetyp = ACW_ARC_CODE;
	//	}	
	//	else if (cmd == "G04")
	//	{
	//		lastMoveCmd = cmd;
	//		res.movetyp = DWELL_CODE;
	//	}
	//	else if (!cmd.isEmpty() && (cmd.at(0) == 'X' || cmd.at(0) == 'Y' || cmd.at(0) == 'Z' || cmd.at(0) == 'A' || cmd.at(0) == 'B' || cmd.at(0) == 'C' || cmd.at(0) == 'I' || cmd.at(0) == 'J' || cmd.at(0) == 'K'))
	//	{
	//		if (lastMoveCmd == "G00" || lastMoveCmd == "G0")
	//		{
	//			res.movetyp = QUICK_LINE_CODE;
	//		}
	//		else if (lastMoveCmd == "G01" || lastMoveCmd == "G1")
	//		{
	//			res.movetyp = LINE_CODE;
	//		}
	//		else if (lastMoveCmd == "G02" || lastMoveCmd == "G2")
	//		{
	//			res.movetyp = CW_ARC_CODE;
	//		}
	//		else if (lastMoveCmd == "G03" || lastMoveCmd == "G3")
	//		{
	//			res.movetyp = ACW_ARC_CODE;
	//		}
	//		else
	//		{
	//			qDebug() << "GCode Wrong in CGCodeParse.cpp function CodeType";
	//		}
	//	}
	//}

	//return res;
}

bool CGCodeParse::ifHas(QString& _word_in, QChar _letter_in)
{
	if (_word_in.contains(_letter_in, Qt::CaseInsensitive))
		return true;
	else
		return false;
}

bool CGCodeParse::extractValFrom(QString& _word_in, QChar _letter_in, double& num_out)
{

	if (_word_in.contains(_letter_in, Qt::CaseInsensitive))
	{
		_word_in.remove(_letter_in, Qt::CaseInsensitive);

		num_out = _word_in.toDouble();

		return true;
	}

	return false;
}

int CGCodeParse::extractValFrom(QString& _word_in, QChar _letter_in)
{
	int num_out = 0;

	if (_word_in.contains(_letter_in, Qt::CaseInsensitive))
	{
		_word_in.remove(_letter_in, Qt::CaseInsensitive);

		num_out = _word_in.toInt();
	}

	return num_out;
}

int CGCodeParse::extractKeyValFrom(const QString& sentence, QChar _letter_in)
{
	int res = 0;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], _letter_in, num_out))
		{
			res = num_out;
		}
	}

	return res;
}

int CGCodeParse::extractHValFrom(const QString& sentence)
{
	int res = 0;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'H', num_out))
		{
			res = num_out;
		}
	}

	return res;
}

int CGCodeParse::extractDValFrom(const QString& sentence)
{
	int res = 0;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'D', num_out))
		{
			res = num_out;
		}
	}

	return res;
}

double CGCodeParse::extractRValFrom(const QString& sentence)
{
	double res = 0;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'R', num_out))
		{
			res = num_out;
		}
	}

	return res;
}

double CGCodeParse::extractZValFrom(const QString& sentence)
{
	double res = 0;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'Z', num_out))
		{
			res = num_out;
		}
	}

	return res;
}

CGPos6 CGCodeParse::extractAbsValFrom(const QString& sentence, CGPos6 lastPoint) // 得到句子中的绝对值
{
	CGPos6 res = lastPoint;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'X', num_out))
		{
			res.p[0] = num_out;
		}
		else if (extractValFrom(strList[i], 'Y', num_out))
		{
			res.p[1] = num_out;
		}
		else if (extractValFrom(strList[i], 'Z', num_out))
		{
			res.p[2] = num_out;
		}
		else if (extractValFrom(strList[i], 'A', num_out))
		{
			res.a = num_out;
		}
		else if (extractValFrom(strList[i], 'B', num_out))
		{
			res.b = num_out;
		}
		else if (extractValFrom(strList[i], 'C', num_out))
		{
			res.c = num_out;
		}
	}

	return res;
}

CGPos6 CGCodeParse::extractIncValFrom(const QString& sentence, CGPos6 lastPoint) // 得到句子中的相对值
{
	CGPos6 res = lastPoint;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'X', num_out))
		{
			res.p[0] = res.p[0] + num_out;
		}
		else if (extractValFrom(strList[i], 'Y', num_out))
		{
			res.p[1] = res.p[1] + num_out;
		}
		else if (extractValFrom(strList[i], 'Z', num_out))
		{
			res.p[2] = res.p[2] + num_out;
		}
		else if (extractValFrom(strList[i], 'A', num_out))
		{
			res.a = res.a + num_out;
		}
		else if (extractValFrom(strList[i], 'B', num_out))
		{
			res.b = res.b + num_out;
		}
		else if (extractValFrom(strList[i], 'C', num_out))
		{
			res.c = res.c + num_out;
		}
	}

	return res;
}

CGPos3 CGCodeParse::extractAbsCenterFrom(const QString& sentence, CGPos6 lastPoint)
{
	CGPos3 res; 
	res.p[0] = lastPoint.p[0];
	res.p[1] = lastPoint.p[1];
	res.p[2] = lastPoint.p[2];

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'I', num_out))
		{
			res.p[0] = num_out;
		}
		else if (extractValFrom(strList[i], 'J', num_out))
		{
			res.p[1] = num_out;
		}
		else if (extractValFrom(strList[i], 'K', num_out))
		{
			res.p[2] = num_out;
		}
	}

	return res;
}

CGPos3 CGCodeParse::extractIncCenterFrom(const QString& sentence, CGPos6 lastPoint)
{
	CGPos3 res;
	res.p[0] = lastPoint.p[0];
	res.p[1] = lastPoint.p[1];
	res.p[2] = lastPoint.p[2];

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'I', num_out))
		{
			res.p[0] = res.p[0] + num_out;
		}
		else if (extractValFrom(strList[i], 'J', num_out))
		{
			res.p[1] = res.p[1] + num_out;
		}
		else if (extractValFrom(strList[i], 'K', num_out))
		{
			res.p[2] = res.p[2] + num_out;
		}
	}

	return res;
}

CRobotMatrix CGCodeParse::extractCoordValFrom(const QString& sentence)
{
	CRobotMatrix res_m;

	CRobotParaEuler read_val;
	int P_val = 1;
	int Q_val = 123;
	double x_ = 0;
	double y_ = 0;
	double z_ = 0;
	double rx_ = 0;
	double ry_ = 0;
	double rz_ = 0;

	sentence.trimmed();
	QStringList strList = sentence.split(" ");
	int num = strList.count();

	for (int i = 0; i < num; i++)
	{
		double num_out = 0;
		if (extractValFrom(strList[i], 'P', num_out))
		{
			P_val = num_out;
		}
		else if (extractValFrom(strList[i], 'Q', num_out))
		{
			Q_val = num_out;
		}
		else if (extractValFrom(strList[i], 'X', num_out))
		{
			x_ = num_out;
		}
		else if (extractValFrom(strList[i], 'Y', num_out))
		{
			y_ = num_out;
		}
		else if (extractValFrom(strList[i], 'Z', num_out))
		{
			z_ = num_out;
		}
		else if (extractValFrom(strList[i], 'I', num_out))
		{
			rx_ = num_out;
		}
		else if (extractValFrom(strList[i], 'J', num_out))
		{
			ry_ = num_out;
		}
		else if (extractValFrom(strList[i], 'K', num_out))
		{
			rz_ = num_out;
		}
	}

	CRobotMatrix m_p, m_rx, m_ry, m_rz;
	m_p.SetRobotMatrix(x_, y_, z_, 0, 0, 0);
	m_ry.SetRobotMatrix(0, 0, 0, 0, ry_, 0);
	m_rz.SetRobotMatrix(0, 0, 0, 0, 0, rz_);

	switch (P_val)
	{
	case 0:
		m_rx.SetRobotMatrix(0, 0, 0, 0, 0, rx_);
		break;
	case 1:
		m_rx.SetRobotMatrix(0, 0, 0, rx_, 0, 0);
		break;
	default:
		m_rx.SetRobotMatrix(0, 0, 0, rx_, 0, 0);
		break;
	}
	
	switch (Q_val)
	{
	case 123:
		res_m = m_rz * m_ry * m_rx * m_p;
		break;
	case 132:
		res_m = m_ry * m_rz * m_rx * m_p;
		break;
	case 213:
		res_m = m_rz * m_rx * m_ry * m_p;
		break;
	case 231:
		res_m = m_rx * m_rz * m_ry * m_p;
		break;
	case 312:
		res_m = m_ry * m_rx * m_rz * m_p;
		break;
	case 321:
		res_m = m_rx * m_ry * m_rz * m_p;
		break;
	default:
		res_m = m_rz * m_ry * m_rx * m_p;
		break;
	}

	return res_m;
}

//创建非图元类型的元素
PTR_GElement CGCodeParse::createNoShapeElement(QString sentence, CGStatus status, CGPos6 lastPoint) {
	//不需要lastPoint这个参数
	Q_UNUSED(lastPoint);
	PTR_GNoShape noShapeElement = std::make_shared<CGNoShape>();

	//配置非图元类的元素，只需要状态和内容信息
	noShapeElement->setStatus(status);
	noShapeElement->setSentence(sentence);
	return noShapeElement;
}

//创建直线元素
PTR_GElement CGCodeParse::createLineElement(QString sentence, CGStatus status, CGPos6 lastPoint) {
	//对一行进行分割，按空格分割成单词列
	QStringList words  = sentence.split(" ");
	PTR_GLine lineElement = std::make_shared<CGLine>();
	CGPos6 end;

	// 下一个刀位点在自己坐标系下，那么用上一个刀位点初始化它的时候需要变换到下一个刀位点坐标系下
	CRobotMatrix LastF_in_M = singleton<BufferSetting>::get_instance()->get_frame_by_id(lastPoint.G_frame_id);
	CRobotMatrix thisF_in_M = singleton<BufferSetting>::get_instance()->get_frame_by_id(status.localCoordID);
	CRobotMatrix last_in_this = thisF_in_M.get_inverse_matrix() * LastF_in_M;
	CGPos6 lastPt_in_this = lastPoint;
	lastPt_in_this.trans(last_in_this);
	
	//相对坐标情况下，结果为增量式坐标
	if (status.isRelative)
	{
		end = extractIncValFrom(sentence, lastPt_in_this);
	}
	else {
		end = extractAbsValFrom(sentence, lastPt_in_this);
	}

	end.G_frame_id = status.localCoordID;

	//配置element，上一个线的终点lastPoint就是这条线的起点。
	lineElement->setStatus(status);
	lineElement->setEnd(end);
	lineElement->setStart(lastPoint);
	lineElement->setSentence(sentence);
	return lineElement;
}

PTR_GElement CGCodeParse::createLineElement_withoutZ(QString sentence, CGStatus status, CGPos6 lastPoint)
{
	//对一行进行分割，按空格分割成单词列
	QStringList words = sentence.split(" ");
	PTR_GLine lineElement = std::make_shared<CGLine>();
	CGPos6 end;

	end.G_frame_id = status.localCoordID;

	//相对坐标情况下，结果为增量式坐标
	if (status.isRelative)
	{
		end = extractIncValFrom(sentence, lastPoint);
	}
	else {
		end = extractAbsValFrom(sentence, lastPoint);
	}

	end.G_frame_id = status.localCoordID;
	lastPoint.G_frame_id = status.localCoordID;

	end.p[2] = lastPoint.p[2];

	//配置element，上一个线的终点lastPoint就是这条线的起点。
	lineElement->setStatus(status);
	lineElement->setEnd(end);
	lineElement->setStart(lastPoint);
	lineElement->setSentence(sentence);
	return lineElement;
}

PTR_GElement CGCodeParse::createLineElement(QString sentence, CGPos6 thisPoint, CGStatus status, CGPos6 lastPoint)
{
	//对一行进行分割，按空格分割成单词列
	PTR_GLine lineElement = std::make_shared<CGLine>();
	thisPoint.G_frame_id = status.localCoordID;

	//配置element，上一个线的终点lastPoint就是这条线的起点。
	lineElement->setStatus(status);
	lineElement->setEnd(thisPoint);
	lineElement->setStart(lastPoint);
	lineElement->setSentence(sentence);
	return lineElement;
}

PTR_GElement CGCodeParse::createLineElement_runtimeEnd(QString sentence, CGStatus status, CGPos6 startPoint)
{
	PTR_GLine lineElement = std::make_shared<CGLine>();
	//// 在G54等局部坐标系下，返回参考点首先是求得参考点在局部坐标系下的值，G28 Y0，是取其中的Y，XZ是局部坐标系下上一个点的坐标
	// 得到从机床坐标系到参考点坐标系的变换
	CRobotMatrix ref_in_M = singleton<BufferSetting>::get_instance()->get_Ref_Frame();
	CRobotMatrix M_in_ref = ref_in_M.get_inverse_matrix();
	
	// 获得上一个点在参考点坐标系下的位置
	CRobotMatrix L_in_M = singleton<BufferSetting>::get_instance()->get_frame_by_id(startPoint.G_frame_id);
	CGPos6 lastPt = startPoint;
	lastPt.trans(L_in_M);   // 得到上一个点在机床坐标系下的位置
	
	// 得到用返回参考点位置分量为零的值，替代的参考点
	CGPos6 midPoint;
	if (status.isRelative)
	{   // G91 G28 表示回到参考点
		lastPt.trans(M_in_ref); // 得到上一个点在参考点坐标系下的位置
		midPoint = extractAbsValFrom(sentence, lastPt);
		// 再将参考点坐标系下的点映射到机床坐标系下
		midPoint.trans(ref_in_M);
	}
	else 
	{	// G90 G28 表示回到机床零点
		midPoint = extractAbsValFrom(sentence, lastPt);
	}

	lineElement->setStatus(status);
	lineElement->setEndRef(midPoint);
	lineElement->setStart(startPoint);
	lineElement->setSentence(sentence);
	return lineElement;
}

//创建弧元素
PTR_GElement CGCodeParse::createArcElement(QString sentence, CGStatus status, CGPos6 lastPoint) {
	//对一行进行分割，按空格分割成单词列
	QStringList words = sentence.split(" ");
	PTR_GArc arcElement = std::make_shared<CGArc>();
	CGPos6 end;
	CGPos3 center;

	// 下一个刀位点在自己坐标系下，那么用上一个刀位点初始化它的时候需要变换到下一个刀位点坐标系下
	CRobotMatrix LastF_in_M = singleton<BufferSetting>::get_instance()->get_frame_by_id(lastPoint.G_frame_id);
	CRobotMatrix thisF_in_M = singleton<BufferSetting>::get_instance()->get_frame_by_id(status.localCoordID);
	CRobotMatrix last_in_this = thisF_in_M.get_inverse_matrix() * LastF_in_M;
	CGPos6 lastPt_in_this = lastPoint;
	lastPt_in_this.trans(last_in_this);

	//相对坐标情况下，结果为增量式坐标
	if (status.isRelative)
	{
		end    = extractIncValFrom(sentence, lastPt_in_this);
		center = extractIncCenterFrom(sentence, lastPt_in_this);
	}
	else {
		end    = extractAbsValFrom(sentence, lastPt_in_this);
		center = extractIncCenterFrom(sentence, lastPt_in_this);
	}

	//配置arcElement，上一个线的终点lastPoint就是这条线的起点。
	end.G_frame_id = status.localCoordID;

	arcElement->setStatus(status);
	arcElement->setEnd(end);
	arcElement->setStart(lastPoint);
	arcElement->setCentre(center);
	arcElement->setSentence(sentence);
	return arcElement;
}

////解析一行代码，生成一个element对象
////因为Element是纯虚函数，无法实例new出来，所以采用二重指针（指针的指针），res里放着指向Element的指针的地址
//PTR_GElement CGCodeParse::parseSentence(int _id, QString sentence)
//{
//	PTR_GElement res_element = nullptr;
//
//	if (sentence.isEmpty()) return res_element;
//
//	status.lineID = _id;
//	//每一行进行预处理,两头去空格
//	sentence = sentence.trimmed();
//	//每一行进行预处理,去掉；后面的注释
//	int bpos = sentence.indexOf(";");//从前面开始查找
//	sentence = sentence.left(bpos);//输出左边第N个字符串
//
//	// 判定是否为刀具设定行
//	if (MatchToolSet(sentence))
//	{
//		status.ifToolSet = true;
//		QString number = sentence.remove("T", Qt::CaseInsensitive);
//		status.toolID = number.toInt();
//		res_element = createNoShapeElement(sentence, status, lastPoint);
//
//		return res_element;
//	}
//	else
//	{
//		QStringList strList = sentence.split(" ");
//		int num = strList.count();
//		//提取指令参数
//
//		CodeMeaning	_type;
//		for (int i = 0; i < num; i++)
//		{
//			// 预备
//			QString cmd = strList[i];
//			cmd = cmd.trimmed();
//			cmd = cmd.toUpper();
//
//			// 确定指令类型
//			CodeType(cmd, _type);
//
//			//根据指令类型更新状态信息，然后创建元素
//			switch (_type.codetyp)
//			{
//			case RELATIVE_CODE:
//				status.isRelative = true;
//				break;
//			case ABSOLUTE_CODE:
//				status.isRelative = false;
//				break;
//			case INCH_CODE:
//				status.isMeter = true;
//				break;
//			case METER_CODE:
//				status.isMeter = false;
//				break;
//			case L_KERF_CODE:
//				status.isLeft = -1;
//				status.addressD = extractDValFrom(sentence);
//				break;
//			case R_KERF_CODE:
//				status.isLeft = 1;
//				status.addressD = extractDValFrom(sentence);
//				break;
//			case CANCEL_KERF_CODE:
//				status.isLeft = 0;
//				status.addressD = 0;
//				break;
//			case P_LENG_CODE:
//				status.isLong = 1;
//				status.addressH = extractHValFrom(sentence);
//				break;
//			case N_LENG_CODE:
//				status.isLong = -1;
//				status.addressH = extractHValFrom(sentence);
//				break;
//			case CANCEL_LENG_CODE:
//				status.isLong = 0;
//				status.addressH = 0;
//				break;
//			case PLANE_XY_CODE:
//				status.ifPlane = true;
//				status.planeID = 2;
//				break;
//			case PLANE_ZX_CODE:
//				status.ifPlane = true;
//				status.planeID = 1;
//				break;
//			case PLANE_YZ_CODE:
//				status.ifPlane = true;
//				status.planeID = 0;
//				break;
//			case BACK_TO_START:
//				status.ref_type = 0;
//				break;
//			case BACK_TO_REF:
//				status.ref_type = 1;
//				break;
//			default:
//				qDebug() << "未知命令";
//				break;
//			}
//		}
//
//		switch (_type.movetyp)
//		{
//		case QUICK_LINE_CODE:
//			status.isQuickLine = true;
//			res_element = createLineElement(sentence, status, lastPoint);
//			break;
//		case LINE_CODE:
//			status.isQuickLine = false;
//			res_element = createLineElement(sentence, status, lastPoint);
//			break;
//		case ACW_ARC_CODE:
//			status.isQuickLine = false;
//			status.isAcw = 1;
//			res_element = createArcElement(sentence, status, lastPoint);
//			break;
//		case CW_ARC_CODE:
//			status.isQuickLine = false;
//			status.isAcw = 0;
//			res_element = createArcElement(sentence, status, lastPoint);
//			break;
//		default:
//			qDebug() << "未知命令";
//			res_element = createNoShapeElement(sentence, status, lastPoint);
//			break;
//		}
//
//		if (res_element == nullptr)
//		{
//			res_element = createNoShapeElement(sentence, status, lastPoint);
//		}
//
//		//如果是图元类则将此元素的终点记录下来，作为下一个元素的起点使用
//		if (res_element->isShape())
//		{
//			lastPoint = std::static_pointer_cast<CGShape>(res_element)->End();
//		}
//
//		return res_element;
//	}
//}