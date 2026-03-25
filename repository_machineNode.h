#pragma once
#include "repository.h"
#include "robot_module.h"
#include "defines_typedef.h"
#include "BufferWarning.h"
#include "CFormInterfaceBase.h"
#include "CGeoPoint3D.h"
#include "CRobotMatrix.h"
#include "CStringTranslator.h"
#include "InfoSetting.h"

class repository_machineNode;
typedef std::shared_ptr<repository_machineNode> PTR_repository_machineNode;

class CAMTOOLSQILIB_EXPORT repository_machineNode :  public repository
{
	Q_OBJECT
public:
	repository_machineNode();
	virtual ~repository_machineNode();

	virtual void					import_stl_model(QString _pathString);
	virtual vtkActor_ptr			import_stl_model_without_refresh(QString _pathString);
	void							unload_stl_model();
	void							unload_stl_model_raw();// 多线程，只去掉stl模型
	
	virtual void					set_Move(InfoPosMachineTool _infos) {};

	virtual void					set_InitialState(InfoSetting _sets);
	virtual void					set_InitialName(InfoSetting _sets);
	// 取参数
	virtual double					get_initial_postion() { return m_initial_pos; }
	virtual double					get_current_postion() { return m_current_pos; }
	virtual double					get_limit_pos() { return m_limit_pos; }
	virtual double					get_limit_neg() { return m_limit_neg; }

	// 显示示教器
	virtual void					showDemonstrator();
	virtual void					setDemonstrator(PTR_FormInterfaceBase _demon_controller);
	PTR_FormInterfaceBase			demon_tool_ptr;

	// 类型判断
	bool							ifTreeHasABCAxis();
	bool							ifTreeHasAxis_A();
	bool							ifTreeHasAxis_B();
	bool							ifTreeHasAxis_C();
	int								num_subNodes();
	PTR_repository_machineNode		getSubNode(int _id);                 // 和数组类似，取第一个nodepart用索引id=0
	std::vector<std::string>		getABCAxis();
	PTR_repository_machineNode		getTreeFirstRotAxis();
	PTR_repository_machineNode		getTreeSecondRotAxis();
	bool							getTreeSecondRotAxis(PTR_repository_machineNode& secPart_);
	PTR_repository_machineNode		getTreeEndNode();
	PTR_repository_machineNode		getTreeTableEndNode();
	CGeoPoint3D						getTreeFirstVec();
	CGeoPoint3D						getTreeSecondVec();
	CGeoPoint3D						getTreeEndVec();
	CGeoPoint3D						getTreeTableEndVec();
	std::vector<robot_module_ptr>   getSubParts();

	// 序列化
	virtual QJsonObject				output_Json();
	virtual void					init_by_Json(QJsonObject& rootObject);
	PTR_repository_machineNode		create_node(QString _name);

protected:
	void							update_stl_model_without_refresh(CRobotMatrix _currentM);
	void							update_stl_model(CRobotMatrix _currentM);
	void							init_tree_nodes();

	// 设置的初始矩阵是当前与模型对应的状态，案例应该是零状态，但是模型往往不是零状态，有的轴可能已经在某个位置上了，那就说明真正的零-初始状态应该是设置的初始状态，向着初始位置的反方向逆向运动回去
	virtual CRobotMatrix			getInitialOffset() { CRobotMatrix res; return res; };

	CStringTranslator				trans_tool;
protected:
	VTK_Coord						frame_simu;

	CRobotMatrix					m_zero_matrix;
	CRobotMatrix					m_initial_matrix;
	CRobotMatrix					m_current_matrix;
	double							m_initial_pos = 0;// 初始值，不一定是零，仿真运动是m_current_pos作为绝对位置，相对于m_initial_pos的运动
	double							m_current_pos = 0;
	double							m_limit_pos = 10000;
	double							m_limit_neg = -10000;

	QColor							part_color;

};



