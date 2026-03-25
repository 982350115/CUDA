#pragma once
#include "repository_machineNode.h"

#include "repository_handle.h"
#include "repository_handle_extension.h"
#include "repository_tool.h"
#include "InfoSetting.h"


class repository_machineNode_S_Buffer
{
public:
	repository_machineNode_S_Buffer();
	~repository_machineNode_S_Buffer();

	static std::shared_ptr<repository_machineNode_S_Buffer> get_instance();
	static std::shared_ptr<repository_machineNode_S_Buffer> uniqueInstance;

	void         initial();

	////////////////////////////////////////////////////////////////////
//                     显示相关
////////////////////////////////////////////////////////////////////
public:
	void		 setCurrentActorTool(vtkActor_ptr _actor);
	void		 setCurrentActorHandle(vtkActor_ptr _actor);
	void		 setCurrentActorHandleE(vtkActor_ptr _actor);

	vtkActor_ptr getCurrentActorTool();
	vtkActor_ptr getCurrentActorHandle();
	vtkActor_ptr getCurrentActorHandleE();

private:
	vtkActor_ptr current_actor_tool;
	vtkActor_ptr current_actor_handle;
	vtkActor_ptr current_actor_handleE;
};


class repository_machineNode_S : public repository_machineNode
{
	Q_OBJECT

public:
	repository_machineNode_S();
	virtual ~repository_machineNode_S();

	virtual void        set_Move(InfoPosMachineTool _infos);

	virtual QJsonObject output_Json();
	virtual void        init_by_Json(QJsonObject& rootObject);

public:
	void update_tool_sys(InfoSetting _info_toolSys);

	void fix_handle(InfoSetting _info_handle);
	void fix_handle_e(InfoSetting _info_handle_e);
	void fix_tool(InfoSetting _info_tool);

	void unload_handle();
	void unload_handle_e();
	void unload_tool();

	int testNumber(int _num) { return _num; }

protected:
	std::shared_ptr<repository_tool>				tool_;
	std::shared_ptr<repository_handle>				handle_;
	std::shared_ptr<repository_handle_extension>	handle_e_;

	std::string name_handle_now = " ";
	std::string name_handleE_now = " ";
	std::string name_tool_now = " ";

///////// 多线程相关
signals:
	void	signal_updataToolDone();
	void	signal_unloadTool();
	void	signal_unloadHandle();
	void	signal_unloadHandleE();

public:// 多线程轨迹仿真使用
	//std::shared_ptr<CTriDexel>			create_tool_dexel();
	std::shared_ptr<CTriDexel>				create_tool_dexel(InfoPosMachineToolBlock& _infos);
	std::vector<std::shared_ptr<CTriDexel>> create_tool_dexeles(InfoPosMachineToolBlock& _infos);
	void	unload_tool_sys_raw();
	void	update_tool_sys_raw(InfoSetting _info_toolSys);
	void	set_Move_by_clp(InfoPosMachineTool _infos);			// clp：cutter location point
	double	calcu_total_length();								// 刀具系统总长包括从刀柄零点到刀尖
	double  get_tool_length();                                  // 得到刀具长度
	double	regularZeroAndOne(double _val);                      
	double	m_total_length;										

};
typedef std::shared_ptr<repository_machineNode_S> PTR_repository_machineNodeS;


