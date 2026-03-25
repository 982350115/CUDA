#pragma once
#include "CDelaunayToolInterface.h"

class CDelaunayToolRoundNose : public CDelaunayToolInterface
{
public:
	CDelaunayToolRoundNose();
	~CDelaunayToolRoundNose();

	virtual void					   inputToolInfo(InfoTool& _toolSet, double _error);		// 构造半个刀具的点云

private:
	CDelaunayMesh					   createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id);

	// 直线扫掠（不存在自交，中间过程不要，传统方法处理）
	CDelaunayMesh					   createLine(InfoPosMachineToolBlock& _input_path);
	CDelaunayMesh					   createLines(InfoPosMachineToolBlock& _input_path);

	CDelaunayMesh					   createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov);
	CDelaunayMesh					   createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov);

	std::vector<CGeoPoint3D>           createSectionProfile(InfoPosMachineTool& _thisPt, CGeoVector3D _movDir);
	int                                num_pts_in_xyPlane_semiCircle_quadrant14; // xy平面内14象限半圆弧刀刃截面上的点数
	int                                num_pts_in_yzPlane_qtrCircle;   // yz平面内y正方向4象限1/4圆弧刀刃截面上的点数
};

