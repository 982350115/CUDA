#pragma once
#include "repository_machineNode.h"

#include "repository_fixture.h"
#include "repository_workpiece.h"
#include "repository_frame.h"
#include "InfoSetting.h"

class repository_machineNode_W : public repository_machineNode
{
public:
	repository_machineNode_W();
	virtual ~repository_machineNode_W();

	virtual void set_Move(InfoPosMachineTool _infos);

	virtual QJsonObject output_Json();
	virtual void        init_by_Json(QJsonObject& rootObject);

public:
	void fix_fixture(InfoSetting _infos);
	void fix_workpiece(InfoSetting _infos);
	void fix_path(std::vector<InfoPosMachineToolBlock_Tool>& _wp_path);  // 设置当前轨迹
	void update_fixture(CRobotMatrix _infos);

	//void fix_fixture(InfoSetting _info_handle);
	//void fix_frame(InfoSetting _info_tool);
	//void fix_frame(CRobotMatrix _info_m);


	//std::shared_ptr<repository_frame>	    get_frame();
	std::shared_ptr<repository_workpiece>	get_workpiece();
	std::shared_ptr<repository_fixture>		get_fixture();
	//CRobotMatrix                          get_local_matrix(int _id_M);

	//void initial_frames();

protected:
	//std::shared_ptr<repository_frame>		coordFrame_;
	std::shared_ptr<repository_workpiece>	workpiece_;
	std::shared_ptr<repository_fixture>		fixture_;

	// 内部坐标系计算
	CRobotMatrix                            get_frame_fixture_in_W();
	CRobotMatrix                            get_frame_defPart_in_W();
	CRobotMatrix                            get_frame_M_in_W();

	std::vector<InfoPosMachineTool>			path_wp_frame;       // 当前工件坐标系
	VTK_Lines								polyline_vtk;			// 轨迹的显示类
	vtkSmartPointer<vtkActor>				polyline_actor;

};
typedef std::shared_ptr<repository_machineNode_W> PTR_repository_machineNodeW;


