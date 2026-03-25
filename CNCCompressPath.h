#pragma once

class CNCCompressPath
{
public:
	CNCCompressPath() {}
	~CNCCompressPath(){}

public:
	InfoPosMachineToolBlock_Tool compressToolPath(InfoPosMachineToolBlock_Tool _oneToolPath);

	bool                         ifCutOff(InfoPosMachineToolBlock_Tool _oneToolPath, InfoPosMachineToolBlock _thisBlock, int _id, double _radiusTool);

	double                       curvature(InfoPosMachineTool _firstPoint, InfoPosMachineToolBlock _nextSegment);
};

