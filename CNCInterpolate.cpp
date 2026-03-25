#include "stdafx.h"
#include "CNCInterpolate.h"
#include "CRobotMatrix.h"

std::vector<CGeoVector3D> CNCInterpolate::Interpolate(CGPos6 _ps, CGPos6 _pe, CGPos3 _pc, int _planeID, int _ifAcw, double _chordHightErr)
{
	std::vector<CGeoVector3D> _in_out_res;

	int elem_axis1 = (_planeID + 1) % 3;		//x位置 p[axis1] 其中		    
	int elem_axis2 = (_planeID + 2) % 3;		//y位置 p[axis2] 其中 
	int elem_axis3 = _planeID % 3;				//z位置 p[axis3] 其中 

	double angle_vector = 0;
	double step_angles = 1.0;

	double ax = _ps.p[elem_axis1] - _pc.p[elem_axis1];
	double ay = _ps.p[elem_axis2] - _pc.p[elem_axis2];
	double bx = _pe.p[elem_axis1] - _pc.p[elem_axis1];
	double by = _pe.p[elem_axis2] - _pc.p[elem_axis2];

	double start_angle = atan2(ay, ax) * 180 / PI;
	double r = sqrt(ax * ax + ay * ay);

	CGeoVector3D v_s(ax, ay, 0);
	CGeoVector3D v_e(bx, by, 0);
	double ang = v_s.AngleBetweenTwoVector(v_e) * 180 / PI; // 向量夹角

	CGeoVector3D vv_s(r, 0, 0);
	CGeoVector3D vv_s1(0, -1 * r, 0);
	CGeoVector3D vv_s2(-1 * r, 0, 0);
	CGeoVector3D vv_s3(0, r, 0);

	double dir = ax * by - ay * bx;
	if (dir < 0) // 数学上以X轴为0的顺时针方向角，角度为负
	{
		ang = -1 * ang;
	}

	double dis_se = sqrt((_pe.p[elem_axis1] - _ps.p[elem_axis1]) * (_pe.p[elem_axis1] - _ps.p[elem_axis1]) + (_pe.p[elem_axis2] - _ps.p[elem_axis2]) * (_pe.p[elem_axis2] - _ps.p[elem_axis2]));
	if (abs(dis_se - 2*r) < 1e-3) // 如果是半圆
	{
		if (_ifAcw == 0) // 顺时针指令
		{
			_in_out_res.push_back(vv_s);
			chordHightError(vv_s, vv_s1, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s1);
			chordHightError(vv_s1, vv_s2, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s2);
		}
		else
		{
			_in_out_res.push_back(vv_s);
			chordHightError(vv_s, vv_s3, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s3);
			chordHightError(vv_s3, vv_s2, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s2);
		}
	}
	else if (dis_se < 1e-3)
	{
		if (_ifAcw == 0) // 顺时针指令
		{
			_in_out_res.push_back(vv_s);
			chordHightError(vv_s, vv_s1, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s1);
			chordHightError(vv_s1, vv_s2, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s2);
			chordHightError(vv_s2, vv_s3, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s3);
			chordHightError(vv_s3, vv_s, _chordHightErr, _in_out_res);
		}
		else
		{
			_in_out_res.push_back(vv_s);
			chordHightError(vv_s, vv_s3, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s3);
			chordHightError(vv_s3, vv_s2, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s2);
			chordHightError(vv_s2, vv_s1, _chordHightErr, _in_out_res);
			//_in_out_res.push_back(vv_s1);
			chordHightError(vv_s1, vv_s, _chordHightErr, _in_out_res);
		}
	}
	else
	{
		CGeoVector3D vv_e(r * cos(ang / 180 * PI), r * sin(ang / 180 * PI), 0);
		if (_ifAcw == 0) // 顺时针指令
		{
			if (ang > 0) // 以起始向量为0°的x轴，ang>0 表明终止向量在X轴上方，如果顺时针，转动角度超过180° ：0~-180，180~ang
			{
				_in_out_res.push_back(vv_s);
				chordHightError(vv_s, vv_s1, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_s1);
				chordHightError(vv_s1, vv_s2, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_s2);
				chordHightError(vv_s2, vv_e, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_e);

			}
			else // 以起始向量为0°的x轴，ang<0 表明终止向量在X轴下方，如果顺时针，转动角度小于180°：0~ang
			{
				_in_out_res.push_back(vv_s);
				chordHightError(vv_s, vv_e, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_e);
			}
		}
		else if (_ifAcw == 1) // 逆时针指令
		{
			if (ang > 0) // 以起始向量为0°的x轴，ang>0 表明终止向量在X轴上方，如果逆时针，转动角度小于180°：0~ang
			{
				_in_out_res.push_back(vv_s);
				chordHightError(vv_s, vv_e, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_e);
			}
			else // 以起始向量为0°的x轴，ang<0 表明终止向量在X轴下方，如果逆时针，转动角度大于180° ：0~180，-180~ang
			{
				_in_out_res.push_back(vv_s);
				chordHightError(vv_s, vv_s3, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_s3);
				chordHightError(vv_s3, vv_s2, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_s2);
				chordHightError(vv_s2, vv_e, _chordHightErr, _in_out_res);
				//_in_out_res.push_back(vv_e);
			}
		}

	}

	// 确定初始向量角度，将从原点作为起始点，长度为半径，方向为X轴的矢量，绕原点（Z轴）旋转初始向量角度
	CRobotMatrix rot_m;
	rot_m.SetRobotMatrix(_pc.p[elem_axis1], _pc.p[elem_axis2], _pc.p[elem_axis3], 0 , 0, start_angle);
	int num = _in_out_res.size();
	for (int i = 0; i < num; i++)
	{
		_in_out_res[i] = rot_m * _in_out_res[i];
	}

	return _in_out_res;
}

//std::vector<CGeoVector3D> CNCInterpolate::Interpolate(CGeoPoint3D _ps, CGeoPoint3D _pe, CGeoPoint3D _pc, int _planeID, int _ifAcw, double _chordHightErr)
//{
//
//}

void CNCInterpolate::chordHightError(CGeoVector3D _vs, CGeoVector3D _ve, double _chordHightErr, std::vector<CGeoVector3D>& _in_out_res)
{
	std::vector<CGeoVector3D> res;

	CGeoVector3D mid_line  = (_vs + _ve) / 2;
	CGeoVector3D mid_chord = _vs.Interpolate(_ve, 0.5);

	CGeoVector3D v_dis = mid_line - mid_chord;
	double dis = v_dis.Length();

	if (dis < _chordHightErr)
	{
		_in_out_res.push_back(_ve);
	} 
	else
	{
		chordHightError(_vs, mid_chord, _chordHightErr, _in_out_res);
		chordHightError(mid_chord, _ve, _chordHightErr, _in_out_res);
	}
}

InfoGArc CNCInterpolate::extractInfo(CGPos6 _ps, CGPos6 _pe, CGPos3 _pc, int _planeID, int _ifAcw)
{
	InfoGArc res_info;

	int elem_axis1 = (_planeID + 1) % 3;		//x位置 p[axis1] 其中		    
	int elem_axis2 = (_planeID + 2) % 3;		//y位置 p[axis2] 其中 
	int elem_axis3 = _planeID % 3;				//y位置 p[axis2] 其中 

	double ax = _ps.p[elem_axis1] - _pc.p[elem_axis1];
	double ay = _ps.p[elem_axis2] - _pc.p[elem_axis2];
	double bx = _pe.p[elem_axis1] - _pc.p[elem_axis1];
	double by = _pe.p[elem_axis2] - _pc.p[elem_axis2];

	double start_angle = atan2(ay, ax) * 180 / PI;
	double r = sqrt(ax * ax + ay * ay);

	CGeoVector3D v_s(ax, ay, 0);
	CGeoVector3D v_e(bx, by, 0);
	double ang = v_s.AngleBetweenTwoVector(v_e) * 180 / PI; // 向量夹角

	double dir = ax * by - ay * bx;
	if (dir < 0) // 数学上以X轴为0的顺时针方向角，角度为负
	{
		ang = -1 * ang;
	}

	double dis_se = sqrt((_pe.p[elem_axis1] - _ps.p[elem_axis1]) * (_pe.p[elem_axis1] - _ps.p[elem_axis1]) + (_pe.p[elem_axis2] - _ps.p[elem_axis2]) * (_pe.p[elem_axis2] - _ps.p[elem_axis2]));
	if (abs(dis_se - 2 * r) < 1e-3) // 如果是半圆
	{
		if (_ifAcw == 0) // 顺时针指令
		{
			res_info.ang_move = -180;
		}
		else
		{
			res_info.ang_move = 180;
		}
	}
	else if (dis_se < 1e-3)
	{
		if (_ifAcw == 0) // 顺时针指令
		{
			res_info.ang_move = -360;
		}
		else
		{
			res_info.ang_move = 360;
		}
	}
	else
	{
		CGeoVector3D vv_e(r * cos(ang / 180 * PI), r * sin(ang / 180 * PI), 0);
		if (_ifAcw == 0) // 顺时针指令
		{
			if (ang > 0) // 以起始向量为0°的x轴，ang>0 表明终止向量在X轴上方，如果顺时针，转动角度超过180° ：0~-180，180~ang
			{
				res_info.ang_move = -1*(360-ang);

			}
			else // 以起始向量为0°的x轴，ang<0 表明终止向量在X轴下方，如果顺时针，转动角度小于180°：0~ang
			{
				res_info.ang_move = ang;
			}
		}
		else if (_ifAcw == 1) // 逆时针指令
		{
			if (ang > 0) // 以起始向量为0°的x轴，ang>0 表明终止向量在X轴上方，如果逆时针，转动角度小于180°：0~ang
			{
				res_info.ang_move = ang;
			}
			else // 以起始向量为0°的x轴，ang<0 表明终止向量在X轴下方，如果逆时针，转动角度大于180° ：0~180，-180~ang
			{
				res_info.ang_move = 360 - abs(ang);
			}
		}

	}

	res_info.planeID   = _planeID;
	res_info.radius    = r;
	res_info.ang_start = start_angle;
	res_info.ifAcw     = _ifAcw;
	res_info.p_start   = _ps;
	res_info.p_end     = _pe;
	res_info.p_center  = _pc;

	return res_info;
}