#pragma once
#include "CGCommonFunc.h"
#include "defines_vtk.h"
#include "defines_typedef.h"
#include "CStringTranslator.h"

class CGElement
{
public:
	CGElement();
	~CGElement();

public:
	QString Sentence();
	CGStatus Status();
	int  LineId();
	void setSentence(QString);
	void setStatus(CGStatus status);
	void setLineId(int _id);
	virtual void offset_normal(double _dis) = 0;
	virtual bool isShape() = 0;
	virtual void interpolate(InfoPosMachineToolBlock& _path_, double err = 0.01) = 0;

	CStringTranslator trans_tool;

protected:
	CGStatus status;
	QString  sentence;
	bool     if_shape = false;
	bool     is_arc = false;
};
typedef std::shared_ptr<CGElement> PTR_GElement;
typedef std::vector<PTR_GElement> GElement_Block;


class CGNoShape :public CGElement
{
public:
	CGNoShape();
	~CGNoShape();

	virtual void offset_normal(double _dis) {}
	virtual bool isShape() { return if_shape; }
	virtual void interpolate(InfoPosMachineToolBlock& _path_, double err = 0.01) {}
};
typedef std::shared_ptr<CGNoShape> PTR_GNoShape;


class CGShape :public CGElement
{
public:
	CGShape();
	~CGShape();

	CGPos6 Start();
	CGPos6 End();
	void setStart(CGPos6 start);
	void setEnd(CGPos6 end);
	void setStartRef(CGPos6 ref); // 设置参考点
	void setEndRef(CGPos6 ref);
	virtual bool isShape() { return if_shape; }
	virtual bool isArc() { return is_arc; }

	virtual vtkSmartPointer<vtkActor> CreatShape(double _r = 0, double _g = 0, double _b = 0) = 0;
	virtual void CreatePolyShape(vtkAppendPolyData* _mapper) = 0;

protected:
	vtkSmartPointer<vtkActor> actor_;

protected:
	CGPos6 start, end;
};
typedef std::shared_ptr<CGShape> PTR_GShape;


class CGLine :public CGShape
{
public:
	CGLine();
	~CGLine();

	virtual void offset_normal(double _dis);
	virtual vtkSmartPointer<vtkActor> CreatShape(double _r = 0, double _g = 0, double _b = 0);
	virtual void CreatePolyShape(vtkAppendPolyData* _mapper);
	virtual void interpolate(InfoPosMachineToolBlock& _path_, double err = 0.01);
};
typedef std::shared_ptr<CGLine> PTR_GLine;


class CGArc :public CGShape
{
public:
	CGArc();
	~CGArc();

	CGPos3 Centre();
	void setCentre(CGPos3);
	bool ifEntireCircle();
	virtual bool isArc() { return is_arc; }
	virtual void offset_normal(double _dis);
	virtual vtkSmartPointer<vtkActor> CreatShape(double _r = 0, double _g = 0, double _b = 0);
	virtual void CreatePolyShape(vtkAppendPolyData* _mapper);
	virtual void interpolate(InfoPosMachineToolBlock& _path_, double err = 0.01);

private:
	CGPos3 centre;
};
typedef std::shared_ptr<CGArc> PTR_GArc;

