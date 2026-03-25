#pragma once
#include "CGeoPoint3D.h"
#include "CGeoVector3D.h"
#include "InfoPosMachineTool.h"
#include "CDelaunayMesh.h"

class CCloud_Semicircle
{
public:
	CCloud_Semicircle();
	~CCloud_Semicircle() {}

	// 构造半圆点云
	void						 initialize(double _radius, double _err, double _length = 0.0);
	void						 initialize2(double _radius, double _divided_degree, double _length = 0.0);
	void						 initialize3(double _radius, int _num_pts, double _length = 0.0);

	std::vector<CGeoPoint3D>     getMarginPoints();

	// 转换位置
	CCloud_Semicircle			 transform(double _dis_clp_to_toolCooerd, InfoPosMachineTool _M_input, CGeoVector3D& dir_move);
	CCloud_Semicircle			 transform(CRobotMatrix _m);
	// 设置圆心                   
	void                         setCenter(CGeoPoint3D _center);
	void                         setCenter(double _centerX, double _centerY, double _centerZ);
	// 压入点云
	void						 pushBack(CGeoPoint3D _onePt);
	void						 pushBack(std::vector<CGeoPoint3D>& _onePts);
	// 转换圆心位置
	void						 transform_center(CRobotMatrix _m);
	// 转换成Mesh
	CDelaunayMesh				 output_mesh();

	CGeoPoint3D                  getNegtiveEnd();
	CGeoPoint3D                  getPositiveEnd();

private:
	std::vector<CGeoPoint3D>	 margin_;
	//std::vector<CGeoPoint3D>	 margin_down_14; // 从逆Z轴方向，按逆时针顺序存储,处于14象限, 是刀具底的前边缘
	//std::vector<CGeoPoint3D>	 margin_up_14; // 从逆Z轴方向，按逆时针顺序存储,处于14象限, 是刀具盖的前边缘
	//std::vector<CGeoPoint3D>	 margin_down_23; // 从逆Z轴方向，按逆时针顺序存储,处于23象限, 是刀具底的后边缘
	//std::vector<CGeoPoint3D>	 margin_up_23; // 从逆Z轴方向，按逆时针顺序存储,处于23象限, 是刀具盖的后边缘
	CGeoPoint3D					 center_;
};

