#pragma once
#include "repository.h"
#include "CGElement.h"

class CAMTOOLSQILIB_EXPORT repository_path_tool : public repository
{
public:
	repository_path_tool();
	virtual ~repository_path_tool();

	void						setToolPath(const std::vector<PTR_GElement>& _pathElements);
	int							num();
	PTR_GElement				getElement(int _id);
	std::vector<PTR_GElement>	getAllElement();

	// 轨迹是按照刀具划分的，这个轨迹对应的刀具
	int                         getToolID() { return tool_id; }
	void                        setToolID(int _id) { tool_id = _id; }

	// 刀具半径补偿
	double						getToolRadius();
	void						compensateRadius();
	std::vector<GElement_Block> getAllElement_afterRadiusCompensation();

	// 刀具长度补偿
	void						compensateLength();
	std::vector<GElement_Block> getAllElement_afterLengthCompensation();

	//void                      extract_path(std::vector<InfoPosMachineTool>& _path_);
	void						extract_path(std::vector<InfoPosMachineToolBlock>& _path_);

private:
	int  tool_id;
	std::vector<PTR_GElement>   path_of_one_tool;

	std::vector<GElement_Block> path_after_radius_compensation;
	
private:
	double radius_ = 0.5;
};

typedef std::shared_ptr<repository_path_tool> PTR_repository_path_tool;

