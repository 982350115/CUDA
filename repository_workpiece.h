#pragma once
#include "repository_machineNode.h"
#include "robot_module.h"
#include "CFCLObject.h"
#include "CTriDexel.h"
#include "VTK_Lines.h"
#include "InfoSetting.h"

class CAMTOOLSQILIB_EXPORT repository_workpiece : public repository_machineNode
{
public:
	repository_workpiece();
	virtual ~repository_workpiece();

	void import_stl_model(QString _path);
	std::shared_ptr<CTriDexel> getDexel();

// 工件坐标变换采用
	virtual void set_Move(InfoPosMachineTool _infos);    // 跟随运动，对于工件来说不需要InfoPosMachineTool，但是统一继承父类
	virtual void set_InitialState(InfoSetting _sets);

public:
	std::string get_path() { return _stl_path; }
	InfoSetting get_info() { return _sets_part; }

private:
	std::string _stl_path;
	InfoSetting _sets_part;

// 机床仿真使用
public:
	void							set_wp_frame(CRobotMatrix& _wp_frame);					 // 设置G54等工件坐标系
	CRobotMatrix					get_wp_frame();
	CRobotMatrix					get_wp_frame_in_global();

	void							set_wp_path(std::vector<InfoPosMachineToolBlock_Tool>& _wp_path);  // 设置当前轨迹
	std::vector<InfoPosMachineTool> get_wp_path();

	VTK_Lines                       polyline_vtk; // 轨迹的显示类
	vtkSmartPointer<vtkActor>       path_actor;

public: 
	CRobotMatrix local_wp_frame;					     // 当前工件坐标系
	CRobotMatrix current_wp_frame_in_global;			 // 当前机床坐标下的工件坐标系

	std::vector<InfoPosMachineTool> path_wp_frame;       // 当前工件坐标系

// 加工仿真使用
public: 
	std::shared_ptr<CFCLObject> workpice_mesh;

	vtkSmartPointer<vtkActor> workpiece_actor;

	std::shared_ptr<CTriDexel> dexel_model_p;
};

typedef std::shared_ptr<repository_workpiece> PTR_repository_workpiece;

