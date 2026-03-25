#pragma once
#include "CDelaunayToolInterface.h"
#include "CDelaunayMesh.h"
#include "CCloud_Semicircle.h"
#include "CCloud_squareArray.h"

class CDelaunayToolFlat : public CDelaunayToolInterface
{
public:
	CDelaunayToolFlat();
	~CDelaunayToolFlat();
		
	virtual void					   inputToolInfo(InfoTool& _toolSet, double _error);		// 构造半个刀具的点云
	
private:
	// 曲率半径大于刀具半径的扫掠体（不存在自交，传统方法处理）
	CDelaunayMesh					   createSubArcWithLargeRadius(InfoPosMachineToolBlock& _input_path, int start_id, int end_id);
	CDelaunayMesh					   createFrontSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov);
	CDelaunayMesh					   createBackSemiBlade(InfoPosMachineTool& _thisPt, CGeoVector3D _dirMov);
	// 直线扫掠（不存在自交，中间过程不要，传统方法处理）
	CDelaunayMesh					   createLine(InfoPosMachineToolBlock& _input_path);
	CDelaunayMesh					   createLines(InfoPosMachineToolBlock& _input_path);
	std::vector<CGeoPoint3D>           createSectionProfile(InfoPosMachineTool& _thisPt, CGeoVector3D _movDir);
};

