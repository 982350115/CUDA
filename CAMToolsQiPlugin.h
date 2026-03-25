#pragma once

//#include "vld.h"

#include "camtoolsqilib_global.h"

#include "PluginInterface.h"
#include "defines_typedef.h"
#include "defines_vtk.h"
#include <QThread>
#include "CAMToolsTreeModel.h"
#include "CTableView.h"
#include "CQScrollBar.h"
#include "defines_enum.h"

//#include "CAMToolsCuda.h"
//#include "CTriDexel.h"
//#include "repository_machineNode_S.h"
#include "CGeoSegment.h"

#include "..\CAMToolsCuda\CAMToolsCuda.h"

class SelectCellInteractorStyle;
class PropPickerInteractorStyle;

class QCAMToolsTreeWidget;

class CAMTOOLSQILIB_EXPORT CAMToolsQiPlugin : public QObject, PluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "CAMTools.PluginInterface/0.1" FILE "plugin_camQi.json")
		Q_INTERFACES(PluginInterface)

public:
	CAMToolsQiPlugin();
	virtual ~CAMToolsQiPlugin();

	static vtkRenderer*							renderer_ptr_;
	static CAMToolsQiPlugin*					camtools_plugin_ptr_;

	// VTK渲染
	vtkSmartPointer<vtkRenderWindowInteractor>	renderWindowInteractor = nullptr;
	vtkSmartPointer<SelectCellInteractorStyle>	select_cell_style_ = nullptr;
	vtkSmartPointer<PropPickerInteractorStyle>	select_prop_style_ = nullptr;
	vtkSmartPointer<vtkScalarBarActor>		  	scalarBar_ = nullptr;

	QMainWindow* GetMainWindow()
	{
		return mainWindow;
	}

	/*** Returns the name of the plugin	*/
	QString Name() const;

	/*** Does something cool */
	void PopulateMenus();
	virtual void InitDockWidgetLeft();
	virtual void InitDockWidgetRight();
	virtual void InitDockWidgetDown();
	virtual void OnExit();

	virtual void OnFileNew();
	virtual void OnFileOpen();
	virtual void OnFileSave();
	virtual void OnFileSaveAs();
	virtual void OnFileImport();
	virtual void OnSelectPoint();
	virtual void OnSelectFace();
	virtual void OnSelectEdge();

	virtual void OnInit() override;
	void		 setTreeViewModel();
	void         setSelectMode(select_mode _mode);
	void         initInteractor();
	template<typename T>
	T* get_current_tree_component();

	void         initActions();
	QMenu* fileMenu;
	QAction* newAct;
	QAction* inputMobile;

	// 下部的对话框
	//QSharedPointer<CTableView>  tableView;
	CTableView*                 tableView;
	QTabWidget*					tabWidget;
	CQScrollBar*                pageScroll;
	QWidget*					newWarningForm;

	QCAMToolsTreeWidget*		treeViewWidget = nullptr;
	QWidget*					newRobotForm;
	QWidget*					newMobileForm;

	// 加工路径
	QMenu* menuToolPath = nullptr;
	QAction* actToolPath3DCurve = nullptr;
	QAction* actToolPathSoles = nullptr;
	std::vector<QAction*>	actionsToolPath;

	// 工件
	QAction* actNewWorkpiece = nullptr;
	std::vector<QAction*>	actionsWorkpiece;

	// 工具
	QAction* actNewTools = nullptr;
	QAction* actNewTool = nullptr;
	QAction* actDeleteAll = nullptr;
	std::vector<QAction*>	actionsTool;

	// 坐标系
	QAction* actNewFrame = nullptr;
	std::vector<QAction*>	actionsFrame;
	QAction* actNewFrameForFather = nullptr;

	// 移动底座
	QAction* actNewMobile = nullptr;
	std::vector<QAction*>	actionsMobile;

	// 环境
	QAction* actNewCircum = nullptr;
	std::vector<QAction*>	actionsCircum;
	
	// 机器人
	QAction* actNewRobot = nullptr;
	std::vector<QAction*>	actionsRobot;

	// 机床部件
	bool  if_part_x_exist = false;
	bool  if_part_y_exist = false;
	bool  if_part_z_exist = false;
	bool  if_part_a_exist = false;
	bool  if_part_b_exist = false;
	bool  if_part_c_exist = false;
	bool  if_part_s_exist = false;
	QAction* actNewPart_Base = nullptr;
	QAction* actNewPart_X = nullptr;
	QAction* actNewPart_Y = nullptr;
	QAction* actNewPart_Z = nullptr;
	QAction* actNewPart_A = nullptr;
	QAction* actNewPart_B = nullptr;
	QAction* actNewPart_C = nullptr;
	QAction* actNewPart_S = nullptr;
	QAction* actNewPart_Fixture = nullptr;
	QAction* actNewPart_Handle  = nullptr;
	QAction* actNewPart_Handle_e = nullptr;
	QAction* actNewPart_Workpiece = nullptr;
	QAction* actNewPart_WorkpieceRaw = nullptr;

//public:
	//void creatSimuThread();
	//PTR_repository_machineTool_simu   simu_machine_ptr;
	//QThread my_thread;
	///////////////////////////////////////////////////////////////
	//                    主线程并行计算测试
	///////////////////////////////////////////////////////////////
	// 获取文件后缀
	std::string getFileExtension(const std::string& fileName);
	//std::vector<std::string> getAllFiles();

	vtkActor_ptr                 blank_actor;

	// 工件
	QString path_workpiece = "";

	// 刀具
	QString path_tool = "";

	// 轨迹
	QString path_trace = "";

	///////////////////////////////////////////////////////////////

public:
	CAMToolsTreeModel* tree_view_model;

signals:
	void sendStartSignal();
	void sendStopSignal();
	void sendUpdateDoneSignal();

public slots:
	void slotUpdateRender();
	void slotAddRender(vtkActor_ptr _vtkPtr);
	void slotDeleteRender(vtkActor_ptr _vtkPtr);
	void slotFileSet();
	void slotInputMobile();
	void slotRename();
	void slotNewRobot();
	void slotNewRobot_back(QString _robotName);
	void slotNewMobile();
	void slotNewMobile_back(QString _robotName);
	void slotNewFrame();
	void slotNewFrameForFather();
	void slotNewCircum();
	void slotInputHaptic();
	void slotCollisionDetection();
	void slotImportCircum();

	/////////////////////////////////////////////
	void slotImportPart();
	void slotImportGCode();

	void slotDelete();
	void slotDeleteFromFather();
	void slotSetColor();

	void slotNewPartBase();
	void slotNewPartX();
	void slotNewPartY();
	void slotNewPartZ();
	void slotNewPartA();
	void slotNewPartB();
	void slotNewPartC();
	void slotNewPartS();
	void slotNewFixture();
	
	void slotActivateTool();
	void slotNewHandle();
	void slotNewHandle_e();
	
	void slotCreateFixture();
	void slotCreateTool();
	void slotNewTool_Occ();
	void slotNewTool();
	void slotNewTool_back(QString _robotName);
	void slotNewTools();
	void slotDeleteAllTools();
	void slotRemoveTool();
	void slotRemoveHandle();
	void slotRemoveHandleE();
	void slotRemoveVTK(vtkActor_ptr _signal);

	void slotNewWorkpieceRaw();//带Raw的是原始的，也就是毛坯
	void slotNewWorkpiece();
	void slotNewWorkpiece_back(QString _robotName);

	void slotNewPath();
	void slotNewPointCloud();
	void slotActivePath();
	void slotInactivePath();
	void slotStartPath();
	void slotStopPath();
	void slotImportPathWorkpiece();
	void slotImportPathWorkblank();

	void slotPathShow2D();
	void slotPathShow3D();
	void slotPathShow3D_total();
	void slotPathShow3D_total2();
	void slotDoMachineGCode();
	void slotPauseMachineGCode();
	void slotStopMachineGCode();
	void slotOutputProject();
	void slotInputProject();
	void slotSetCoordRelation();
	void slotUpdataTree();
	void slotComparePointcloudAndMesh();
	void slotPointCloudDelaunay();
	void slotTranslate();

	void slotTestCudaMultiThread();
	void slotGetInfo(QString _info);

public:
	void testRenderBVH(cuda::GBVHNode* oneNode);
	void testRenderSegments(std::vector<CGeoSegment>& inOutSegs);
	double curvature(InfoPosMachineTool _firstPoint, InfoPosMachineToolBlock _nextSegment);
};
