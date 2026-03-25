#pragma once
#include "defines_enum.h"
#include "repository.h"
#include "CFormDemonMachineTool.h"
#include "CFormInterfaceBase.h"
#include "repository_machineNode.h"
#include "CMachineToolKine_Interface.h"
#include "defines_qt.h"
#include "defines_typedef.h"
#include "repository_machineTool_simuThread.h"
#include "CFCLCollisionDetection.h"

class CAMTOOLSQILIB_EXPORT repository_machineTool :  public repository
{
	Q_OBJECT

public:
	repository_machineTool();
	virtual ~repository_machineTool();

	std::vector<PTR_robot_component>  collectAllEntities();
	bool							  hasEntity(std::string _name);
	bool							  getEntity_X(PTR_repository_machineNode& part_X_);
	bool							  getEntity_Y(PTR_repository_machineNode& part_Y_);
	bool							  getEntity_Z(PTR_repository_machineNode& part_Z_);
	bool							  getEntity_A(PTR_repository_machineNode& part_A_);
	bool							  getEntity_B(PTR_repository_machineNode& part_B_);
	bool							  getEntity_C(PTR_repository_machineNode& part_C_);

	std::vector<robot_module_ptr>     getModules_down();
	std::vector<robot_module_ptr>     getModules_handle();
	std::vector<robot_module_ptr>     getModule_tool();

	void							  tree_sendMoveInfos(InfoPosMachineTool _infos);

	//////////////////////////////////////////////////////////////////运动学
	bool                              if_load_machine();

	machine_type                      machineType();
	machine_mode                      machineMode(machine_type _type);

	machine_mode                      machineMode_Hybrid();
	machine_mode                      machineMode_Spindle();
	machine_mode                      machineMode_Table();

	machineStructParas                collectPara_Hybrid();
	machineStructParas                collectPara_Spindle();
	machineStructParas                collectPara_Table();

	machineStructParas                kine_structPara;

	// 运动学接口指针
	PTR_CMachineToolKine              kine_tool_ptr;

	void                              setKinematicTool();
	//////////////////////////////////////////////////////////////////运动仿真
	void                              set_simulate_path(std::vector<InfoPosMachineToolBlock_Tool>& _inputPath);
	void                              set_simulate_path_5Axis(std::vector<InfoPosMachineToolBlock_Tool>& _inputPath);
	void                              set_simulate_path_3Axis(std::vector<InfoPosMachineToolBlock_Tool>& _inputPath);
	void                              simulate_prepare_5Axis();
	void                              simulate_prepare_3Axis();
	bool                              if_can_simulate();
	void                              simulate_Start();
	void                              simulate_Stop();
	void                              simulate_Pause();
	void                              simulate_GoOn();
	void                              createSimuThread(QJsonObject _rootObj);
	void                              update();
	//void                              simulate_inThread();
	bool                              if_simu_inThread = true;

	//////////////////////////////////////////////////////////////////干涉碰撞
	CFCLCollisionDetection            collide_tool;
	void                              createCollisionScene();

	//////////////////////////////////////////////////////////////////换刀
public:
	void                              changeTool(int _toolID);
	void                              changeTool_and_goOn(int _toolID);
	bool							  if_toolChanging = false;

public slots:
	void                              simulate_inThread();
	void                              slotOnTimerOut();
	void                              slotToolChangeDone();
	void                              stop_simulate_inThread();
	void                              slotSetMachineCoord(CRobotParaEuler _euler);
	void                              slot_simulate_onePoint(int _line_id);

private:
	std::vector<InfoPosMachineToolBlock_Tool>   path_to_activate;				//需要仿真的轨迹——刚激活送过来的
	std::vector<InfoPosMachineToolBlock_Tool>   path_to_simu;					//需要仿真的轨迹——逆解后
	std::shared_ptr<QTimer>           simu_timer_ptr;							//仿真定时器
	int                               simu_timer_period = 5;
	int                               simu_path_counter = 0;					//记录仿真到轨迹哪个位置的计数器
	int                               simu_block_counter = 0;					//记录仿真到轨迹哪个G代码模块的计数器
	int                               simu_point_counter = 0;					//记录仿真到轨迹哪个位置的计数器
	double                            simu_block_length = 3.0;					//很多情况下微小线段G代码一个一个仿真很慢，所以可以按照长度，累计达到这个值就更新显示一下
	double							  cutting_length = 0;						// 累计加工长度
	InfoPosMachineTool				  last_pt;
	PTR_repository_machineTool_simu   simu_machine_ptr;
	//QThread                           my_thread;
	//////////////////////////////////////////////////////////////////机床坐标变换
public:
	CRobotParaEuler                   get_M_model_to_machine();
private:
	CRobotParaEuler                   E_modelCoord_to_machineCoord;				// 导入时候模型坐标相对于机床坐标
	CRobotMatrix                      T_model_to_machine;						// 模型坐标相对于机床坐标的变换

	//////////////////////////////////////////////////////////////////工程输出
public:
	void                              projectOutput();
	void                              projectInput();
	//////////////////////////////////////////////////////////////////示教
	// 显示示教器
	virtual void					  showDemonstrator();
	virtual void					  setDemonstrator(PTR_FormInterfaceBase _demon_controller);

	// 示教器工具指针
	PTR_FormInterfaceBase             demon_tool_ptr;

signals:
	void signal_updataTree();
	void sendUpdateSignal();
	void sendStartSignal();
};

