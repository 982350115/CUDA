#pragma once
#include "CGElement.h"
#include "CGCommonFunc.h"
#include "CRobotMatrix.h"
#include "BufferSetting.h"

class CGCodeParse
{
public:
	CGCodeParse();
	~CGCodeParse();


	//解析代码入口，返回element数组
	std::vector<PTR_GElement> ParseFrom(const QString& textEdit);
	//判断是否为有效G代码
	bool					  if_effective_sentence(QString& sentence);
	//将非标准宏翻译成标准语句
	QString					  trans_unstandard_to_standard(QString& _sentence);
	//解析一行代码，生成一组element对象，因为有的行有两个或两个以上G代码
	std::vector<PTR_GElement> parseSentence2(int _id, QString sentence);
	//将数字做字母连续没有空格分割的字符串每个字母前加入空格
	QString					  toStringWithSpaceSplit(QString _preString);
	//预处理
	bool					  PreProcces(const QString& textEdit);

private:
	//获取命令类型
	void					  CodeType(const QString& cmd, CodeMeaning& res);
	//CodeMeaning  CodeType_first(const QString& cmd);  // 专为第一个字符是X、Y、Z的G01、G00而设置

	//分别创建非图元，直线，弧元素
	PTR_GElement createNoShapeElement(QString sentence, CGStatus status, CGPos6 lastPoint);
	PTR_GElement createLineElement(QString sentence, CGStatus status, CGPos6 lastPoint);
	PTR_GElement createLineElement_withoutZ(QString sentence, CGStatus status, CGPos6 lastPoint);
	PTR_GElement createLineElement(QString sentence, CGPos6 thisPoint, CGStatus status, CGPos6 lastPoint);
	PTR_GElement createLineElement_runtimeEnd(QString sentence, CGStatus status, CGPos6 startPoint);
	PTR_GElement createArcElement(QString sentence, CGStatus status, CGPos6 lastPoint);
	
	//提取数值
	bool         ifHas(QString& _word_in, QChar _letter_in);
	bool		 extractValFrom(QString& _word_in, QChar _letter_in, double& num_out);
	int  		 extractValFrom(QString& _word_in, QChar _letter_in);
	int          extractKeyValFrom(const QString& sentence, QChar _letter_in);
	int          extractHValFrom(const QString& sentence);
	int          extractDValFrom(const QString& sentence);
	double       extractRValFrom(const QString& sentence);
	double       extractZValFrom(const QString& sentence);
	CGPos6		 extractAbsValFrom(const QString& sentence, CGPos6 lastPoint); // 得到句子中的绝对值
	CGPos6		 extractIncValFrom(const QString& sentence, CGPos6 lastPoint); // 得到句子中的相对值
	CGPos3       extractAbsCenterFrom(const QString& sentence, CGPos6 lastPoint);
	CGPos3       extractIncCenterFrom(const QString& sentence, CGPos6 lastPoint);
	CRobotMatrix extractCoordValFrom(const QString& sentence);

	bool		 MatchToolSet(QString& _sentence);
	bool		 MatchXyzabcSet(QString& _word);
	void		 setToolExpression();
	void		 setCodeExpression();
	void		 setXyzabcExpression();
	void		 addExpression(QString& match_word, std::vector<QRegularExpression>& _expression_);
private:
	QString      text;                    //输入文本的内容
	CodeMeaning	 codeType;                //因为指令是模态的，所以作为成员变量，一直保持原来的指令状态
	QStringList  sentenceList;            //输入文本的内容按行分解成行列表
	CGStatus     status;
	CGPos6       lastPoint;               // 记录上一节末点坐标
	QString      lastMoveCmd = "G00";     // 记录上一次指令
	CGPos6       ref_point;               // 参考点在机床坐标系下的位置
	// 存储循环

	std::vector<QRegularExpression>      tool_matching_standards;
	std::vector<QRegularExpression>      code_matching_standards;
	std::vector<QRegularExpression>      xyzabc_matching_standards;

	std::vector<InfoOrdersCp>			 unstd_std_orders;
	std::vector<QList<QString>>          vec_words_unstd;
	std::vector<QList<QString>>          vec_words_std;
//public:
//	PTR_GElement parseSentence(int _id, QString sentence);
};

