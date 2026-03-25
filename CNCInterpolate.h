#pragma once
#include "defines_typedef.h"
#include "CGCommonFunc.h"
#include "CGeoVector3D.h"
#include "CGeoPoint3D.h"

class CNCInterpolate
{
public:
	std::vector<CGeoVector3D> Interpolate(CGPos6 _ps, CGPos6 _pe, CGPos3 _pc, int _planeID, int _ifAcw, double _chordHightErr);
	std::vector<CGeoVector3D> Interpolate(CGeoPoint3D _ps, CGeoPoint3D _pe, CGeoPoint3D _pc, int _planeID, int _ifAcw, double _chordHightErr);
	InfoGArc                  extractInfo(CGPos6 _ps, CGPos6 _pe, CGPos3 _pc, int _planeID, int _ifAcw);

private:
	void chordHightError(CGeoVector3D _vs, CGeoVector3D _ve, double _chordHightErr, std::vector<CGeoVector3D>& _in_out_res);
};

