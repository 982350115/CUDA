#pragma once
#include "CDelaunayToolInterface.h"

class CDelaunayToolCone : public CDelaunayToolInterface
{
public:
	CDelaunayToolCone();
	~CDelaunayToolCone();

	virtual void					   inputToolInfo(InfoTool& _toolSet, double _error);		// 构造半个刀具的点云

	//virtual std::vector<CDelaunayMesh> outputToolMeshes(InfoPosMachineToolBlock& _input_path);

private:
	// 曲率半径小于刀具半径的扫掠体（存在自交，特殊处理）
	//std::vector<CDelaunayMesh> 	   createArcsWithSmallRadius(InfoGArc _info, double _error);

	// 曲率半径大于刀具半径的扫掠体（不存在自交，传统方法处理）
	//CDelaunayMesh					   createArcWithLargeRadius(InfoPosMachineToolBlock& _input_path);

	CDelaunayMesh					   createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id);
	CDelaunayMesh					   createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov);
	CDelaunayMesh					   createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov);
	// 直线扫掠（不存在自交，中间过程不要，传统方法处理）
	CDelaunayMesh					   createLine(InfoPosMachineToolBlock& _input_path);
};

