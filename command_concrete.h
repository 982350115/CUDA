#pragma once

#include "command.h"

//#pragma region 命令模式：命令基类
class command_common : public QObject, public command
{
	Q_OBJECT

public:
	command_common() {}
	~command_common() {}

	QAction* actionDebug = nullptr;
	QAction* actionRename = nullptr;
	QAction* actionDelete = nullptr;
	QAction* actionInfo = nullptr;
	QAction* actionTranslate = nullptr;


	virtual void command_rename();
	void command_delete();
	void command_info();
	void command_translate();

	void add_render_hide(QMenu* p);

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：参考系
class command_frame : public command_common
{
	Q_OBJECT

public:
	command_frame(robot_component* _parant = nullptr)
	{
		parent_ = _parant;
	}
	~command_frame() {}

	QAction* actionFrameActivate = nullptr;
	QAction* actionFrameEdit = nullptr;
	QAction* actionFrameDelete = nullptr;
	QAction* actiontTargetCreate = nullptr;

	virtual void execute_context_menu() override;
	//virtual void execute_double_click() override;
};
#pragma endregion

//#pragma region 命令模式：工程仓储
class command_station : public command_common
{
	Q_OBJECT

public:
	command_station() {}
	~command_station() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机床仓储
class command_machine: public command_common
{
	Q_OBJECT

public:
	command_machine() {}
	~command_machine() {}

	QAction* actionStartMachining   = nullptr;
	QAction* actionStopMachining    = nullptr;
	QAction* actionPauseMachining   = nullptr;

	QAction* actionOutputProject    = nullptr;
	QAction* actionInputProject     = nullptr;

	QAction* actionSetCoordRelation = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;
};
#pragma endregion

//#pragma region 命令模式：机床仓储
class command_machine_node : public command_common
{
	Q_OBJECT

public:
	command_machine_node() {}
	~command_machine_node() {}

	QAction* actionMachinePartDelete = nullptr;
	QAction* actionMachinePartImport = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：刀具仓储
class command_handles : public command_common
{
	Q_OBJECT

public:
	command_handles() {}
	~command_handles() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：刀具仓储
class command_handle : public command_common
{
	Q_OBJECT

public:
	command_handle() {}
	~command_handle() {}

	QAction* actionActivatePart = nullptr;
	QAction* actionMachinePartDelete = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：刀具仓储
class command_handles_extension : public command_common
{
	Q_OBJECT

public:
	command_handles_extension() {}
	~command_handles_extension() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：刀具仓储
class command_handle_extension : public command_common
{
	Q_OBJECT

public:
	command_handle_extension() {}
	~command_handle_extension() {}

	QAction* actionActivatePart = nullptr;
	QAction* actionMachinePartDelete = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：刀具仓储
class command_tools : public command_common
{
	Q_OBJECT

public:
	command_tools() {}
	~command_tools() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：工具
class command_tool : public command_common
{
	Q_OBJECT

public:
	command_tool() {}
	~command_tool() {}

	QAction* actionActivatePart = nullptr;
	QAction* actionToolDelete = nullptr;
	QAction* actionToolRender = nullptr;
	QAction* actionToolHide = nullptr;
	QAction* actionToolSave = nullptr;
	QAction* actionToolCreate = nullptr;
	QAction* actionToolImport = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;
};
#pragma endregion

//#pragma region 命令模式：轨迹仓储
class command_paths : public command_common
{
	Q_OBJECT

public:
	command_paths() {}
	~command_paths() {}

	QAction* actionGCodeImport = nullptr;
	//QAction* actionGCodeDelete = nullptr;
	
	virtual void execute_context_menu() override;
};
#pragma endregion

//#pragma region 命令模式：轨迹仓储
class command_path : public command_common
{
	Q_OBJECT

public:
	command_path() {}
	~command_path() {}

	QAction* actionGCodeActive   = nullptr;
	QAction* actionGCodeInactive = nullptr;
	QAction* actionGCodeStart    = nullptr;
	QAction* actionGCodePause    = nullptr;
	QAction* actionGCodeStop     = nullptr;

	QAction* actionImportWorkpiece = nullptr;
	QAction* actionImportWorkblank = nullptr;

	QAction* actionGCodeDelete   = nullptr;

	QAction* actionGCodeStart2 = nullptr;  //并行计算加工测试

	virtual void execute_context_menu() override;
};
#pragma endregion

//#pragma region 命令模式：轨迹仓储
class command_path_tool : public command_common
{
	Q_OBJECT

public:
	command_path_tool() {}
	~command_path_tool() {}

	QAction* actionShow = nullptr;

	virtual void execute_context_menu() override;
};
#pragma endregion


//#pragma region 命令模式：夹具
class command_fixtures : public command_common
{
	Q_OBJECT
public:
	command_fixtures() {}
	~command_fixtures() {}

	virtual void execute_context_menu() override;
};
#pragma endregion

class command_fixture : public command_common
{
	Q_OBJECT
public:
	command_fixture() {}
	~command_fixture() {}

	QAction* actionActivatePart = nullptr;
	QAction* actionFixtureDelete = nullptr;
	QAction* actionFixtureCreate = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;
};
#pragma endregion

//#pragma region 命令模式：工件
class command_workpiece : public command_common
{
	Q_OBJECT

public:
	command_workpiece() {}
	~command_workpiece() {}

	QAction* actionWorkpieceTransform = nullptr;
	QAction* actionWorkpieceDelete = nullptr;
	QAction* actionWorkpieceSave = nullptr;
	QAction* actionFrameCreate = nullptr;
	QAction* actionImportMesh = nullptr;

	virtual void execute_context_menu() override;


};
#pragma endregion

//#pragma region 命令模式：点云仓储
class command_point_cloud_repository : public command_common
{
	Q_OBJECT

public:
	command_point_cloud_repository() {}
	~command_point_cloud_repository(){}

	QAction* actionCloudNew   = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：点云
class command_point_cloud : public command_common
{
	Q_OBJECT

public:
	command_point_cloud(){}
	~command_point_cloud(){}

	QAction* actionCloudTransform = nullptr;
	QAction* actionCloudDelete = nullptr;
	QAction* actionCloudSave = nullptr;
	QAction* actionCloudRead = nullptr;
	QAction* actionResultCompare = nullptr;
	QAction* actionPointCloudDelaunay = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：工件
class command_memory : public command_common
{
	Q_OBJECT

public:
	command_memory() {}
	~command_memory() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

#include "CFormData.h"

//#pragma region 命令模式：工件
class command_memory_D : public command_common
{
	Q_OBJECT

public:
	command_memory_D() {}
	~command_memory_D() {}

	PTR_FormDataController demon_tool_ptr;

	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：工件
class command_memory_H : public command_common
{
	Q_OBJECT

public:
	command_memory_H() {}
	~command_memory_H() {}

	PTR_FormDataController demon_tool_ptr;

	virtual void execute_double_click() override;

};
#pragma endregion

#include "CFormGCoord.h"
//#pragma region 命令模式：工件
class command_memory_G : public command_common
{
	Q_OBJECT

public:
	command_memory_G() {}
	~command_memory_G() {}

	PTR_FormGCoordController demon_tool_ptr;

	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：stl零件仓储
class command_stlPart : public command_common
{
	Q_OBJECT

public:
	command_stlPart() {}
	~command_stlPart() {}

	QAction* actionSetPartColor = nullptr;
	QAction* actionSTLPartDelete = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人
class command_robot : public command_common
{
	Q_OBJECT
public:
	command_robot() {}
	~command_robot() {}

	QAction* actionPendant = nullptr;
	QAction* actionRobotDelete = nullptr;
	QAction* actionRobotHaptic = nullptr;
	QAction* actionRobotCollision = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;

};
#pragma endregion

//#pragma region 命令模式：工具
class command_mobile : public command_common
{
	Q_OBJECT

public:
	command_mobile() {}
	~command_mobile() {}

	QAction* actionToolTransform = nullptr;
	QAction* actionMobileDelete = nullptr;
	QAction* actionMobileHide = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_double_click() override;
};
#pragma endregion

//#pragma region 命令模式：工具仓储
class command_model_repository_tool : public QObject, public command
{
	Q_OBJECT

public:
	command_model_repository_tool() {}
	~command_model_repository_tool() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：工件仓储
class command_model_repository_workpiece : public command_common
{
	Q_OBJECT

public:
	command_model_repository_workpiece() {}
	~command_model_repository_workpiece() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人环境
class command_environment : public command_common
{
	Q_OBJECT

public:
	command_environment() {}
	~command_environment() {}

	QAction* actionImportCircum = nullptr;

	QAction* actionToolTransform = nullptr;
	QAction* actionToolDelete = nullptr;
	QAction* actionToolRender = nullptr;
	QAction* actionToolHide = nullptr;
	QAction* actionToolSave = nullptr;
	QAction* actionToolFrameCreate = nullptr;
	QAction* actionToolAssignRobot = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion


//#pragma region 命令模式：加工路径
class command_tool_path_generator : public command_common
{
	Q_OBJECT

public:
	command_tool_path_generator(robot_component* _parant)
	{
		parent_ = _parant;
	}
	~command_tool_path_generator() {}

	QAction* actionEditToolPathGenerator = nullptr;
	QAction* actionEditToolPathMove = nullptr;
	QAction* actionEditToolPathRender = nullptr;
	QAction* actionEditToolPathHide = nullptr;
	QAction* actionEditToolPathDelete = nullptr;
	QAction* actionSetToolTypeTrue = nullptr;
	QAction* actionSetToolTypeFalse = nullptr;
	QAction* actionExpand = nullptr;
	QAction* actionCollapse = nullptr;
	QAction* actionSwitchRenderOffset = nullptr;
	QAction* actionExport = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：加工路径仓储
class command_tool_path_repository : public QObject, public command
{
	Q_OBJECT

public:
	command_tool_path_repository() {}
	~command_tool_path_repository() {}

	QAction* actionInsertProgram = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：加工程序
class command_tool_path_program : public command_common
{
	Q_OBJECT

public:
	command_tool_path_program(robot_component* _parant)
	{
		parent_ = _parant;
	}
	~command_tool_path_program() {}

	QAction* actionRun = nullptr;
	QAction* actionInsertMoveLine = nullptr;
	QAction* actionInsertMoveJoint = nullptr;
	QAction* actionInsertToolPath = nullptr;
	QAction* actionSelectPostProcessor = nullptr;
	QAction* actionEditPostProcessor = nullptr;
	QAction* actionGenerateCode = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人运动指令
class command_robot_move : public QObject, public command
{
	Q_OBJECT

public:
	command_robot_move() {}
	~command_robot_move() {}

	QAction* actionRobotMoveDelete = nullptr;
	QAction* actionTargetEdit = nullptr;
	QAction* actionMoveUp = nullptr;
	QAction* actionMoveDown = nullptr;

	virtual void add_target_menu() = 0;
	virtual void edit_target_menu() = 0;
	virtual void add_tool_frame_menu() {}

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人运动指令——关节坐标
class command_robot_move_joint : public command_robot_move
{
	using base_class = command_robot_move;
	Q_OBJECT

public:
	command_robot_move_joint() {}
	~command_robot_move_joint() {}

	virtual void add_target_menu() override;
	virtual void edit_target_menu() override;
	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人运动指令——直角坐标
class command_robot_move_line : public command_robot_move
{
	using base_class = command_robot_move;
	Q_OBJECT

public:
	command_robot_move_line(robot_component* _parant)
	{
		parent_ = _parant;
	}
	~command_robot_move_line() {}

	virtual void edit_target_menu() override;
	virtual void add_target_menu() override;
	virtual void add_tool_frame_menu();
	virtual void execute_context_menu() override;

};
#pragma endregion

class command_robot_base : public command_common
{
	Q_OBJECT
public:
	command_robot_base() {}
	~command_robot_base() {}

	QAction* actionInsertRobot = nullptr;
	QAction* robotAction = nullptr;
	// ABB
	QAction* actionInsertRobotABB4400 = nullptr;
	QAction* actionInsertRobotABB4600 = nullptr;
	// FANUC
	QAction* actionInsertRobotFanuc = nullptr;
	QAction* actionInsertRobotFanuc_20iD = nullptr;
	QAction* actionInsertRobotFanuc_20iA = nullptr;
	// KUKA
	QAction* actionInsertRobotKUKA = nullptr;
	QAction* actionInsertRobotKUKA_KR22 = nullptr;
	QAction* actionInsertRobotKUKA_KR70 = nullptr;

	QAction* actionInsertRobotKUKA_KL4000 = nullptr;
	QAction* actionInsertRobot_GUDEL_FP_6 = nullptr;

	void insert_robot();
	void insert_robot_linear_rail();

	virtual void execute_context_menu() override;

};

//#pragma region 命令模式：机器人仓储
class command_robot_repository : public command_robot_base
{
	Q_OBJECT
public:
	command_robot_repository() {}
	~command_robot_repository() {}


	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人线性导轨
class command_robot_linear_rail : public command_robot_base
{
	Q_OBJECT
public:
	command_robot_linear_rail() {}
	~command_robot_linear_rail() {}

	QAction* actionInsertWorkpiece = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人目标位置组合（关节）
class command_robot_target_joint_composite : public command_common
{
	Q_OBJECT

public:
	command_robot_target_joint_composite() {}
	~command_robot_target_joint_composite() {}

	QAction* actionInsertRobotTargetJoint = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人法兰盘组合
class command_robot_frange_composite : public command_common
{
	Q_OBJECT

public:
	command_robot_frange_composite() {}
	~command_robot_frange_composite() {}

	QAction* actionInsertFrame = nullptr;
	QAction* actionInsertTool = nullptr;
	QAction* actionInsertWorkpiece = nullptr;

	virtual void execute_context_menu() override;

};

class command_robot_frange_composite_linear_rail : public command_robot_base
{
	Q_OBJECT

public:
	command_robot_frange_composite_linear_rail() {}
	~command_robot_frange_composite_linear_rail() {}

	QAction* actionInsertFrame = nullptr;
	QAction* actionInsertTool = nullptr;
	QAction* actionInsertWorkpiece = nullptr;

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：机器人底座组合
class command_robot_robroot_composite : public command_common
{
	Q_OBJECT

public:
	command_robot_robroot_composite() {}
	~command_robot_robroot_composite() {}

	QAction* actionInsertFrame = nullptr;
	QAction* actionInsertTool = nullptr;
	QAction* actionInsertWorkpiece = nullptr;

	virtual void execute_context_menu() override;

};

class command_robot_robroot_composite_linear_rail : public command_robot_base
{
	Q_OBJECT

public:
	command_robot_robroot_composite_linear_rail() {}
	~command_robot_robroot_composite_linear_rail() {}

	QAction* actionInsertFrame = nullptr;
	QAction* actionInsertTool = nullptr;
	QAction* actionInsertWorkpiece = nullptr;
	QAction* actionInsertPointCloud = nullptr;
	QAction* actionInsertTriangleMesh = nullptr;

	virtual void execute_context_menu() override;

};

#pragma endregion


//#pragma region 命令模式：机器人目标位置——基类
class command_robot_target : public QObject, public command
{
	Q_OBJECT

public:
	command_robot_target()
	{
	}
	command_robot_target(robot_component* _parent)
	{
		parent_ = _parent;
	}
	~command_robot_target() {}

	QAction* actiontTargetEdit = nullptr;
	QAction* actionTargetDelete = nullptr;

	virtual void execute_context_menu() override;
	virtual void execute_mouse_press() override;

};
#pragma endregion

//#pragma region 命令模式：机器人目标位置——直角坐标
class command_robot_target_tcp : public command_robot_target
{
	using base_class = command_robot_target;
	Q_OBJECT

public:
	command_robot_target_tcp(robot_component* _parent)
	{
		parent_ = _parent;
	}
	~command_robot_target_tcp() {}

	virtual void execute_context_menu() override;
	virtual void execute_mouse_press() override;

};
#pragma endregion

//#pragma region 命令模式：机器人目标位置——关节坐标
class command_robot_target_joint : public command_robot_target
{
	using base_class = command_robot_target;
	Q_OBJECT

public:
	command_robot_target_joint(robot_component* _parent)
	{
		parent_ = _parent;
	}
	~command_robot_target_joint() {}

	virtual void execute_context_menu() override;
	virtual void execute_mouse_press() override;

};
#pragma endregion

//#pragma region 命令模式：三角网格
class command_triangle_mesh : public command_common
{
	Q_OBJECT

public:
	command_triangle_mesh();
	~command_triangle_mesh();

	virtual void execute_context_menu() override;

};
#pragma endregion

//#pragma region 命令模式：三角网格仓储
class command_triangle_mesh_repository : public command_common
{
	Q_OBJECT

public:
	command_triangle_mesh_repository();
	~command_triangle_mesh_repository();

	virtual void execute_context_menu() override;

};
#pragma endregion
