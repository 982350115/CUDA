#include "stdafx.h"
#include "defines_icon.h"
#include "defines_qt.h"
#include "defines_enum.h"
#include "vld.h"
#include "CAMToolsQiPlugin.h"

#include <QDateTime>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QWidget>
#include <QColor>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include "CAMToolsDispatcher.h"
#include "CAMToolsTreeModel.h"
#include "visitor_concrete.h"
#include "robot_component.h"
#include "QCAMToolsTreeWidget.h"
#include "QtWidgetsPrintView2D.h"

#include "CDexel.h"
#include "CDexel_2D.h"
#include "CStringTranslator.h"
#include "repository_machineTool.h"
#include "repository_machineNode_X.h"
#include "repository_machineNode_Y.h"
#include "repository_machineNode_Z.h"
#include "repository_machineNode_A.h"
#include "repository_machineNode_B.h"
#include "repository_machineNode_C.h"
#include "repository_machineNode_S.h"
#include "repository_machineNode_W.h"
#include "repository_machineNode_Base.h"
#include "repository_fixture.h"
#include "repository_paths.h"
#include "repository_path.h"
#include "repository_frame.h"
#include "repository_station.h"
#include "repository_mobile.h"
#include "repository_robot.h"
#include "repository_circum.h"
#include "repository_workpiece.h"
#include "repository_tool.h"
#include "repository_tools.h"
#include "repository_path_tool.h"
#include "repository_Handle.h"
#include "repository_pointcloud.h"

#include "CFormNewRobot.h"
#include "CFormNewMobile.h"
#include "CFormRename.h"
#include "CFormHaptic.h"
#include "CFormSetHandle.h"
#include "CFormSetMobile.h"
#include "CFormObstacleSet.h"
#include "CFormSetTool.h"
#include "CFormSetFix.h"
#include "CFormShowWarning.h"
#include "CFormSetMachineCoord.h"

#include "CStringTranslator.h"
#include "CCsvTranslator_tool.h"
#include "CDlgFileSet.h"

#include <thread>   
#include "BufferSetting.h"

#include "SimpleDelaunay.hpp"
#include "CFCLObject.h"
#include "CFCLCollisionDetection.h"

#include "BufferData.h"

#include "CGeoMesh.h"
#include "CBVHNode.h"

////// CGAL
//#include <CGAL/Installation/internal/disable_deprecation_warnings_and_errors.h>
//#include <CGAL/Surface_mesh_default_triangulation_3.h>
//#include <CGAL/Complex_2_in_triangulation_3.h>
//#include <CGAL/make_surface_mesh.h>
//#include <CGAL/Implicit_surface_3.h>
//#include <CGAL/IO/facets_in_complex_2_to_triangle_mesh.h>
//#include <CGAL/Surface_mesh.h>
//
//#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
//#include <CGAL/Polyhedron_3.h>
//#include <CGAL/poisson_surface_reconstruction.h>
//#include <CGAL/IO/read_points.h>
//#include <vector>
//#include <fstream>
//// Types
//typedef CGAL::Exact_predicates_inexact_constructions_kernel Kernel;
//typedef Kernel::Point_3 Point;
//typedef Kernel::Vector_3 Vector;
//typedef std::pair<Point, Vector> Pwn;
//typedef CGAL::Polyhedron_3<Kernel> Polyhedron;
//
//#include <CGAL/Installation/internal/disable_deprecation_warnings_and_errors.h>
//#include <CGAL/Surface_mesh_default_triangulation_3.h>
//#include <CGAL/Complex_2_in_triangulation_3.h>
//#include <CGAL/make_surface_mesh.h>
//#include <CGAL/Implicit_surface_3.h>
//#include <CGAL/IO/facets_in_complex_2_to_triangle_mesh.h>
//#include <CGAL/Surface_mesh.h>
//#include <fstream>
//// default triangulation for Surface_mesher
//typedef CGAL::Surface_mesh_default_triangulation_3 Tr;
//// c2t3
//typedef CGAL::Complex_2_in_triangulation_3<Tr> C2t3;
//typedef Tr::Geom_traits GT;
//typedef GT::Sphere_3 Sphere_3;
//typedef GT::Point_3 Point_3;
//typedef GT::FT FT;
//typedef FT(*Function)(Point_3);
//typedef CGAL::Implicit_surface_3<GT, Function> Surface_3;
//typedef CGAL::Surface_mesh<Point_3> Surface_mesh;
//
//
//#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
//#include <CGAL/Polygon_mesh_processing/clip.h>
//#include <CGAL/Surface_mesh.h>
//#include <CGAL/Polyhedron_3.h>
//#include <CGAL/Polygon_mesh_processing/transform.h>
//#include <CGAL/Polygon_mesh_processing/IO/polygon_mesh_io.h>
//#include <CGAL/boost/graph/Face_filtered_graph.h>
//#include <CGAL/Polygon_mesh_processing/fair.h>
//#include <CGAL/Polygon_mesh_processing/intersection.h>
//#include <boost/property_map/property_map.hpp>
//#include <CGAL/convex_hull_2.h>
//
//typedef CGAL::Exact_predicates_inexact_constructions_kernel K;
//typedef CGAL::Surface_mesh<K::Point_3> Surface_mesh;
//typedef CGAL::Polyhedron_3<K> Polyhedron;
//typedef Surface_mesh::Vertex_index vertex_descriptor;
//typedef Surface_mesh::Face_index face_descriptor;


//标准文件
#include <iostream>
#include <fstream>

//boost
#include <boost/lexical_cast.hpp>

////CGAL临时移除
//typedef CGAL::Surface_mesh<K::Point_3> Triangle_mesh;
//typedef boost::graph_traits<Triangle_mesh> Graph_traits;
//typedef Graph_traits::vertex_iterator vertex_iterator;
//typedef Graph_traits::face_iterator face_iterator;
//typedef K::Point_3 KPoint_3;        //点
//
//namespace VSA = CGAL::Surface_mesh_approximation;
//namespace PMP = CGAL::Polygon_mesh_processing;


#include "CGAL_model_STL.h"  //CGAL临时移除

#include "..\CAMToolsCuda\CAMToolsCuda.h"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 选择曲面和曲线的交互器
class SelectCellInteractorStyle : public vtkInteractorStyleTrackballCamera
{
public:
	static SelectCellInteractorStyle* New();

	SelectCellInteractorStyle()
	{
	}
	~SelectCellInteractorStyle()
	{
		//	LastPickedProperty->Delete();
		//	actor_edge_map_ = nullptr;
	}

	virtual void OnLeftButtonDown()
	{
		// 进入选择模式
		// Get the location of the click (in window coordinates)
		int* clickPos = this->GetInteractor()->GetEventPosition();

		if (select_mode_ == select_mode_face)
		{
			//select_face(clickPos);
		}
		else if (select_mode_ == select_mode_edge)
		{
			//select_edge(clickPos);
		}
		else if (select_mode_ == select_mode_point)
		{
			select_point(clickPos);
		}
		vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
	}

	//void select_edge(int* clickPos);
	//void select_face(int* clickPos);
	void select_point(int* clickPos);
	void HighlightActor();
	void UnHighlightActor();

	//void SetMap(std::map<vtkActor*, lcg_edge_ptr>* _ptr)
	//{
	//	actor_edge_map_ = _ptr;
	//}

	void Exit()
	{
		GetInteractor()->ExitCallback();
	}

	void set_select_mode(select_mode _mode)
	{
		select_mode_ = _mode;
	}

	select_mode							select_mode_ = select_mode_point;
	vtkActor* LastPickedActor = nullptr;
	vtkProperty* LastPickedProperty = vtkProperty::New();
	std::vector<vtkActor*>				selected_edge_actors;
	//std::map<vtkActor*, lcg_edge_ptr>* actor_edge_map_ = nullptr;
	//tool_path_generator_base* tool_path_ptr_ = nullptr;
	robot_component* component_ptr_ = nullptr;

};

vtkStandardNewMacro(SelectCellInteractorStyle);

class PropPickerInteractorStyle : public vtkInteractorStyleTrackballCamera
{
public:
	static PropPickerInteractorStyle* New();
	vtkTypeMacro(PropPickerInteractorStyle, vtkInteractorStyleTrackballCamera);

	PropPickerInteractorStyle()
	{
		LastPickedActor = nullptr;
		LastPickedProperty = vtkProperty::New();
		//actor_face_map_ = nullptr;
	}
	virtual ~PropPickerInteractorStyle()
	{
		LastPickedProperty->Delete();
	}
	virtual void OnLeftButtonDown()
	{
		int* clickPos = this->GetInteractor()->GetEventPosition();

		// Pick from this location.
		vtkSmartPointer<vtkPropPicker>  picker = vtkSmartPointer<vtkPropPicker>::New();
		picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());

		double* pos = picker->GetPickPosition();
		// If we picked something before, reset its property
		if (this->LastPickedActor)
		{
			//	this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
		}
		this->LastPickedActor = picker->GetActor();
		if (this->LastPickedActor)
		{
			// Save the property of the picked actor so that we can restore it next time
			//	this->LastPickedProperty->DeepCopy(this->LastPickedActor->GetProperty());
			// Highlight the picked actor by changing its properties
			this->LastPickedActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
			this->LastPickedActor->GetProperty()->SetDiffuse(1.0);
			this->LastPickedActor->GetProperty()->SetSpecular(0.0);
			//lcg_face_ptr f = (*actor_face_map_)[this->LastPickedActor];
			//if (f && tool_path_generator_)
			//{
			//	tool_path_generator_->add_selected_face(f);
			//}
		}

		// Forward events
		vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
	}

	void Exit()
	{
		GetInteractor()->ExitCallback();
		//singleton<tool_path_generator_repository>::get_instance()->clear();
	}

	//void SetMap(std::map<vtkActor*, lcg_face_ptr>* _ptr)
	//{
	//	actor_face_map_ = _ptr;
	//}

	//void SetToolPathGenerator(tool_path_generator_base* _ptr)
	//{
	//	tool_path_generator_ = _ptr;
	//}

private:
	vtkActor* LastPickedActor = nullptr;
	vtkProperty* LastPickedProperty = nullptr;
	//std::map<vtkActor*, lcg_face_ptr>* actor_face_map_ = nullptr;
	//tool_path_generator_base* tool_path_generator_ = nullptr;
};
vtkStandardNewMacro(PropPickerInteractorStyle);

//void SelectCellInteractorStyle::select_edge(int* clickPos)
//{
//	// 获得鼠标点击位置
//	vtkSmartPointer<vtkPropPicker>  picker = vtkSmartPointer<vtkPropPicker>::New();
//	picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
//	double* pos = picker->GetPickPosition();
//
//
//	// If we picked something before, reset its property
//	if (this->LastPickedActor)
//	{
//		//	this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
//	}
//
//	this->LastPickedActor = picker->GetActor();
//	if (this->LastPickedActor)
//	{
//		if (actor_edge_map_)
//		{
//			lcg_edge_ptr e = (*actor_edge_map_)[this->LastPickedActor];
//			if (e && actor_edge_map_)
//			{
//				HighlightActor();
//				singleton<lcg_edge_list>::get_instance()->add_selected_edge(e);
//			}
//		}
//	}
//}

//void SelectCellInteractorStyle::select_face(int* clickPos)
//{
//	// 创建选择器
//	vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
//	picker->SetTolerance(0.0005);
//	picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
//	double* worldPosition = picker->GetPickPosition();
//	int id = picker->GetCellId();
//
//	// 获得选取的面
//	if (picker->GetCellId() != -1)
//	{
//		singleton<tool_path_doc>::get_instance()->set_selected_cell_id(id);
//		singleton<tool_path_doc>::get_instance()->update_selected_faces();
//	}
//}

void SelectCellInteractorStyle::select_point(int* clickPos)
{
	// Get the location of the click (in window coordinates)
	//int* pos = this->GetInteractor()->GetEventPosition();
	int in_0 = clickPos[0];
	int in_1 = clickPos[1];

	vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
	picker->SetTolerance(0.001);

	// Pick from this location.
	picker->Pick(in_0, in_1, 0, this->GetDefaultRenderer());

	double* worldPosition = picker->GetPickPosition();
	vtkPoints* pts = picker->GetPickedPositions();
	int num = pts->GetNumberOfPoints();

	std::cout << "Cell id is: " << picker->GetCellId() << std::endl;

	if (picker->GetCellId() != -1 && num > 0)
	{
		//lcg_point_selected* tp = dynamic_cast<lcg_point_selected*>(component_ptr_);

		double* valp = pts->GetPoint(num - 1);
		double valx = valp[0];
		double valy = valp[1];
		double valz = valp[2];

		CGeoPoint3D one_p(valx, valy, valz);

		BufferData::get_instance()->set_selected_point(one_p);

		//CBufferTrace::get_instance()->render_selected_points();
	}
}

void SelectCellInteractorStyle::HighlightActor()
{
	// Save the property of the picked actor so that we can restore it next time
	this->LastPickedProperty->DeepCopy(this->LastPickedActor->GetProperty());
	// Highlight the picked actor by changing its properties
	this->LastPickedActor->GetProperty()->SetEdgeVisibility(1);
	this->LastPickedActor->GetProperty()->SetEdgeColor(1.0, 0.0, 0.0);
	this->LastPickedActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
	this->LastPickedActor->GetProperty()->SetLineWidth(8);
	this->LastPickedActor->GetProperty()->SetPointSize(8);
	this->LastPickedActor->GetProperty()->SetRenderLinesAsTubes(1);
	this->LastPickedActor->GetProperty()->SetRenderPointsAsSpheres(0);
	this->LastPickedActor->GetProperty()->SetVertexVisibility(0);
	this->LastPickedActor->GetProperty()->SetVertexColor(1.0, 1.0, 0.0);
	selected_edge_actors.push_back(this->LastPickedActor);
}


void SelectCellInteractorStyle::UnHighlightActor()
{
	for (auto i : selected_edge_actors)
	{
		i->GetProperty()->SetEdgeVisibility(1);
		i->GetProperty()->SetEdgeColor(1.0, 0.0, 0.0);
		i->GetProperty()->SetColor(1.0, 0.0, 0.0);
		i->GetProperty()->SetLineWidth(2);
		i->GetProperty()->SetPointSize(2);
		i->GetProperty()->SetRenderLinesAsTubes(1);
		i->GetProperty()->SetRenderPointsAsSpheres(0);
		i->GetProperty()->SetVertexVisibility(0);
		i->GetProperty()->SetVertexColor(1.0, 1.0, 0.0);
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////

vtkRenderer* CAMToolsQiPlugin::renderer_ptr_ = nullptr;
CAMToolsQiPlugin* CAMToolsQiPlugin::camtools_plugin_ptr_ = nullptr;

CAMToolsQiPlugin::CAMToolsQiPlugin()
{
	//设置中文编码
#if (QT_VERSION <= QT_VERSION_CHECK(6,0,0))
#if _MSC_VER
	QTextCodec* codec = QTextCodec::codecForName("GBK");
#else
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
#endif
	QTextCodec::setCodecForLocale(codec);
	QTextCodec::setCodecForCStrings(codec);
	QTextCodec::setCodecForTr(codec);
#else
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QTextCodec::setCodecForLocale(codec);
#endif

}

CAMToolsQiPlugin::~CAMToolsQiPlugin()
{
	delete tree_view_model;
	delete newAct;
	delete inputMobile;
	delete actNewFrame;
	//delete fileMenu;

	delete dockTreeLeft_ ;
	delete bottomFrame;
 	delete mainMenuBar;
	delete mainToolBar;
	//delete progressBar_;
	delete statusBar_;

	delete actNewPart_Z;
	delete actNewPart_X;
	delete actNewPart_Y;
	delete actNewPart_Handle_e;
	delete actNewPart_Handle;
}

QString CAMToolsQiPlugin::Name() const
{
	return QString::fromLocal8Bit("测试插件 Version 1");
}

void CAMToolsQiPlugin::PopulateMenus()
{
	//renderer = vtk.vtkRenderer();
	//renderWindow = vtk.vtkRenderWindow();

	////# 创建vtkOpenGLRenderer对象
	//openGLRenderer = vtk.vtkOpenGLRenderer();
	//openGLRenderer.SetRenderWindow(renderWindow);
	//renderWindow.AddRenderer(openGLRenderer);

	////# 将vtkRenderer对象添加到vtkOpenGLRenderer对象中
	//openGLRenderer.AddActor(actor);

	CAMToolsQiPlugin::renderer_ptr_ = renderer_;
	qDebug() << "Doing something really cool here";

	// 开启硬件加速特性
	renderer_ptr_->UseDepthPeelingOn();
	renderer_ptr_->SetUseFXAA(true);
	renderer_ptr_->SetUseDepthPeeling(1);
	renderer_ptr_->SetOcclusionRatio(0.4);

	if (mainMenuBar)
	{
		initActions();

		newAct = new QAction(QString::fromUtf8("轨迹设置"), this);
		newAct->setShortcuts(QKeySequence::New);
		newAct->setStatusTip(QString::fromUtf8("宏替换设置"));
		connect(newAct, &QAction::triggered, this, &CAMToolsQiPlugin::slotFileSet);

		inputMobile = new QAction(QString::fromUtf8("输入"), this);
		inputMobile->setShortcuts(QKeySequence::New);
		inputMobile->setStatusTip(QString::fromUtf8("创建新移动机器人"));
		connect(inputMobile, &QAction::triggered, this, &CAMToolsQiPlugin::slotInputMobile);

		//fileMenu = mainMenuBar->addMenu(QString::fromLocal8Bit("插件测试(T)"));
		fileMenu = mainMenuBar->addMenu("设置");

		fileMenu->addAction(newAct);
		fileMenu->addAction(inputMobile);

		if (progressBar_)
		{
			progressBar_->setValue(50);
		}
		if (statusBar_)
		{
			statusBar_->showMessage(QString::fromLocal8Bit("测试"));
		}
	}

}

void CAMToolsQiPlugin::initActions()
{
	QString path = QCoreApplication::applicationDirPath() + "/../../CAMtools/CAMToolsQiLib/";
	// 坐标系
	actNewFrame = new QAction(QString::fromUtf8("新建 坐标系"), this);
	//actNewFrame->setIcon(*(new QIcon(path + "/" + QString::fromUtf8(FRAME_16_ICON))));
	QIcon frame_icon = QIcon(path + "/" + QString::fromUtf8(FRAME_16_ICON));
	actNewFrame->setIcon(frame_icon);
	actNewFrame->setStatusTip(QString::fromUtf8("新建一个参考坐标系"));
	connect(actNewFrame, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewFrame);

	actNewFrameForFather = new QAction(QString::fromUtf8("新建 参考坐标系"), this);
	actNewFrameForFather->setIcon(frame_icon);
	actNewFrameForFather->setStatusTip(QString::fromUtf8("新建一个参考坐标系"));
	connect(actNewFrameForFather, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewFrameForFather);

	// 机器人
	actNewMobile = new QAction(QString::fromUtf8("新建 移动底座"), this);
	QIcon robot_icon = QIcon(path + "/" + QString::fromUtf8(ROBOT_ICON));
	actNewMobile->setIcon(robot_icon);
	actNewMobile->setStatusTip(QString::fromUtf8("导入底座模型"));
	connect(actNewMobile, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewMobile);

	// 机器人
	actNewRobot = new QAction(QString::fromUtf8("新建 机械人"), this);
	actNewRobot->setIcon(robot_icon);
	actNewRobot->setStatusTip(QString::fromUtf8("导入机器人模型"));
	connect(actNewRobot, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewRobot);

	// 工具
	QIcon tool_icon = QIcon(path + "/" + QString::fromUtf8(TOOL_16_ICON));
	actNewTool = new QAction(QString::fromUtf8("新建 工具"), this);
	actNewTool->setIcon(tool_icon);
	actNewTool->setStatusTip(QString::fromUtf8("导入加工工具"));
	connect(actNewTool, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewTool);

	actNewTools = new QAction(QString::fromUtf8("导入 工具集"), this);
	actNewTools->setIcon(tool_icon);
	actNewTools->setStatusTip(QString::fromUtf8("导入加工工具集"));
	connect(actNewTools, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewTools);

	actDeleteAll = new QAction(QString::fromUtf8("移除 所有工具"), this);
	actDeleteAll->setIcon(tool_icon);
	actDeleteAll->setStatusTip(QString::fromUtf8("删除所有工具"));
	connect(actDeleteAll, &QAction::triggered, this, &CAMToolsQiPlugin::slotDeleteAllTools);

	// 工件
	QIcon workpiece_icon = QIcon(path + "/" + QString::fromUtf8(PATH_ISO_PLANNER_ICON));
	actNewWorkpiece = new QAction(QString::fromUtf8("新建 工件"), this);
	actNewWorkpiece->setIcon(workpiece_icon);
	actNewWorkpiece->setStatusTip(QString::fromUtf8("导入工件模型"));
	connect(actNewWorkpiece, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewWorkpiece);

	// 环境
	actNewCircum = new QAction(QString::fromUtf8("新建 静态环境"), this);
	actNewCircum->setIcon(robot_icon);
	actNewCircum->setStatusTip(QString::fromUtf8("导入环境模型"));
	connect(actNewCircum, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewCircum);

	// 路径
	QIcon path_icon = QIcon(path + "/" + QString::fromUtf8(PATH_ISO_PLANNER_ICON));
	actToolPath3DCurve = new QAction(QString::fromUtf8("新建 加工路径"), this);
	actToolPath3DCurve->setIcon(path_icon);
	actToolPath3DCurve->setStatusTip(QString::fromUtf8("导入加工路径"));
	connect(actToolPath3DCurve, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPath);

	// 机床部件
	QIcon model_icon = QIcon(path + "/" + QString::fromUtf8(MODEL_16_ICON));
	actNewPart_X       = new QAction(QString::fromUtf8("新建 机床X轴"), this);
	actNewPart_X->setIcon(model_icon);
	actNewPart_X->setStatusTip(QString::fromUtf8("新建机床X轴"));
	connect(actNewPart_X, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartX);

	actNewPart_Y       = new QAction(QString::fromUtf8("新建 机床Y轴"), this);
	actNewPart_Y->setIcon(model_icon);
	actNewPart_Y->setStatusTip(QString::fromUtf8("新建机床Y轴"));
	connect(actNewPart_Y, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartY);

	actNewPart_Z = new QAction(QString::fromUtf8("新建 机床Z轴"), this);
	actNewPart_Z->setIcon(model_icon);
	actNewPart_Z->setStatusTip(QString::fromUtf8("新建机床Z轴"));
	connect(actNewPart_Z, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartZ);

	actNewPart_A       = new QAction(QString::fromUtf8("新建 机床A轴"), this);
	actNewPart_A->setIcon(model_icon);
	actNewPart_A->setStatusTip(QString::fromUtf8("新建机床A轴"));
	connect(actNewPart_A, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartA);

	actNewPart_B       = new QAction(QString::fromUtf8("新建 机床B轴"), this);
	actNewPart_B->setIcon(model_icon);
	actNewPart_B->setStatusTip(QString::fromUtf8("新建机床B轴"));
	connect(actNewPart_B, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartB);

	actNewPart_C       = new QAction(QString::fromUtf8("新建 机床C轴"), this);
	actNewPart_C->setIcon(model_icon);
	actNewPart_C->setStatusTip(QString::fromUtf8("新建机床C轴"));
	connect(actNewPart_C, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartC);

	actNewPart_S = new QAction(QString::fromUtf8("新建 机床主轴"), this);
	actNewPart_S->setIcon(model_icon);
	actNewPart_S->setStatusTip(QString::fromUtf8("新建机床主轴"));
	connect(actNewPart_S, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewPartS);

	actNewPart_Fixture = new QAction(QString::fromUtf8("新建 平台夹具"), this);
	actNewPart_Fixture->setIcon(model_icon);
	actNewPart_Fixture->setStatusTip(QString::fromUtf8("新建平台夹具"));
	connect(actNewPart_Fixture, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewFixture);

	actNewPart_Handle  = new QAction(QString::fromUtf8("新建 刀柄"), this);
	actNewPart_Handle->setIcon(model_icon);
	actNewPart_Handle->setStatusTip(QString::fromUtf8("新建刀柄"));
	connect(actNewPart_Handle, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewHandle);

	actNewPart_Handle_e = new QAction(QString::fromUtf8("新建 加长杆"), this);
	actNewPart_Handle_e->setIcon(model_icon);
	//actNewPart_Handle_e->setIcon(*(new QIcon(path + "/" + QString::fromUtf8(MODEL_16_ICON))));
	actNewPart_Handle_e->setStatusTip(QString::fromUtf8("新建加长杆"));
	connect(actNewPart_Handle_e, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewHandle_e);

	//actNewPart_Workpiece = new QAction(QString::fromUtf8("新建 工件"), this);
	//actNewPart_Workpiece->setIcon(*(new QIcon(path + "/" + QString::fromUtf8(MODEL_16_ICON))));
	//actNewPart_Workpiece->setStatusTip(QString::fromUtf8("新建平台夹具"));
	//connect(actNewPart_Workpiece, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewWorkpiece);

	actNewPart_WorkpieceRaw = new QAction(QString::fromUtf8("新建 工件"), this);
	actNewPart_WorkpieceRaw->setIcon(model_icon);
	actNewPart_WorkpieceRaw->setStatusTip(QString::fromUtf8("新建平台夹具"));
	connect(actNewPart_WorkpieceRaw, &QAction::triggered, this, &CAMToolsQiPlugin::slotNewWorkpieceRaw);

	//获取主线程ID
	singleton<BufferSetting>::get_instance()->main_thread_id = std::this_thread::get_id();
}

void CAMToolsQiPlugin::InitDockWidgetLeft()
{
	treeViewWidget = new QCAMToolsTreeWidget(mainVtkWidget_);
	treeViewWidget->setAttribute(Qt::WA_DeleteOnClose);
	treeViewWidget->setAttribute(Qt::WA_TranslucentBackground, true);
	treeViewWidget->show();
}

void CAMToolsQiPlugin::InitDockWidgetRight()
{
	tabWidget = new QTabWidget();
	tabWidget->setAttribute(Qt::WA_DeleteOnClose);
	tabWidget->setTabPosition(QTabWidget::East);
	//QWidget* widget = new QWidget();
	//QLineEdit* lineEdit = new QLineEdit();
	//QPushButton* pushButton = new QPushButton("Test");
	//QVBoxLayout* vLayout = new QVBoxLayout();
	//vLayout->addWidget(lineEdit);
	//vLayout->addWidget(pushButton);
	//widget->setLayout(vLayout);
	//tabWidget->addTab(widget, QString::fromUtf8("中文测试"));

	// G代码标签页
	QWidget* gwidget = new QWidget(); 
	gwidget->setAttribute(Qt::WA_DeleteOnClose);
	QVBoxLayout* gLayout = new QVBoxLayout(); 
	pageScroll = new CQScrollBar(nullptr);
	pageScroll->setAttribute(Qt::WA_DeleteOnClose);
	tableView  = new CTableView();
	tableView->setAttribute(Qt::WA_DeleteOnClose);
	connect(tableView, SIGNAL(sendMaxRang(int)), pageScroll, SLOT(slot_setRang(int)));
	connect(pageScroll, SIGNAL(signal_setPage(int)), tableView, SLOT(slot_update_page(int)));
	gLayout->addWidget(pageScroll);
	gLayout->addWidget(tableView);
	gwidget->setLayout(gLayout);
	tabWidget->addTab(gwidget, QString::fromUtf8("G代码"));

	
	//dockTabWidget* d = new dockTabWidget;
	//tabWidget->addTab(d, "Tab3");

	dockWidgetRight_->setWidget(tabWidget);


}

void CAMToolsQiPlugin::InitDockWidgetDown()
{
	GetMainWindow()->setCorner(Qt::BottomLeftCorner, Qt::LeftDockWidgetArea);

	newWarningForm = new CFormShowWarning();
	newWarningForm->setAttribute(Qt::WA_DeleteOnClose);

	dockWidgetDown_->setWindowTitle("警告信息");
	dockWidgetDown_->setWidget(newWarningForm);

	

	//tabWidget = new QTabWidget();
	//tabWidget->setTabPosition(QTabWidget::North);
	//QWidget *widget = new QWidget();
	//QLineEdit *lineEdit = new QLineEdit();
	//QPushButton *pushButton = new QPushButton("Test");
	//QVBoxLayout *vLayout = new QVBoxLayout();
	//vLayout->addWidget(lineEdit);
	//vLayout->addWidget(pushButton);
	//widget->setLayout(vLayout);
	//tabWidget->addTab(widget, QString::fromLocal8Bit("中文测试"));

	//QLabel *label = new QLabel("Hello Qt");
	//tabWidget->addTab(label, "Tab2");

	//dockWidgetRight_->setWidget(tabWidget);

}

void CAMToolsQiPlugin::OnExit()
{

}

void CAMToolsQiPlugin::OnFileNew()
{
	//QMessageBox::information(NULL, "CAMToolsPluginTest", "new");
	//newRobotForm = new CFormNewRobot();
	//newRobotForm->show();
	//slotNewRobot();

	//CStringTranslator trans_tool;
	//QString dir = QDir::currentPath();
	//QString path = QFileDialog::getOpenFileName(nullptr, QString::fromStdWString(L"导入模型文件..."), dir,
	//	QString::fromStdWString(L"STL文件(*.stl)"));
	//repository_path_simuThread_Buffer::get_instance()->importTestblank(path);

	/////////////////////////////////////////////////////////////////////////////////////////
	//// Cuda测试
	//const int arraySize = 5;
	//int d[arraySize] = { 11, 22, 33, 44, 55 };
	//int b[arraySize] = { 10, 20, 30, 40, 50 };
	//int e[arraySize] = { 0 };
	//int number = cuda::vectorAdd(e, d, b, arraySize);
	//QMessageBox::about(NULL, "CUDA",
	//	QObject::tr("{1,2,3,4,5} + {10,20,30,40,50}= {%1,%2,%3,%4,%5}")
	//	.arg(e[0]).arg(e[1]).arg(e[2]).arg(e[3]).arg(e[4]));

	////////////////////////////////////////////////////////////////////////////////////////


	//cuda::ParallelTest();
	//int aaa[2560] = {0};
	//cuda::host_launch(aaa);
	////////////////////////////////////////////////////////////////////////////////////////
	// 
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	if (!path.isEmpty())
	{
		vtkRBG _color; _color.R = 1.0; _color.B = 0.0; _color.G = 0.0;
		robot_module rrr;
		CFCLObject obj;
		CStringTranslator trs_tool;
		std::string str_path = trs_tool.QString_To_stdString(path);
		rrr.load_robot_module_stl(str_path, _color);
		obj.loadModel(str_path);


		CGeoMesh mm = obj.get_all_mesh2();
		mm.output_stl_file();

		CDelaunayMesh md;
		md.input_stl_file();
		CRobotMatrix rr;
		rr.SetRobotMatrix(235, -1250, 350, 0, 0, 0);
		CDelaunayMesh md1 = md.transform(rr);
		md1.output_stl_file();//2026
	}

	/////////////////////////////////////////////////////////////////////////////2026
	//CDelaunayMesh midMesh;
	//midMesh.input_stl_file();
	//CRobotMatrix m;
	////m.SetRobotMatrix(-53.632, 68.358, 0, 180, 0, 0);
	//m.SetRobotMatrix(0, 68.358, 0, 180, 0, 0);
	//CDelaunayMesh newMesh = midMesh.transform(m);
	//newMesh.output_stl_file();

	//InfoPosMachineTool   _Point0;
	//_Point0.info[0] = -111.08;
	//_Point0.info[1] =  87.328;
	//_Point0.info[2] =  59.254;
	//_Point0.info[3] =  0;
	//_Point0.info[4] =  0;
	//_Point0.info[5] =  1;
	//InfoPosMachineTool   _Point1;
	//_Point1.info[0] = -111.091;
	//_Point1.info[1] = 87.339;
	//_Point1.info[2] = 59.213;
	//_Point1.info[3] = 0;
	//_Point1.info[4] = 0;
	//_Point1.info[5] = 1;
	//InfoPosMachineTool   _Point2;
	//_Point2.info[0] = -111.137;
	//_Point2.info[1] = 87.356;
	//_Point2.info[2] = 59.177;
	//_Point2.info[3] = 0;
	//_Point2.info[4] = 0;
	//_Point2.info[5] = 1;

	//InfoPosMachineTool   _Point0;
	//_Point0.info[0] = 0;
	//_Point0.info[1] = 0;
	//_Point0.info[2] = 0;
	//_Point0.info[3] = 0;
	//_Point0.info[4] = 0;
	//_Point0.info[5] = 1;
	//InfoPosMachineTool   _Point1;
	//_Point1.info[0] = -0.011;
	//_Point1.info[1] =  0.011;
	//_Point1.info[2] = -0.041;
	//_Point1.info[3] = 0;
	//_Point1.info[4] = 0;
	//_Point1.info[5] = 1;
	//InfoPosMachineTool   _Point2;
	//_Point2.info[0] = -0.046;
	//_Point2.info[1] = 0.017;
	//_Point2.info[2] = -0.036;
	//_Point2.info[3] = 0;
	//_Point2.info[4] = 0;
	//_Point2.info[5] = 1;
	//InfoPosMachineToolBlock _nextSegment;
	//_nextSegment.one_block.push_back(_Point1);
	//_nextSegment.one_block.push_back(_Point2);

	//double dd = curvature(_Point0, _nextSegment);
	////////////////////////////////////////////////////////////////////////////////
	//QString dir = QDir::currentPath();
	//QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
	//	QString::fromStdWString(L"导入模型文件..."), dir,
	//	QString::fromStdWString(L"STL文件(*.stl)"));

	//if (!path.isEmpty())
	//{
	//	vtkRBG _color; _color.R = 1.0; _color.B = 0.0; _color.G = 0.0;
	//	robot_module rrr;
	//	std::shared_ptr<CFCLObject> obj = std::make_shared<CFCLObject>();
	//	//CFCLObject obj;
	//	CStringTranslator trs_tool;
	//	std::string str_path = trs_tool.QString_To_stdString(path);
	//	obj->loadModel(str_path);
	//	cuda::GMesh oneMesh = obj->get_all_mesh_GPU();

	//	prepCUDAscene(oneMesh.p, oneMesh.t, oneMesh.p_size, oneMesh.t_size);
	//}
	//////////////////////////////////////////////////////////////////////////////
}

double CAMToolsQiPlugin::curvature(InfoPosMachineTool _firstPoint, InfoPosMachineToolBlock _nextSegment)
{
	InfoPosMachineTool p0 = _nextSegment.one_block.at(0);
	InfoPosMachineTool p1 = _nextSegment.one_block.at(1);

	CGeoVector3D v1(_firstPoint.info[0] - p0.info[0], _firstPoint.info[1] - p0.info[1], _firstPoint.info[2] - p0.info[2]);//中间点到前一点的向量
	CGeoVector3D v2(p1.info[0] - p0.info[0], p1.info[1] - p0.info[1], p1.info[2] - p0.info[2]);//中间点到后一点的向量
	CGeoVector3D vN(p0.info[3], p0.info[4], p0.info[5]);//中间点的法矢

	//将v1、v2两个矢量分别投影到与vN垂直的平面上
	CGeoVector3D vy1 = vN.Cross(v1);
	CGeoVector3D vx1 = vy1.Cross(vN);
	vx1 = -1 * vx1;

	CGeoVector3D vy2 = vN.Cross(v2);
	CGeoVector3D vx2 = vy2.Cross(vN);

	CGeoVector3D vx3 = vx2 + vx1;

	double res_curvature = 2 * (vx1.Cross(vx2)).Length() / (vx1.Length() * vx2.Length() * vx3.Length());

	return res_curvature;
}

void CAMToolsQiPlugin::OnFileOpen()
{
	////**********************************获取数据***************************************
	////const std::string input_filename = "resultPointCloudGood.txt";        //输入数据路径
	//const std::string input_filename = "kitten.xyz";        //输入数据路径
	//const std::string output_filename = "xxxkitten.ply";        //输出数据路径

	//std::vector<Point> points;
	//CGAL::IO::read_points(input_filename, std::back_inserter(points), CGAL::parameters::use_binary_mode(false));

	////******************************泊松曲面重建算法********************************
	//std::vector<Facet> facets;
	//CGAL::advancing_front_surface_reconstruction(points.begin(), points.end(), std::back_inserter(facets));

	////**********************************保存数据**************************************
	// // copy points for random access
	//std::vector<Point> vertices;
	//vertices.reserve(points.size());
	//std::copy(points.begin(), points.end(), std::back_inserter(vertices));
	//CGAL::Surface_mesh<Point> output_mesh;
	//CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(vertices, facets, output_mesh);
	//std::ofstream f(output_filename);
	//f << output_mesh;
	//f.close();

	//---------------------------------------------------------------------------------------------------------------------------------
	//	//几何结构数据：点集
	//vtkSmartPointer<vtkPoints> pts =
	//	vtkSmartPointer<vtkPoints>::New();
	//pts->InsertNextPoint(0.0, 0.0, 0.0);
	//pts->InsertNextPoint(1.0, 0.0, 0.0);
	//pts->InsertNextPoint(1.0, 1.0, 0.0);
	//pts->InsertNextPoint(0.0, 1.0, 0.0);
	//pts->InsertNextPoint(2.0, 0.0, 0.0);
	////拓扑结构数据：正四边形
	//vtkSmartPointer<vtkPolygon> polygon =
	//	vtkSmartPointer<vtkPolygon>::New();
	//polygon->GetPointIds()->SetNumberOfIds(4);
	//polygon->GetPointIds()->SetId(0, 0);
	//polygon->GetPointIds()->SetId(1, 1);
	//polygon->GetPointIds()->SetId(2, 2);
	//polygon->GetPointIds()->SetId(3, 3);
	////拓扑结构数据：三角形
	//vtkSmartPointer<vtkTriangle> triangle =
	//	vtkSmartPointer<vtkTriangle>::New();
	//triangle->GetPointIds()->SetId(0, 1);
	//triangle->GetPointIds()->SetId(1, 2);
	//triangle->GetPointIds()->SetId(2, 4);
	////构成拓扑结构集合
	//vtkSmartPointer<vtkCellArray> cells =
	//	vtkSmartPointer<vtkCellArray>::New();
	//cells->InsertNextCell(polygon);
	//cells->InsertNextCell(triangle);
	////合成几何拓扑结构用于显示
	//vtkSmartPointer<vtkPolyData> polygonPolyData =
	//	vtkSmartPointer<vtkPolyData>::New();
	//polygonPolyData->SetPoints(pts);
	//polygonPolyData->SetPolys(cells);

	////添加属性结构:颜色
	//unsigned char red[3] = { 255, 0, 0 };
	//unsigned char green[3] = { 0, 255, 0 };
	//unsigned char blue[3] = { 0, 0, 255 };
	//vtkSmartPointer<vtkUnsignedCharArray> ptColor =//为点设置颜色数据
	//	vtkSmartPointer<vtkUnsignedCharArray>::New();
	//ptColor->SetNumberOfComponents(3);//指定其组分数的大小
	////ptColor->InsertNextTypedTuple(red);
	//ptColor->InsertNextTypedTuple(red);//顺序的插入到整个数据中
	//ptColor->InsertNextTypedTuple(green);//顺序的插入元组数据：颜色
	//ptColor->InsertNextTypedTuple(blue);
	//ptColor->InsertNextTypedTuple(red);
	//ptColor->InsertNextTypedTuple(green);
	//polygonPolyData->GetPointData()->SetScalars(ptColor);//通过GetPointData起作用

	//vtkSmartPointer<vtkUnsignedCharArray> cellColor =//为单元设置颜色数据
	//	vtkSmartPointer<vtkUnsignedCharArray>::New();
	//cellColor->SetNumberOfComponents(3);
	//cellColor->InsertNextTypedTuple(blue);
	//cellColor->InsertNextTypedTuple(red);
	//polygonPolyData->GetCellData()->SetScalars(cellColor);//通过GetCellData起作用

	//vtkSmartPointer<vtkPolyDataMapper> mapper =//映射，用于输出
	//	vtkSmartPointer<vtkPolyDataMapper>::New();
	//mapper->SetInputData(polygonPolyData);

	//vtkSmartPointer<vtkActor> actor_ = vtkSmartPointer<vtkActor>::New();
	//actor_->SetMapper(mapper);
	//renderer_ptr_->AddActor(actor_);
	//slotUpdateRender();
	//-------------------------------------------------------------------------------------------------------------------------------

	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	if (!path.isEmpty())
	{
		vtkRBG _color; _color.R = 1.0; _color.B = 0.0; _color.G = 0.0;
		std::shared_ptr<CFCLObject> obj = std::make_shared<CFCLObject>();
		CStringTranslator trs_tool;
		std::string str_path = trs_tool.QString_To_stdString(path);
		obj->loadModel(str_path);

		robot_module rrr;
		rrr.load_robot_module_stl(str_path, _color);

		//CGeoMesh oneMesh = obj.get_all_mesh2();
		//vtkSmartPointer<vtkActor> actor_in = oneMesh.render(_color);

		//int num_p = oneMesh.size_points();
		//int num_t = oneMesh.size_triangles();

		//GVec out[10];
		//GVec* pia = new GVec[num_p];
		//cuda::GTri* via = new cuda::GTri[num_t];

		//std::vector<CGeoPoint3D> ptsVec = oneMesh.get_points();
		//std::vector<faceIndex>	 triVec = oneMesh.get_triangles();
		//for (int i = 0; i < num_p; i++)
		//{
		//	pia[i].x = ptsVec.at(i).xCoord();
		//	pia[i].y = ptsVec.at(i).yCoord();
		//	pia[i].z = ptsVec.at(i).zCoord();
		//}
		//for (int i = 0; i < num_t; i++)
		//{
		//	via[i].p1 = triVec.at(i).index[0];
		//	via[i].p2 = triVec.at(i).index[1];
		//	via[i].p3 = triVec.at(i).index[2];
		//}

		//cuda::importMesh(pia, num_p, via, num_t, out);
		//CRobotMatrix r_test;
		//r_test.SetRobotMatrix(100, 200, -300, 45, -45, 90);
		//float timeEllp = 0;
		//double* M = r_test.GetRobotMatrix();
		//float Mf[16];
		//for (int i = 0; i < 16; i++)
		//{
		//	Mf[i] = M[i];
		//}

		//cuda::transMesh(Mf, 16, timeEllp);

		//GVec* pia1 = new GVec[num_p];
		//cuda::GTri* via1 = new cuda::GTri[num_t];
		//cuda::emportMesh(pia1, num_p, via1, num_t);
		//CGeoMesh outMesh(pia1, num_p, via1, num_t);

		//vtkRBG _rgb; _rgb.R = 0.0; _rgb.G = 1.0; _rgb.B = 0.0;
		//vtkSmartPointer<vtkActor> actor_out = outMesh.render(_rgb);

		//renderer_ptr_->AddActor(actor_in);
		//renderer_ptr_->AddActor(actor_out);
		//slotUpdateRender();

		//int a = 0;
		//cuda::freeGPU();

		//QMessageBox::about(NULL, "CUDA", QObject::tr("{%1}").arg(timeEllp));
	
		//----------------------------------------------------------------------------------------------------------------
		//                           BVH测试
		//----------------------------------------------------------------------------------------------------------------
		//cuda::GMesh oneMesh = obj.get_all_mesh_GPU();
		//cuda::GBVHNode* outBox = new cuda::GBVHNode();
		//cuda::shotMeshTemp(oneMesh, outBox);
		//cuda::GBVHElem* outBoxarray;
		//int outBoxnum = 0;
		//outBox->outputLeafs(outBoxarray, outBoxnum);
		//testRenderBVH(outBox);


		//----------------------------------------------------------------------------------------------------------------
		//                           光线跟踪
		//----------------------------------------------------------------------------------------------------------------


		//// 光线跟踪主测试程序
		//float time_cost = 0.0f;
		//cuda::GMesh oneMesh = obj->get_all_mesh_GPU();
		//cuda::GDexel3D* outDexel_ = new cuda::GDexel3D(oneMesh.box, 0.1f);
		//// 记录时间开始
		//QDateTime startTime = QDateTime::currentDateTime();

		//rayTraceTemp(outDexel_, oneMesh, time_cost, 0.1f);

		//// 记录时间终止
		//QDateTime endTime = QDateTime::currentDateTime();
		//// 计算时间差（毫秒）
		//qint64 intervalTimeMS = startTime.msecsTo(endTime);
		//// 显示时间
		//QString time_interval = QString::number(intervalTimeMS);
		//QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);
		//QMessageBox::about(NULL, "CUDA", QObject::tr("{%1}").arg(time_cost));

		//std::vector<CGeoSegment> Segs;
		//int num = outDexel_->pixel_y * outDexel_->pixel_z;
		//for (int i = 0; i < num; i++)
		//{
		//	if (outDexel_->yz_dexels[i].if_intersect == true)
		//	{
		//		float startPt[3] = { outDexel_->yz_dexels[i].startPt[0], outDexel_->yz_dexels[i].startPt[1], outDexel_->yz_dexels[i].startPt[2] };
		//		CGeoPoint3D pa(startPt[0] - 20.0f + outDexel_->yz_dexels[i].interPt[0], startPt[1], startPt[2]);
		//		CGeoPoint3D pb(startPt[0] - 20.0f + outDexel_->yz_dexels[i].interPt[1], startPt[1], startPt[2]);
		//		CGeoSegment oneSeg(pa, pb);
		//		Segs.push_back(oneSeg);
		//	}
		//}

		//for (int i = 0; i < outDexel_->zx_num; i++)
		//{
		//	if (outDexel_->zx_dexels[i].if_intersect == true)
		//	{
		//		float startPt[3] = { outDexel_->zx_dexels[i].startPt[0], outDexel_->zx_dexels[i].startPt[1], outDexel_->zx_dexels[i].startPt[2] };
		//		CGeoPoint3D pa(startPt[0] - 40.0f, startPt[1] + outDexel_->zx_dexels[i].interPt[0], startPt[2]);
		//		CGeoPoint3D pb(startPt[0] - 40.0f, startPt[1] + outDexel_->zx_dexels[i].interPt[1], startPt[2]);
		//		CGeoSegment oneSeg(pa, pb);
		//		Segs.push_back(oneSeg);
		//	}
		//}

		//for (int i = 0; i < outDexel_->xy_num; i++)
		//{
		//	if (outDexel_->xy_dexels[i].if_intersect == true)
		//	{
		//		float startPt[3] = { outDexel_->xy_dexels[i].startPt[0], outDexel_->xy_dexels[i].startPt[1], outDexel_->xy_dexels[i].startPt[2] };
		//		CGeoPoint3D pa(startPt[0] - 60.0f, startPt[1], startPt[2] + outDexel_->xy_dexels[i].interPt[0]);
		//		CGeoPoint3D pb(startPt[0] - 60.0f, startPt[1], startPt[2] + outDexel_->xy_dexels[i].interPt[1]);
		//		CGeoSegment oneSeg(pa, pb);
		//		Segs.push_back(oneSeg);
		//	}
		//}

		//testRenderSegments(Segs);

		// 记录时间开始
		//QDateTime startTime = QDateTime::currentDateTime();
		//
		//std::shared_ptr<CTriDexel> dexel_tool = std::make_shared<CTriDexel>();
		//dexel_tool->creatDexelModel(obj, 0.05);
	
		//// 记录时间终止
		//QDateTime endTime = QDateTime::currentDateTime();
		//// 计算时间差（毫秒）
		//qint64 intervalTimeMS = startTime.msecsTo(endTime);
		//// 显示时间
		//QString time_interval = QString::number(intervalTimeMS);
		//QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);





		/////////////////////////////////////////////////////////////////////
		//// 树状包围盒生成测试
		//importMesh(oneMesh.p, oneMesh.p_size, oneMesh.t, oneMesh.t_size);
		//cuda::GBVHNode* outBox_xy = cuda::buildBVH(oneMesh.p, oneMesh.t, 0, oneMesh.t_size - 1, 50);
		//testRenderBVH(outBox_xy);
		//cuda::GBVHElem* outBoxarray_xy;
		//int outBoxnum_xy = 0;
		//outBox_xy->outputLeafs(outBoxarray_xy, outBoxnum_xy);
		//int a = 0;
		
		//----------------------------------------------------------------------------------------------------------------
		//QMessageBox::about(NULL, "CUDA",
		//	QObject::tr("{%1,%2,%3,%4,%5,%6,%7,%8,%9,%10}")
		//	.arg(out[0].x).arg(out[1].x).arg(out[2].x).arg(out[3].x).arg(out[4].x).arg(out[5].x).arg(out[6].x).arg(out[7].x).arg(out[8].x).arg(out[9].x));

		//delete[] pia;
		//delete[] via;

		//std::shared_ptr<CBVHNode> root_ptr = oneMesh.buildBVH_SAH(0, triVec.size() - 1, 128);
		//root_ptr->render();

		//----------------------------------------------------------------------------------------------------------------
		////一个射线穿过模型的测试
		//cuda::GRay ray;
		//ray.direction.set(0, 0, 1);
		//ray.startPoint.set(-4, 9, -150);
		//CGeoPoint3D pa(ray.startPoint.x, ray.startPoint.y, ray.startPoint.z);
		//CGeoPoint3D pb(ray.startPoint.x + 200 * ray.direction.x, ray.startPoint.y + 200 * ray.direction.y, ray.startPoint.z + 200 * ray.direction.z);
		//CGeoSegment oneSeg(pa, pb);

		//std::vector<CGeoSegment> Segs1;
		//Segs1.push_back(oneSeg);
		//testRenderSegments(Segs1);

		//cuda::GMesh oneMesh = obj->get_all_mesh_GPU();
		//float a = rayShotMesh(oneMesh.p, oneMesh.t, oneMesh.p_size, oneMesh.t_size, ray);

		//CGeoPoint3D pc(ray.startPoint.x + 50, ray.startPoint.y, ray.startPoint.z);
		//CGeoPoint3D pd(ray.startPoint.x + 50 + a * ray.direction.x, ray.startPoint.y + a * ray.direction.y, ray.startPoint.z + a * ray.direction.z);
		//CGeoSegment oneSeg2(pc, pd);

		//std::vector<CGeoSegment> Segs2;
		//Segs2.push_back(oneSeg2);
		//testRenderSegments(Segs2);
		////------------------------------------------------------------------------------------------

		// 记录时间开始
		cuda::openCUDAGPU();
		//float timeEllp = 0.0f;
		//float timeEllp1 = 0.0f;
		cuda::GMesh oneMesh = obj->get_all_mesh_GPU();

		float _inErr = 0.05f;
		GVec AA = oneMesh.box.AA;
		GVec BB = oneMesh.box.BB;
		AA.x = (AA.x >= 0) ? (float)ceil(AA.x / _inErr) * _inErr : (float)floor(AA.x / _inErr) * _inErr;
		AA.y = (AA.y >= 0) ? (float)ceil(AA.y / _inErr) * _inErr : (float)floor(AA.y / _inErr) * _inErr;
		AA.z = (AA.z >= 0) ? (float)ceil(AA.z / _inErr) * _inErr : (float)floor(AA.z / _inErr) * _inErr;
		BB.x = (BB.x >= 0) ? (float)ceil(BB.x / _inErr) * _inErr : (float)floor(BB.x / _inErr) * _inErr;
		BB.y = (BB.y >= 0) ? (float)ceil(BB.y / _inErr) * _inErr : (float)floor(BB.y / _inErr) * _inErr;
		BB.z = (BB.z >= 0) ? (float)ceil(BB.z / _inErr) * _inErr : (float)floor(BB.z / _inErr) * _inErr;
		unsigned pixelX = (unsigned)((BB.x - AA.x) / _inErr) + 1;
		unsigned pixelY = (unsigned)((BB.y - AA.y) / _inErr) + 1;
		unsigned pixelZ = (unsigned)((BB.z - AA.z) / _inErr) + 1;
		unsigned numAllPixels = pixelY * pixelZ + pixelX * pixelZ + pixelX * pixelY;

		QDateTime startTime = QDateTime::currentDateTime();

		//for (int i = 0; i < 99; i++)
		//{
		//	float* oneShoots = new float[numAllPixels * 4];
		//	raysTrace1(oneShoots, oneMesh, 0.05);

		//	delete[] oneShoots;
		//}

		float* oneShoots = new float[numAllPixels * 4];

		//raysTrace2(oneShoots, oneMesh, AA, pixelX, pixelY, pixelZ, 0.05);
		std::shared_ptr<CDexelObjectRaw> dexel_tool = std::make_shared<CDexelObjectRaw>(oneMesh.box, _inErr);
		cuda::raysTrace4(oneShoots, oneMesh, dexel_tool->startAA[0], dexel_tool->startAA[1], dexel_tool->startAA[2], dexel_tool->pixel[0], dexel_tool->pixel[1], dexel_tool->pixel[2], 0.05);
		
		// 记录时间终止
		QDateTime endTime = QDateTime::currentDateTime();
		// 计算时间差（毫秒）
		qint64 intervalTimeMS = startTime.msecsTo(endTime);
		// 显示时间
		QString time_interval = QString::number(intervalTimeMS);

		cuda::closeCUDAGPU();
		
		//cuda::closeCUDAGPU_SAH();

		//QMessageBox::about(NULL, "CUDA", QObject::tr("{%1}").arg(timeEllp));
		//QMessageBox::about(NULL, "CUDA1", QObject::tr("{%1}").arg(timeEllp1));
		QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);

		std::vector<CGeoSegment> Segs;
		int num = pixelY * pixelZ;
		for (int i = 0; i < num; i++)
		{
			if ( oneShoots[4 * i] < INFINITY && oneShoots[4 * i + 1] < INFINITY)
			{
				float startPt[3] = { AA.x, AA.y + (float)(i / pixelZ) * 0.05f, AA.z + (float)(i % pixelZ) * 0.05f };
				CGeoPoint3D pa(startPt[0] + 30.0f + oneShoots[4 * i], startPt[1], startPt[2]);
				CGeoPoint3D pb(startPt[0] + 30.0f + oneShoots[4 * i + 1], startPt[1], startPt[2]);
				CGeoSegment oneSeg(pa, pb);
				Segs.push_back(oneSeg);
			}
		}

		for (int i = pixelY * pixelZ; i < pixelY * pixelZ + pixelZ * pixelX; i++)
		{
			if (oneShoots[4 * i] < INFINITY &&  oneShoots[4 * i + 1] < INFINITY)
			{
				float startPt[3] = { AA.x + (float)((i - pixelY * pixelZ) % pixelX) * 0.05f, AA.y , AA.z + (float)((i - pixelY * pixelZ) / pixelX) * 0.05f };
				CGeoPoint3D pa(startPt[0] + 60.0f, startPt[1] + oneShoots[4 * i], startPt[2]);
				CGeoPoint3D pb(startPt[0] + 60.0f, startPt[1] + oneShoots[4 * i + 1], startPt[2]);
				CGeoSegment oneSeg(pa, pb);
				Segs.push_back(oneSeg);
			}
		}

		for (int i = pixelY * pixelZ + pixelZ * pixelX; i < pixelY * pixelZ + pixelZ * pixelX + pixelX * pixelY; i++)
		{
			if (oneShoots[4 * i] < INFINITY && oneShoots[4 * i + 1] < INFINITY)
			{
				float startPt[3] = { AA.x + (float)((i - pixelY * pixelZ - pixelZ * pixelX) / pixelY) * 0.05f, AA.y + (float)((i - pixelY * pixelZ - pixelZ * pixelX) % pixelY) * 0.05f, AA.z };
				CGeoPoint3D pa(startPt[0] + 90.0f, startPt[1], startPt[2] + oneShoots[4 * i]);
				CGeoPoint3D pb(startPt[0] + 90.0f, startPt[1], startPt[2] + oneShoots[4 * i + 1]);
				CGeoSegment oneSeg(pa, pb);
				Segs.push_back(oneSeg);
			}
		}

		testRenderSegments(Segs);

		delete[] oneShoots;
	}
}

std::string CAMToolsQiPlugin::getFileExtension(const std::string& fileName)
{
	size_t pos = fileName.find_last_of('.');
	if (pos != std::string::npos) {
		return fileName.substr(pos + 1);
	}
	return ""; // 如果没有找到'.'，则返回空字符串

	////法2
	//std::filesystem::path filePath(fileName);
	//return filePath.extension().string();
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////

void CAMToolsQiPlugin::OnFileSave()
{
	//QMessageBox::information(NULL, "CAMToolsPluginTest", "save");
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	if (!path.isEmpty())
	{
		vtkRBG _color; _color.R = 1.0; _color.B = 0.0; _color.G = 0.0;
		std::shared_ptr<CFCLObject> obj = std::make_shared<CFCLObject>();
		CStringTranslator trs_tool;
		std::string str_path = trs_tool.QString_To_stdString(path);
		obj->loadModel(str_path);

		robot_module rrr;
		rrr.load_robot_module_stl(str_path, _color);

		// 记录时间开始
		cuda::openCUDAGPU();
		//float timeEllp = 0.0f;
		//float timeEllp1 = 0.0f;
		cuda::GMesh oneMesh = obj->get_all_mesh_GPU();

		float _inErr = 0.05f;
		GVec AA = oneMesh.box.AA;
		GVec BB = oneMesh.box.BB;
		AA.x = (AA.x >= 0) ? (float)ceil(AA.x / _inErr) * _inErr : (float)floor(AA.x / _inErr) * _inErr;
		AA.y = (AA.y >= 0) ? (float)ceil(AA.y / _inErr) * _inErr : (float)floor(AA.y / _inErr) * _inErr;
		AA.z = (AA.z >= 0) ? (float)ceil(AA.z / _inErr) * _inErr : (float)floor(AA.z / _inErr) * _inErr;
		BB.x = (BB.x >= 0) ? (float)ceil(BB.x / _inErr) * _inErr : (float)floor(BB.x / _inErr) * _inErr;
		BB.y = (BB.y >= 0) ? (float)ceil(BB.y / _inErr) * _inErr : (float)floor(BB.y / _inErr) * _inErr;
		BB.z = (BB.z >= 0) ? (float)ceil(BB.z / _inErr) * _inErr : (float)floor(BB.z / _inErr) * _inErr;
		int pixelX = (int)((BB.x - AA.x) / _inErr);
		int pixelY = (int)((BB.y - AA.y) / _inErr);
		int pixelZ = (int)((BB.z - AA.z) / _inErr);
		int numAllPixels = pixelY * pixelZ + pixelX * pixelZ + pixelX * pixelY;

		QDateTime startTime = QDateTime::currentDateTime();

		//for (int i = 0; i < 99; i++)
		//{
		//	float* oneShoots = new float[numAllPixels * 4];
		//	raysTrace1(oneShoots, oneMesh, 0.05);

		//	delete[] oneShoots;
		//}

		float* oneShoots = new float[numAllPixels * 4];
		raysTrace_MultiThread2(oneShoots, oneMesh, 0.05);

		cuda::closeCUDAGPU();

		// 记录时间终止
		QDateTime endTime = QDateTime::currentDateTime();
		// 计算时间差（毫秒）
		qint64 intervalTimeMS = startTime.msecsTo(endTime);
		// 显示时间
		QString time_interval = QString::number(intervalTimeMS);


		//cuda::closeCUDAGPU_SAH();

		//QMessageBox::about(NULL, "CUDA", QObject::tr("{%1}").arg(timeEllp));
		//QMessageBox::about(NULL, "CUDA1", QObject::tr("{%1}").arg(timeEllp1));
		QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);

		std::vector<CGeoSegment> Segs;
		int num = pixelY * pixelZ;
		for (int i = 0; i < num; i++)
		{
			if (oneShoots[4 * i] > 0.001 && oneShoots[4 * i] < INFINITY && oneShoots[4 * i + 1] > 0.001 && oneShoots[4 * i + 1] < INFINITY)
			{
				float startPt[3] = { AA.x, AA.y + (float)(i / pixelZ) * 0.05f, AA.z + (float)(i % pixelZ) * 0.05f };
				CGeoPoint3D pa(startPt[0] + 30.0f + oneShoots[4 * i], startPt[1], startPt[2]);
				CGeoPoint3D pb(startPt[0] + 30.0f + oneShoots[4 * i + 1], startPt[1], startPt[2]);
				CGeoSegment oneSeg(pa, pb);
				Segs.push_back(oneSeg);
			}
		}

		for (int i = pixelY * pixelZ; i < pixelY * pixelZ + pixelZ * pixelX; i++)
		{
			if (oneShoots[4 * i] > 0.001 && oneShoots[4 * i] < INFINITY && oneShoots[4 * i + 1] > 0.001 && oneShoots[4 * i + 1] < INFINITY)
			{
				float startPt[3] = { AA.x + (float)((i - pixelY * pixelZ) / pixelZ) * 0.05f, AA.y , AA.z + (float)((i - pixelY * pixelZ) % pixelZ) * 0.05f };
				CGeoPoint3D pa(startPt[0] + 60.0f, startPt[1] + oneShoots[4 * i], startPt[2]);
				CGeoPoint3D pb(startPt[0] + 60.0f, startPt[1] + oneShoots[4 * i + 1], startPt[2]);
				CGeoSegment oneSeg(pa, pb);
				Segs.push_back(oneSeg);
			}
		}

		for (int i = pixelY * pixelZ + pixelZ * pixelX; i < pixelY * pixelZ + pixelZ * pixelX + pixelX * pixelY; i++)
		{
			if (oneShoots[4 * i] > 0.001 && oneShoots[4 * i] < INFINITY && oneShoots[4 * i + 1] > 0.001 && oneShoots[4 * i + 1] < INFINITY)
			{
				float startPt[3] = { AA.x + (float)((i - pixelY * pixelZ - pixelZ * pixelX) / pixelY) * 0.05f, AA.y + (float)((i - pixelY * pixelZ - pixelZ * pixelX) % pixelY) * 0.05f, AA.z };
				CGeoPoint3D pa(startPt[0] + 90.0f, startPt[1], startPt[2] + oneShoots[4 * i]);
				CGeoPoint3D pb(startPt[0] + 90.0f, startPt[1], startPt[2] + oneShoots[4 * i + 1]);
				CGeoSegment oneSeg(pa, pb);
				Segs.push_back(oneSeg);
			}
		}

		testRenderSegments(Segs);

		delete[] oneShoots;
	}

}

void CAMToolsQiPlugin::OnFileSaveAs()
{
	QMessageBox::information(NULL, "CAMToolsPluginTest", "save as");

}

void CAMToolsQiPlugin::OnFileImport()
{
	QMessageBox::information(NULL, "CAMToolsPluginTest", "import");
}

void CAMToolsQiPlugin::OnSelectPoint()
{
	setSelectMode(select_mode_point);
}

void CAMToolsQiPlugin::OnSelectFace()
{

}

void CAMToolsQiPlugin::OnSelectEdge()
{

}

void CAMToolsQiPlugin::slotFileSet()
{
	//QMessageBox::information(NULL, tr("ddd"), tr("dd"));
	CDlgFileSet dlg_fileSet;
	dlg_fileSet.exec();
}

void CAMToolsQiPlugin::OnInit()
{
	camtools_plugin_ptr_ = this;

	vtkAxesActor* axesActor = vtkAxesActor::New();
	vtkOrientationMarkerWidget* widgetAxes = vtkOrientationMarkerWidget::New();
	widgetAxes->SetOrientationMarker(axesActor);

	widgetAxes->SetInteractor(renderer_->GetRenderWindow()->GetInteractor());
	widgetAxes->SetEnabled(1);
	widgetAxes->SetInteractive(0);

	//if (dockWidgetRight_)
	//{
	//	dockWidgetRight_->hide();
	//}

	if (renderer_)
	{
		renderer_->ResetCamera();
		//singleton<tool_path_doc>::get_instance()->set_renderer(renderer_);
	}
	//singleton<tool_path_doc>::get_instance()->set_renderer(renderer_);

	//重要初始化
	tree_view_model = new CAMToolsTreeModel();
	singleton<CAMToolsDispatcher>::get_instance()->init();
	setTreeViewModel();
	initInteractor();

	// 多线程初始化
	//creatSimuThread();
}

void CAMToolsQiPlugin::setTreeViewModel()
{
	//CAMToolsTreeModel* model = new CAMToolsTreeModel();
	tree_view_model->rootItem_ = singleton<CAMToolsDispatcher>::get_instance().get();
	if (treeViewWidget)
	{
		// 为所有树型控制节点赋值命令
		std::shared_ptr<command_visitor> v = std::make_shared<command_visitor>();
		singleton<CAMToolsDispatcher>::get_instance()->accept(v);
		treeViewWidget->setModel(tree_view_model);
	}
}

void CAMToolsQiPlugin::setSelectMode(select_mode _mode)
{
	vtkSmartPointer<vtkRenderWindow> renderWindow = renderer_->GetRenderWindow();
	if (!renderWindowInteractor)
	{
		renderWindowInteractor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
		renderWindowInteractor->SetRenderWindow(renderWindow);
	}

	if (!select_cell_style_)
	{
		select_cell_style_ = vtkSmartPointer<SelectCellInteractorStyle>::New();
		select_cell_style_->SetDefaultRenderer(renderer_);
		select_cell_style_->set_select_mode(_mode);

		renderWindowInteractor->SetInteractorStyle(select_cell_style_);
		renderWindowInteractor->Initialize();
		renderWindowInteractor->Start();
	}
	else
	{
		select_cell_style_->set_select_mode(_mode);
	}
}

void CAMToolsQiPlugin::initInteractor()
{

}

//void CAMToolsQiPlugin::creatSimuThread()
//{
//	QString _modelName = "测试";
//	QJsonObject _model_name;
//	simu_machine_ptr = std::make_shared<repository_machineTool_simuThread>(nullptr, _model_name);
//
//	connect(&(*simu_machine_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
//	connect(&(*simu_machine_ptr), SIGNAL(sendUpdateSignal_Tree()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdataTree()));
//
//	//simu_machine_ptr->set_mobile_matrixes(m_mobile_current_matrix);
//	simu_machine_ptr->start();
//}

void CAMToolsQiPlugin::slotNewWorkpiece()
{
	//CStringTranslator trans_tool;
	//robot_component* p = treeViewWidget->get_current_robot_component();
	//QString dir = QDir::currentPath();
	//QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
	//	QString::fromUtf8("导入模型文件..."), dir,
	//	QString::fromUtf8("STL文件(*.stl)"));
	//QString fileName = QFileInfo(path).fileName();
	//PTR_repository_workpiece r = std::make_shared<repository_workpiece>();
	//p->add_component(r);
	//r->import_stl_model(path);
	//r->set_name(trans_tool.QString_To_stdString(fileName));
	//setTreeViewModel();

	CStringTranslator trans_tool;

	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	if (!path.isEmpty())
	{
		InfoSetting _infos;
		_infos.model_path = trans_tool.QString_To_stdString(path);//std::string(path.toLocal8Bit());
		singleton<repository_machineNode_W>::get_instance()->fix_workpiece(_infos);
	}

	setTreeViewModel();
}

void CAMToolsQiPlugin::slotUpdateRender()
{
	renderer_ptr_->GetVTKWindow()->Render();
	emit sendUpdateDoneSignal();
}

void CAMToolsQiPlugin::slotAddRender(vtkActor_ptr _vtkPtr)
{
	renderer_ptr_->AddActor(_vtkPtr);
	//emit sendUpdateDoneSignal();
}

void CAMToolsQiPlugin::slotDeleteRender(vtkActor_ptr _vtkPtr)
{
	renderer_ptr_->RemoveActor(_vtkPtr);
	emit sendUpdateDoneSignal();
}

void CAMToolsQiPlugin::slotNewRobot()
{
	newRobotForm = new CFormNewRobot();
	
	connect(newRobotForm, SIGNAL(signal_NewRobotName(QString)), this, SLOT(slotNewRobot_back(QString)));

	newRobotForm->show();
}

void CAMToolsQiPlugin::slotNewRobot_back(QString _robotName)
{
	// 关闭对话框
	newRobotForm->close();

	// 获取对话框机器人名字
	QByteArray byteArr = _robotName.toLocal8Bit();
	std::string str = std::string(byteArr);

	robot_component* p = treeViewWidget->get_current_robot_component();

	PTR_repository_frame f = std::make_shared<repository_frame>();
	//获取父节点位姿设置给frame
	
	//获取父节点位姿设置给frame
	f->set_name(str + "机器人基坐标系");
	p->add_component(f);

	PTR_repository_robot r = std::make_shared<repository_robot>();
	r->set_name(str);
	f->add_component(r);
	r->initialize(*(f->get_global_transform_end()), _robotName);

	setTreeViewModel();
	
}

void CAMToolsQiPlugin::slotNewMobile()
{
	newMobileForm = new CFormNewMobile();

	connect(newMobileForm, SIGNAL(signal_NewMobileName(QString)), this, SLOT(slotNewMobile_back(QString)));

	newMobileForm->show();
}

void CAMToolsQiPlugin::slotNewMobile_back(QString _robotName)
{
	// 关闭对话框
	newMobileForm->close();

	robot_component* p = treeViewWidget->get_current_robot_component();
	PTR_repository_mobile r = std::make_shared<repository_mobile>();
	p->add_component(r);

	r->initialize(_robotName);

	// 在移动机器人下加一个坐标系
	std::vector<CRobotMatrix> flangeMs = r->getFlanges();
	for (int i = 0; i < flangeMs.size(); i++)
	{
		PTR_repository_frame f = std::make_shared<repository_frame>();
		f->set_name("移动底座法兰" + std::to_string(i));
		r->add_component(f);
		std::shared_ptr<CRobotMatrix> this_m = std::make_shared<CRobotMatrix>(flangeMs.at(i));
		f->set_frame_matrix(this_m);
	}
	
	// 更新显示树
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewCircum()
{
	PTR_repository_circum r = std::make_shared<repository_circum>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotCreateFixture()
{
	robot_component* p = treeViewWidget->get_current_robot_component();

	PTR_FormSetFix demon_set_ptr = std::make_shared<CFormSetFix>(nullptr, p);
	p->setDemonstrator(demon_set_ptr);
	p->showDemonstrator();
}

void CAMToolsQiPlugin::slotCreateTool()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	//PTR_repository_tool one_node = std::static_pointer_cast<repository_tool>(std::shared_ptr<robot_component>(p->shared_from_this()));

	PTR_FormSetTool demon_set_ptr = std::make_shared<CFormSetTool>(nullptr, p);
	p->setDemonstrator(demon_set_ptr);
	p->showDemonstrator();

	//one_node->create_tool(5.0, 100);
	// 
	//PTR_FormSetHandle demon_set_ptr = std::make_shared<CFormSetHandle>(nullptr, one_node);
	//one_node->setDemonstrator(demon_set_ptr);
	//one_node->showDemonstrator();
}

void CAMToolsQiPlugin::slotNewTool_Occ()
{

}

void CAMToolsQiPlugin::slotNewTool()
{
	//CStringTranslator trans_tool;
	//robot_component* p = treeViewWidget->get_current_robot_component();
	//QString dir = QDir::currentPath();
	//QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
	//	QString::fromUtf8("导入模型文件..."), dir,
	//	QString::fromUtf8("STL文件(*.stl)"));
	//PTR_repository_tool r = std::make_shared<repository_tool>();
	//QString fileName = QFileInfo(path).fileName();
	//r->set_name(trans_tool.QString_To_stdString(fileName));
	//p->add_component(r);
	//r->import_stl_model(path);
	//setTreeViewModel();

	PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(ptr_tool);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewTool_back(QString _robotName)
{

}

void CAMToolsQiPlugin::slotNewTools()
{
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromUtf8("导入刀具文件..."), dir,
		QString::fromUtf8("CSV文件(*.csv)"));

	CCsvTranslator_tool transTool(nullptr);
	std::vector<InfoSetting> toolInfos = transTool.read_infos(path);

	int num_tool = toolInfos.size();
	if (num_tool != 0)
	{
		singleton<repository_tools>::get_instance()->insert_tools(toolInfos);
	}
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewWorkpiece_back(QString _robotName)
{

}

void CAMToolsQiPlugin::slotNewFrame()
{
	PTR_repository_frame r = std::make_shared<repository_frame>();
	//std::shared_ptr<command_robot_move_line> c = std::make_shared<command_robot_move_line>(r.get());
	//r->set_command(c);
	//get_current_tree_component();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
	
}

void CAMToolsQiPlugin::slotNewFrameForFather()
{
	PTR_repository_frame r = std::make_shared<repository_frame>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	robot_component* parent_p = p->get_parent();
	parent_p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPath()
{

}

void CAMToolsQiPlugin::slotNewPointCloud()
{
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入点云文件..."), dir,
		QString::fromStdWString(L"点云文件(*.txt);;点云文件(*.xyz)"));

	if (!path.isNull())
	{
		PTR_repository_pointcloud r = std::make_shared<repository_pointcloud>();

		r->read_xyz_file(path);

		robot_component* p = treeViewWidget->get_current_robot_component();
		p->add_component(r);
		setTreeViewModel();
	}

}

void CAMToolsQiPlugin::slotActivePath()
{
	// 取消激活其它轨迹
	int num = singleton<repository_paths>::get_instance()->num_components();
	for (int i = 0; i <num; i++)
	{
		repository_path* pp = dynamic_cast<repository_path*>(&(*singleton<repository_paths>::get_instance()->component_n(i)));
		pp->inactive_simu_path();
	}

	// 激活当前的轨迹
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path* pp = dynamic_cast<repository_path*>(p);
	connect(tableView, SIGNAL(sendSimuLineId(int)), pp, SLOT(single_simu_path(int)));
	pp->active_simu_path();
}

void CAMToolsQiPlugin::slotInactivePath()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path* pp = dynamic_cast<repository_path*>(p);
	pp->inactive_simu_path();
}

void CAMToolsQiPlugin::slotStartPath()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path* pp = dynamic_cast<repository_path*>(p);

	pp->start_simu_path();
}

void CAMToolsQiPlugin::slotStopPath()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path* pp = dynamic_cast<repository_path*>(p);

	pp->stop_simu_path();
}

void CAMToolsQiPlugin::slotImportPathWorkpiece()
{
	CStringTranslator trans_tool;
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(nullptr, QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	repository_path_simuThread_Buffer::get_instance()->importWorkpiece(trans_tool.QString_To_stdString(path));
}

void CAMToolsQiPlugin::slotImportPathWorkblank()
{
	CStringTranslator trans_tool;
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(nullptr, QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	repository_path_simuThread_Buffer::get_instance()->importWorkblank(trans_tool.QString_To_stdString(path));
}

void CAMToolsQiPlugin::slotPathShow2D()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path_tool* pp = dynamic_cast<repository_path_tool*>(p);

	std::vector<PTR_GElement> _path_elements = pp->getAllElement();
	QtWidgetsPrintView2D* p_dlg = new QtWidgetsPrintView2D(_path_elements);
	p_dlg->showMaximized();
}

void CAMToolsQiPlugin::slotPathShow3D()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path_tool* pp = dynamic_cast<repository_path_tool*>(p);

	//std::vector<PTR_GElement> _path_elements = pp->getAllElement_afterRadiusCompensation();
	std::vector<GElement_Block> _path_elements = pp->getAllElement_afterRadiusCompensation();
	int num_elem = _path_elements.size();
	for (int i = 0; i < num_elem; i++)
	{
		GElement_Block one_block = _path_elements.at(i);

		int num = one_block.size();
		for (int j = 0; j < num; j++)
		{
			bool temp = one_block[j]->isShape();
			if (one_block[j]->isShape())
			{
				PTR_GShape r = std::dynamic_pointer_cast<CGShape>(one_block[j]);

				vtkRBG _rgb;
				vtkActor_ptr actor_elem;
				if (r->Status().isQuickLine)
				{
					_rgb.R = 255; _rgb.G = 0; _rgb.B = 0;
					actor_elem = r->CreatShape(_rgb.R, _rgb.G, _rgb.B);
				}
				else
				{
					actor_elem = r->CreatShape();
				}

				CAMToolsQiPlugin::renderer_ptr_->AddActor(actor_elem);
			}
		}
	}

	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
}

void CAMToolsQiPlugin::slotPathShow3D_total()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path_tool* pp = dynamic_cast<repository_path_tool*>(p);

	vtkAppendPolyData* appendData = vtkAppendPolyData::New();

	std::vector<PTR_GElement> _path_elements = pp->getAllElement();
	int num_elem = _path_elements.size();
	for (int i = 0; i < num_elem; i++)
	{
		bool temp = _path_elements[i]->isShape();
		if (_path_elements[i]->isShape())
		{
			PTR_GShape r = std::dynamic_pointer_cast<CGShape>(_path_elements[i]);

			r->CreatePolyShape(appendData);
		}
	}
	appendData->Update();

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(appendData->GetOutputPort());
	vtkSmartPointer<vtkActor> actor_ = vtkSmartPointer<vtkActor>::New();
	actor_->SetMapper(mapper);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(actor_);
	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();

	//slotPathShow3D();
	slotPathShow3D_total2();
}

void CAMToolsQiPlugin::slotPathShow3D_total2()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_path_tool* pp = dynamic_cast<repository_path_tool*>(p);

	vtkAppendPolyData* appendData = vtkAppendPolyData::New();

	//std::vector<PTR_GElement> _path_elements = pp->getAllElement_afterRadiusCompensation();
	std::vector<GElement_Block> _path_elements = pp->getAllElement_afterRadiusCompensation();

	int num_blocks = _path_elements.size();
	for (int j = 0; j < num_blocks; j++)
	{
		GElement_Block one_block = _path_elements.at(j);

		int num_elem = one_block.size();
		for (int i = 0; i < num_elem; i++)
		{
			bool temp = one_block[i]->isShape();
			if (one_block[i]->isShape())
			{
				PTR_GShape r = std::dynamic_pointer_cast<CGShape>(one_block[i]);

				r->CreatePolyShape(appendData);
			}
		}
		appendData->Update();
	}


	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(appendData->GetOutputPort());
	vtkSmartPointer<vtkActor> actor_ = vtkSmartPointer<vtkActor>::New();
	actor_->SetMapper(mapper);
	actor_->GetProperty()->SetColor(0, 255, 0);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(actor_);
	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();

	
	//slotPathShow3D();
}

void CAMToolsQiPlugin::slotRename()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	std::shared_ptr<CFormInterfaceBase> _dlg_ptr = std::make_shared<CFormRename>(nullptr, p);

	p->showDemonstrator(_dlg_ptr);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotDelete()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	robot_component* parent_p = p->get_parent();
	parent_p->remove_component(p);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotDeleteFromFather()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	robot_component* parent_p = p->get_parent();
	robot_component* grandparent_p = parent_p->get_parent();
	grandparent_p->remove_component(parent_p);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotDeleteAllTools()
{
	//robot_component* p = treeViewWidget->get_current_robot_component();
	//p->clear();

	singleton<repository_tools>::get_instance()->delete_tools();
	singleton<repository_tools>::get_instance()->unload_tools();
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotRemoveTool()
{
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(singleton<repository_machineNode_S_Buffer>::get_instance()->getCurrentActorTool());
}

void CAMToolsQiPlugin::slotRemoveHandle()
{
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(singleton<repository_machineNode_S_Buffer>::get_instance()->getCurrentActorHandle());
}

void CAMToolsQiPlugin::slotRemoveHandleE()
{
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(singleton<repository_machineNode_S_Buffer>::get_instance()->getCurrentActorHandleE());
}

void CAMToolsQiPlugin::slotRemoveVTK(vtkActor_ptr _signal)
{
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(_signal);
}

void CAMToolsQiPlugin::slotSetColor()
{
	//vtkRBG _color; _color.R = 1.0; _color.G = 0.0; _color.B = 0.0;
	QColor _qColor = QColorDialog::getColor(Qt::white);

	robot_component* p = treeViewWidget->get_current_robot_component();
	robot_module* pp = dynamic_cast<robot_module*>(p);
	vtkRBG _color; _color.R = (double)_qColor.red() / 255; _color.G = (double)_qColor.green() / 255; _color.B = (double)_qColor.blue() / 255;
	pp->set_model_color(_color);
	pp->update_module();
}

void CAMToolsQiPlugin::slotInputHaptic()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	
	PTR_FormHaptic demon_tool_ptr = std::make_shared<CFormHaptic>(nullptr, p);

	p->setDemonstrator(demon_tool_ptr);
	p->showDemonstrator();
}

void CAMToolsQiPlugin::slotCollisionDetection()
{
	robot_component* p = treeViewWidget->get_current_robot_component();

	std::shared_ptr<CFormObstacleSet> dialog_ptr = std::make_shared<CFormObstacleSet>(nullptr, p);

	p->setDemonstrator(dialog_ptr);
	p->showDemonstrator();
}

void CAMToolsQiPlugin::slotInputMobile()
{
	CFormSetMobile dialog;
	dialog.exec();
}

void CAMToolsQiPlugin::slotImportCircum()
{
	robot_component* p = treeViewWidget->get_current_robot_component();

	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));

	repository_circum* r = dynamic_cast<repository_circum*>(p);
	r->import_stl_model(path);
}

void CAMToolsQiPlugin::slotImportPart()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_machineNode* pp = dynamic_cast<repository_machineNode*>(p);

	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"STL文件(*.stl)"));
	//QByteArray byteArr = path.toLocal8Bit();
	//std::string str_path = std::string(byteArr);
	
	if (!path.isEmpty())
	{
		pp->import_stl_model(path);
	}
	
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotImportGCode()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_paths* pp = dynamic_cast<repository_paths*>(p);

	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入模型文件..."), dir,
		QString::fromStdWString(L"G代码文件(*.nc)"));

	//pp->import_stl_model(path);

	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartBase()
{
	PTR_repository_machineNodeBase r = std::make_shared<repository_machineNode_Base>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartX()
{
	PTR_repository_machineNodeX r = std::make_shared<repository_machineNode_X>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartY()
{
	PTR_repository_machineNodeY r = std::make_shared<repository_machineNode_Y>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartZ()
{
	PTR_repository_machineNodeZ r = std::make_shared<repository_machineNode_Z>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartA()
{
	PTR_repository_machineNodeA r = std::make_shared<repository_machineNode_A>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartB()
{
	PTR_repository_machineNodeB r = std::make_shared<repository_machineNode_B>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartC()
{
	PTR_repository_machineNodeC r = std::make_shared<repository_machineNode_C>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewPartS()
{
	//PTR_repository_machineNodeS r = std::make_shared<repository_machineNode_S>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(singleton<repository_machineNode_S>::get_instance());
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewFixture()
{
	PTR_repository_fixture r = std::make_shared<repository_fixture>();
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(r);
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotActivateTool()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->activate();
}

void CAMToolsQiPlugin::slotNewHandle()
{
	PTR_repository_handle ptr_handle = std::make_shared<repository_handle>();

	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(ptr_handle);

	setTreeViewModel();
	
	//PTR_FormSetHandle demon_set_ptr = std::make_shared<CFormSetHandle>(nullptr, &(*ptr_handle));

	//connect(&(*demon_set_ptr), SIGNAL(signal_NewHandle(InfoSetting)), this, SLOT(slotNewHandle_back(InfoSetting)));

	//demon_set_ptr->show();
	//ptr_handle->setDemonstrator(demon_set_ptr);
	//ptr_handle->showDemonstrator();
}

void CAMToolsQiPlugin::slotNewHandle_e()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(singleton<repository_handle_extension>::get_instance());
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotNewWorkpieceRaw()
{
	//robot_component* p = treeViewWidget->get_current_robot_component();
	//p->add_component(singleton<repository_workpiece>::get_instance());
	//setTreeViewModel();

	robot_component* p = treeViewWidget->get_current_robot_component();
	p->add_component(singleton<repository_machineNode_W>::get_instance());
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotDoMachineGCode()
{
	connect(&(*singleton<repository_machineTool>::get_instance()), SIGNAL(sendUpdateSignal()), &(*this), SLOT(slotUpdateRender()));
	singleton<repository_machineTool>::get_instance()->simulate_Start();

	//connect(&(*singleton<repository_machineTool>::get_instance()), SIGNAL(sendUpdateSignal()), &(*this), SLOT(slotUpdateRender()));
	//connect(&(*this), SIGNAL(sendStartSignal()), &(*singleton<repository_machineTool>::get_instance()), SLOT(simulate_inThread()));
	//connect(&(*this), SIGNAL(sendStopSignal()), &(*singleton<repository_machineTool>::get_instance()), SLOT(simulate_inThread()));
	//singleton<repository_machineTool>::get_instance()->moveToThread(&my_thread);//开辟子线程，将耗时类放入子线程中去
	//my_thread.start();
	//emit sendStartSignal();
}

void CAMToolsQiPlugin::slotPauseMachineGCode()
{
	singleton<repository_machineTool>::get_instance()->simulate_Pause();
}

void CAMToolsQiPlugin::slotStopMachineGCode()
{
	singleton<repository_machineTool>::get_instance()->simulate_Stop();
	emit sendStopSignal();
	//my_thread.quit();
	//my_thread.wait();//退出线程，并等待线程完成当前循环
}

void CAMToolsQiPlugin::slotOutputProject()
{
	//robot_component* p = treeViewWidget->get_current_robot_component();
	//repository_machineTool* pp = dynamic_cast<repository_machineTool*>(p);

	singleton<repository_machineTool>::get_instance()->projectOutput();
}

void CAMToolsQiPlugin::slotInputProject()
{
	singleton<repository_machineTool>::get_instance()->projectInput();
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotSetCoordRelation()
{
	//setCoordForm = new CFormSetMachineCoord(nullptr);
	//connect(setCoordForm, SIGNAL(signal_sendValue(CRobotParaEuler)), &(*singleton<repository_machineTool>::get_instance()), SLOT(slotSetMachineCoord(CRobotParaEuler)));
	//setCoordForm->show();
}

void CAMToolsQiPlugin::slotUpdataTree()
{
	setTreeViewModel();
}

void CAMToolsQiPlugin::slotComparePointcloudAndMesh()
{
	CStringTranslator trans_tool;

	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromStdWString(L"导入网格文件..."), dir,
		QString::fromStdWString(L"模型文件(*.stl)"));

	if (!path.isNull())
	{
		robot_component* p = treeViewWidget->get_current_robot_component();
		repository_pointcloud* pp = dynamic_cast<repository_pointcloud*>(p);

		CFCLObject inputobject;
		inputobject.loadModel(trans_tool.QString_To_stdString(path));

		Mesh mesh_in = inputobject.get_all_mesh();

		pp->InputMesh(mesh_in);
		pp->CompareMesh();
	}
}

void CAMToolsQiPlugin::slotPointCloudDelaunay()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_pointcloud* pp = dynamic_cast<repository_pointcloud*>(p);
	pp->delaunayTriangulate();
}

void CAMToolsQiPlugin::slotTranslate()
{
	robot_component* p = treeViewWidget->get_current_robot_component();
	repository_pointcloud* pp = dynamic_cast<repository_pointcloud*>(p);
	CRobotMatrix _M;
	//_M.SetRobotMatrix(-53.632, 68.358, 0, 180, 0, 0);
	_M.SetRobotMatrix(53.632, 68.358, 0, 180, 0, 0);
	//_M.SetRobotMatrix(0.0, 80.0, 0, 180, 0, 0);
	//_M.SetRobotMatrix(50, -60, -14.6, 0, 0, 0);
	//_M.SetRobotMatrix(50, 60, 0.0, 180, 0, 0);
	pp->transPointCloud(_M);
}

void CAMToolsQiPlugin::testRenderBVH(cuda::GBVHNode* oneNode)
{
	int numberpoints = 8;

	vtkSmartPointer<vtkActor> res_actor = vtkActor::New();

	double ax = oneNode->box_min.x; double ay = oneNode->box_min.y; double az = oneNode->box_min.z;
	double bx = oneNode->box_max.x; double by = oneNode->box_max.y; double bz = oneNode->box_max.z;

	float x[8][3] = { { ax, ay, az }, { bx, ay, az }, { bx, ay, bz }, { ax, ay, bz }, { ax, by, az }, { bx, by, az }, { bx, by, bz }, { ax, by, bz } };

	//4个面片，每个面片由3个点构成
	vtkIdType pts[6][4] = { { 0, 1, 2, 3 }, { 4, 5, 6, 7 }, { 2, 3, 7, 6 }, { 1, 0, 4, 5 }, { 0, 4, 7, 3 }, { 1, 2, 6, 5 } };
	//concrete dataset represents vertices, lines, polygons, and triangle strips，   这是文档里的描述，已经比较清楚了。
	vtkSmartPointer<vtkPolyData> cube = vtkSmartPointer<vtkPolyData>::New();
	//这个用来保存，我们所说的 点之间的拓扑结构，因为根据VTK的流程 ，我们必须这么做，一步步打包。
	vtkSmartPointer<vtkCellArray> polys = vtkSmartPointer<vtkCellArray>::New();
	//这个是关于颜色的属性值，在这里不做重点介绍。
	vtkSmartPointer<vtkFloatArray> scalars = vtkSmartPointer<vtkFloatArray>::New();
	//还是同样的道理，因为我们是用自己定义的点，不是用VTK里面的 vtksphere,vtkcone等 source，所以必须把点放到vtkPoints里
	vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
	//把我们定义好的点，放到points里，这里的i 才是真正的索引，如果我们的循环从i=8开始
	//真正的点的索引，以及cell中引用的，将会跟这个索引一致

	//对点进行编码，按照0 1 2 3
	for (int i = 0; i < numberpoints; i++)//将点出入到点集容器中
	{
		points->InsertPoint(i, x[i]);
	}
	//插入点的拓扑结构，

	//6个面片，每个面片由4个点
	for (int i = 0; i < 6; i++)
	{
		polys->InsertNextCell(4, pts[i]);
	}
	for (int i = 0; i < 8; i++)
	{
		scalars->InsertTuple1(i, i);
	}
	//接下来就开始了VTK的pipeline流程。
	cube->SetPoints(points);
	cube->SetPolys(polys);
	cube->GetPointData()->SetScalars(scalars);

	////以前photoshop的时候画一个立方体，会在周围再画上边框，这样会感觉更饱满一些。。。
	//vtkSmartPointer<vtkExtractEdges> extract = vtkSmartPointer<vtkExtractEdges>::New();
	//extract->SetInputData(cube);
	//vtkSmartPointer<vtkPolyDataMapper> mapEdges = vtkSmartPointer<vtkPolyDataMapper>::New();
	//mapEdges->SetInputConnection(extract->GetOutputPort());
	//mapEdges->SetScalarVisibility(0);
	//vtkActor* edgeActor = vtkActor::New();
	//edgeActor->SetMapper(mapEdges);
	//edgeActor->VisibilityOn();

	vtkSmartPointer<vtkPolyDataMapper> cubeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	cubeMapper->SetInputData(cube);
	cubeMapper->SetScalarRange(0, 1);

	//res_actor->SetPosition(ax, ay, az);
	res_actor->SetMapper(cubeMapper);
	res_actor->GetProperty()->SetOpacity(0.3);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(res_actor);

	if (oneNode->left_ != nullptr)
	{
		testRenderBVH(oneNode->left_);
	}

	if (oneNode->right_ != nullptr)
	{
		testRenderBVH(oneNode->right_); 
	}
}


void CAMToolsQiPlugin::testRenderSegments(std::vector<CGeoSegment>& inOutSegs)
{
	int num_all_segs = inOutSegs.size();
	if (num_all_segs > 0)
	{
		vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
		vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
		colors->SetNumberOfComponents(3);
		unsigned char red[3] = { 255, 0, 255 };

		//// step1:先把所有的放入点的集合中
		//   必须先设置集合大小
		all_points->SetNumberOfPoints(num_all_segs * 2);

		int id_counter = 0;
		for (int k = 0; k < num_all_segs; k++)
		{
			CGeoPoint3D p0 = inOutSegs[k].getStartPt();
			CGeoPoint3D p1 = inOutSegs[k].getEndPt();
			all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
			id_counter++;
			all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
			id_counter++;
		}

		//// step2:再把line作为数据单元放到cell的集合中
		all_lines->SetNumberOfCells(num_all_segs);
		for (int i = 0; i < num_all_segs; i++)
		{
			vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
			line->GetPointIds()->SetId(0, 2 * i);
			line->GetPointIds()->SetId(1, 2 * i + 1);
			all_lines->InsertNextCell(line);
		}

		//创建vtkPolyData
		vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
		polydata->SetPoints(all_points);//指定数据集的几何结构
		polydata->SetLines(all_lines);
		//colors->InsertNextTypedTuple(red);

		//vtkUnsignedCharArray* colors1 = vtkUnsignedCharArray::New();
		//colors1->SetNumberOfComponents(1);
		//colors1->SetName("Colors");
		//colors1->InsertNextTypedTuple(red);
		//polydata->GetCellData()->SetScalars(colors1);

		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputData(polydata);

		vtkSmartPointer<vtkActor> actor_ = vtkActor::New();
		actor_->GetProperty()->SetColor(0, 0, 1);
		actor_->GetProperty()->SetPointSize(5);
		actor_->SetMapper(mapper);

		CAMToolsQiPlugin::renderer_ptr_->AddActor(actor_);
		CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
	}
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
///                             测试程序
/////////////////////////////////////////////////////////////////////////////////////////////////////

void CAMToolsQiPlugin::slotTestCudaMultiThread()
{
	int num_model = repository_mesh_Buffer::get_instance()->number();
	// 显示模型个数
	QString qs_num = QString::number(num_model);

	QMessageBox::information(nullptr, QString::fromLocal8Bit("model number"), qs_num);

	cuda::openCUDAGPU();

	QDateTime startTime = QDateTime::currentDateTime();

	float _inErr = 0.05;

	std::vector<float*> output_results;

	int a = repository_mesh_Buffer::get_instance()->number();
	for (int i = 0; i< a; i++)
	{
		float _inErr = 0.05f;
		GVec AA = repository_mesh_Buffer::get_instance()->result_meshes[i]->box.AA;
		GVec BB = repository_mesh_Buffer::get_instance()->result_meshes[i]->box.BB;
		AA.x = (AA.x >= 0) ? (float)ceil(AA.x / _inErr) * _inErr : (float)floor(AA.x / _inErr) * _inErr;
		AA.y = (AA.y >= 0) ? (float)ceil(AA.y / _inErr) * _inErr : (float)floor(AA.y / _inErr) * _inErr;
		AA.z = (AA.z >= 0) ? (float)ceil(AA.z / _inErr) * _inErr : (float)floor(AA.z / _inErr) * _inErr;
		BB.x = (BB.x >= 0) ? (float)ceil(BB.x / _inErr) * _inErr : (float)floor(BB.x / _inErr) * _inErr;
		BB.y = (BB.y >= 0) ? (float)ceil(BB.y / _inErr) * _inErr : (float)floor(BB.y / _inErr) * _inErr;
		BB.z = (BB.z >= 0) ? (float)ceil(BB.z / _inErr) * _inErr : (float)floor(BB.z / _inErr) * _inErr;
		int pixelX = (int)((BB.x - AA.x) / _inErr);
		int pixelY = (int)((BB.y - AA.y) / _inErr);
		int pixelZ = (int)((BB.z - AA.z) / _inErr);
		int numAllPixels = pixelY * pixelZ + pixelX * pixelZ + pixelX * pixelY;

		QDateTime startTime = QDateTime::currentDateTime();

		float* oneShoots = new float[numAllPixels * 4];

		output_results.push_back(oneShoots);
	}

	int startId = 0; 

	while (repository_mesh_Buffer::get_instance()->number() > 0)
	{
		int a = repository_mesh_Buffer::get_instance()->number();

		cuda::raysTrace_MultiThread(startId, output_results, repository_mesh_Buffer::get_instance()->result_meshes, 0.05);

		startId = startId + num_streams;
	}

	cuda::closeCUDAGPU();

	// 记录时间终止
	QDateTime endTime = QDateTime::currentDateTime();
	// 计算时间差（毫秒）
	qint64 intervalTimeMS = startTime.msecsTo(endTime);
	// 显示时间
	QString time_interval = QString::number(intervalTimeMS);

	QMessageBox::information(nullptr, "时间ms", time_interval + " ms");

	////////////////////////////////////////////////////////////////////////////////////////

	int num = output_results.size();

}

void CAMToolsQiPlugin::slotGetInfo(QString _info)
{
	QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), _info);
}

//////////////////////////////////////////////////////////////////////////
// 模板声明和定义分离
//
// 重要！见下方！每一种需要使用的类型都必须在此显式实例化，否则链接错误
////////////////////////////////////////////////////////////////////////
template<typename T>
T* CAMToolsQiPlugin::get_current_tree_component()
{
	if (treeViewWidget)
	{
		if (T* res = dynamic_cast<T*>(treeViewWidget->get_current_robot_component()))
		{
			return res;
		}
		else
		{
			return nullptr;
		}
	}
	else
	{
		return nullptr;
	}
}

template repository_station* CAMToolsQiPlugin::get_current_tree_component<repository_station>();
// 
//template robot_move_segment* CAMToolsQiPlugin::get_current_tree_component<robot_move_segment>();
//template tool_path_program* CAMToolsQiPlugin::get_current_tree_component<tool_path_program>();
//template part_model_base* CAMToolsQiPlugin::get_current_tree_component<part_model_base>();
//template robot_target_base* CAMToolsQiPlugin::get_current_tree_component<robot_target_base>();
//template part_frame* CAMToolsQiPlugin::get_current_tree_component<part_frame>();
//template robot* CAMToolsQiPlugin::get_current_tree_component<robot>();
//template robot_target_joint_composite* CAMToolsQiPlugin::get_current_tree_component<robot_target_joint_composite>();
//template robot_frange_composite* CAMToolsQiPlugin::get_current_tree_component<robot_frange_composite>();
//template robot_frange_composite_linear_rail* CAMToolsQiPlugin::get_current_tree_component<robot_frange_composite_linear_rail>();
//template robot_robroot_composite* CAMToolsQiPlugin::get_current_tree_component<robot_robroot_composite>();
//template robot_robroot_composite_linear_rail* CAMToolsQiPlugin::get_current_tree_component<robot_robroot_composite_linear_rail>();
//template robot_linear_rail* CAMToolsQiPlugin::get_current_tree_component<robot_linear_rail>();
//template robot_move_base* CAMToolsQiPlugin::get_current_tree_component<robot_move_base>();
//template tool_path_generator_base* CAMToolsQiPlugin::get_current_tree_component<tool_path_generator_base>();
//template robot_target_tcp* CAMToolsQiPlugin::get_current_tree_component<robot_target_tcp>();
//template robot_target_joint* CAMToolsQiPlugin::get_current_tree_component<robot_target_joint>();




	////////////////////////////////////////////////////////////////////////////////////
	//                                 简单重建测试
	////////////////////////////////////////////////////////////////////////////////////
	//QMessageBox::information(NULL, "CAMToolsPluginTest", "open");
	//std::vector<double> points = { 0.75816742, 0.24371858, 0.92870883,
	//						   0.12689219, 0.06034812, 0.53746581,
	//						   0.88915805, 0.24796188, 0.27345906,
	//						   0.91783859, 0.69470075, 0.28810121,
	//						   0.23865371, 0.70646204, 0.07248404,
	//						   0.55374917, 0.52939551, 0.81973793,
	//						   0.81546199, 0.37344253, 0.96196011,
	//						   0.61142366, 0.11634092, 0.10327177,
	//						   0.92806606, 0.04172719, 0.33958352,
	//						   0.62684985, 0.6717684 , 0.81939159 };
	//std::vector<int> connectivity = SimpleDelaunay::compute<3>(points);
	//int a = 0;

	////////////////////////////////////////////////////////////////////////////////////
	//                                 球形测试
	////////////////////////////////////////////////////////////////////////////////////
	//// （1）放在类前作为全局
	//#include <CGAL/Installation/internal/disable_deprecation_warnings_and_errors.h>
	//#include <CGAL/Surface_mesh_default_triangulation_3.h>
	//#include <CGAL/Complex_2_in_triangulation_3.h>
	//#include <CGAL/make_surface_mesh.h>
	//#include <CGAL/Implicit_surface_3.h>
	//#include <CGAL/IO/facets_in_complex_2_to_triangle_mesh.h>
	//#include <CGAL/Surface_mesh.h>
	//#include <fstream>
	//// default triangulation for Surface_mesher
	//typedef CGAL::Surface_mesh_default_triangulation_3 Tr;
	//// c2t3
	//typedef CGAL::Complex_2_in_triangulation_3<Tr> C2t3;
	//typedef Tr::Geom_traits GT;
	//typedef GT::Sphere_3 Sphere_3;
	//typedef GT::Point_3 Point_3;
	//typedef GT::FT FT;
	//typedef FT(*Function)(Point_3);
	//typedef CGAL::Implicit_surface_3<GT, Function> Surface_3;
	//typedef CGAL::Surface_mesh<Point_3> Surface_mesh;
	//FT sphere_function(Point_3 p) {
	//	const FT x2 = p.x() * p.x(), y2 = p.y() * p.y(), z2 = p.z() * p.z();
	//	return x2 + y2 + z2 - 1;
	//}

	//// （2）以下内容留在此处
	//Tr tr;            // 3D-Delaunay triangulation
	//C2t3 c2t3(tr);    // 2D-complex in 3D-Delaunay triangulation
	//// defining the surface
	//Surface_3 surface(sphere_function,             // pointer to function
	//	Sphere_3(CGAL::ORIGIN, 2.)); // bounding sphere
	//// Note that "2." above is the *squared* radius of the bounding sphere!
	//// defining meshing criteria
	//CGAL::Surface_mesh_default_criteria_3<Tr> criteria(30.,  // angular bound
	//	0.1,  // radius bound
	//	0.1); // distance bound
	//// meshing surface
	//CGAL::make_surface_mesh(c2t3, surface, criteria, CGAL::Non_manifold_tag());
	//Surface_mesh sm;
	//CGAL::facets_in_complex_2_to_triangle_mesh(c2t3, sm);
	//std::ofstream out("sphere.off");
	//out << sm << std::endl;

	////////////////////////////////////////////////////////////////////////////////////
	//                                 点云重建测试（1）
	////////////////////////////////////////////////////////////////////////////////////
	//#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
	//#include <CGAL/Polyhedron_3.h>
	//#include <CGAL/poisson_surface_reconstruction.h>
	//#include <CGAL/IO/read_points.h>
	//#include <vector>
	//#include <fstream>
	//// Types
	//typedef CGAL::Exact_predicates_inexact_constructions_kernel Kernel;
	//typedef Kernel::Point_3 Point;
	//typedef Kernel::Vector_3 Vector;
	//typedef std::pair<Point, Vector> Pwn;
	//typedef CGAL::Polyhedron_3<Kernel> Polyhedron;

	//std::vector<Pwn> points;
	//if (!CGAL::IO::read_points(CGAL::data_file_path("kitten.xyz"), std::back_inserter(points),
	//	CGAL::parameters::point_map(CGAL::First_of_pair_property_map<Pwn>())
	//	.normal_map(CGAL::Second_of_pair_property_map<Pwn>())))
	//{
	//	std::cerr << "Error: cannot read input file!" << std::endl;
	//}
	//Polyhedron output_mesh;
	//double average_spacing = CGAL::compute_average_spacing<CGAL::Sequential_tag>
	//	(points, 6, CGAL::parameters::point_map(CGAL::First_of_pair_property_map<Pwn>()));
	//if (CGAL::poisson_surface_reconstruction_delaunay
	//(points.begin(), points.end(),
	//	CGAL::First_of_pair_property_map<Pwn>(),
	//	CGAL::Second_of_pair_property_map<Pwn>(),
	//	output_mesh, average_spacing))
	//{
	//	std::ofstream out("kitten_poisso.off");
	//	out << output_mesh;
	//}


	////////////////////////////////////////////////////////////////////////////////////
	//                                 点云重建测试（2）
	////////////////////////////////////////////////////////////////////////////////////
	//
 //   std::string _path = "D6.STL";
 //   std::string _path2 = "D6_output1.STL";
 //   CGAL_model_STL oneStl;
 //   oneStl.read_stl2(_path);
 //   oneStl.write_stl2(_path2);

 //   K::Point_3 _p(0, 0, 0);
 //   K::Vector_3 _v(1, 0, 0);
 //   CGAL_plane _plane(_p, _v);
 //   oneStl.intersect_with_plane(_plane);
 //   CGAL_model_STL cliped_model = oneStl.clip_by_plane(_plane);
	//CGeoPointSet pts = cliped_model.extract_vertexes();

	//***********************************保存文件************************************
	//if (!CGAL::IO::write_XYZ(outputFile, res_points)) {
	//	std::cerr << "Error: cannot save file " << outputFile << std::endl;
	//}

//cliped_model.write_stl2("D6_output2.STL");

	////////////////////////////////////////////////////////////////////////////////////
	//                                 三角剖分测试(泊松)
	////////////////////////////////////////////////////////////////////////////////////

	////#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
	////#include <CGAL/Polyhedron_3.h>
	////#include <CGAL/poisson_surface_reconstruction.h>
	////#include <CGAL/Surface_mesh.h>

	//////IO
	////#include <CGAL/IO/read_points.h>
	////#include <CGAL/IO/write_points.h>

	//////可视化
	////#include <CGAL/draw_point_set_3.h>
	////#include <CGAL/draw_triangulation_2.h>
	////#include <CGAL/draw_surface_mesh.h>
	////#include <CGAL/draw_polyhedron.h>

	//////标准文件
	////#include <iostream>
	////#include <vector>

	////using Kernel = CGAL::Exact_predicates_inexact_constructions_kernel;		//内核
	////using FT = Kernel::FT;
	//////using Point = Kernel::Point_2;		//内核中的点类型
	////using Point = Kernel::Point_3;
	//////using Segment = Kernel::Segment_2;      //内核中的段类型
	////using Vector = Kernel::Vector_3;
	////using Pwn = std::pair<Point, Vector>;   //点与矢量匹配对
	////using Polygon_2 = CGAL::Polygon_2<Kernel>;
	////using Polyhedron = CGAL::Polyhedron_3<Kernel>;      //多面体类型
	//////using Mesh = CGAL::Surface_mesh<Point>;

	////**********************************获取数据***************************************
	//const std::string input_filename = "kitten.xyz";        //输入数据路径
	//const std::string output_filename = "xxxkitten.ply";        //输出数据路径

	//std::vector<Pwn> points;
	//if (!CGAL::IO::read_points(input_filename,
	//	std::back_inserter(points),
	//	CGAL::parameters::point_map(CGAL::First_of_pair_property_map<Pwn>())
	//	.normal_map(CGAL::Second_of_pair_property_map<Pwn>())))
	//{
	//	std::cerr << "Error: cannot read file data" << std::endl;
	//}

	////******************************泊松曲面重建算法********************************
	//Polyhedron output_mesh;
	//double average_spacing = CGAL::compute_average_spacing<CGAL::Sequential_tag>
	//	(points, 6, CGAL::parameters::point_map(CGAL::First_of_pair_property_map<Pwn>()));

	//if (!CGAL::poisson_surface_reconstruction_delaunay
	//(points.begin(), points.end(),
	//	CGAL::First_of_pair_property_map<Pwn>(),
	//	CGAL::Second_of_pair_property_map<Pwn>(),
	//	output_mesh, average_spacing))
	//{
	//	std::cerr << "泊松曲面重建失败！" << std::endl;
	//}

	//// **********************************保存数据**************************************
	//std::ofstream output_file(output_filename, std::ios_base::binary);
	//CGAL::IO::set_binary_mode(output_file);
	//CGAL::IO::write_PLY(output_file, output_mesh);
	//output_file.close();

	////***********************************可视化*****************************************
	//CGAL::draw(output_mesh, "Windows");

	//std::cout << "计算成功!!!" << std::endl;

	////////////////////////////////////////////////////////////////////////////////////
	//                                 三角剖分测试(前进)
	////////////////////////////////////////////////////////////////////////////////////

	////#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
	////#include <CGAL/Polyhedron_3.h>
	////#include <CGAL/poisson_surface_reconstruction.h>
	////#include <CGAL/Surface_mesh.h>

	//////IO
	////#include <CGAL/IO/read_points.h>
	////#include <CGAL/IO/write_points.h>

	//////可视化
	////#include <CGAL/draw_point_set_3.h>
	////#include <CGAL/draw_triangulation_2.h>
	////#include <CGAL/draw_surface_mesh.h>
	////#include <CGAL/draw_polyhedron.h>

	//////标准文件
	////#include <iostream>
	////#include <vector>

	////using Kernel = CGAL::Exact_predicates_inexact_constructions_kernel;		//内核
	////using FT = Kernel::FT;
	//////using Point = Kernel::Point_2;		//内核中的点类型
	////using Point = Kernel::Point_3;
	//////using Segment = Kernel::Segment_2;      //内核中的段类型
	////using Vector = Kernel::Vector_3;
	////using Pwn = std::pair<Point, Vector>;   //点与矢量匹配对
	////using Polygon_2 = CGAL::Polygon_2<Kernel>;
	////using Polyhedron = CGAL::Polyhedron_3<Kernel>;      //多面体类型
	//////using Mesh = CGAL::Surface_mesh<Point>;

	////**********************************获取数据***************************************
	//const std::string input_filename = "cube.xyz";        //输入数据路径
	//const std::string output_filename = "xxxkitten.ply";        //输出数据路径

	//std::vector<Point> points;
	//CGAL::IO::read_points(input_filename, std::back_inserter(points), CGAL::parameters::use_binary_mode(false));

	////******************************泊松曲面重建算法********************************
	//std::vector<Facet> facets;
	//CGAL::advancing_front_surface_reconstruction(points.begin(), points.end(), std::back_inserter(facets));

	////**********************************保存数据**************************************
	// // copy points for random access
	//std::vector<Point> vertices;
	//vertices.reserve(points.size());
	//std::copy(points.begin(), points.end(), std::back_inserter(vertices));
	//CGAL::Surface_mesh<Point> output_mesh;
	//CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(vertices, facets, output_mesh);
	//std::ofstream f(output_filename);
	//f << output_mesh;
	//f.close();

	////////////////////////////////////////////////////////////////////////////////////
	//                                  扫掠体
	////////////////////////////////////////////////////////////////////////////////////

	//CGAL_model_STL stl_tool;
	//stl_tool.read_stl("D6.STL");
	//InfoPosMachineToolBlock _toolpath;
	//InfoPosMachineTool a0; a0.info[0] = 0.0; a0.info[1] = 0; a0.info[2] = 0; a0.info[3] = 0; a0.info[4] = 0; a0.info[5] = 1;
	//InfoPosMachineTool a1; a1.info[0] = 1.0; a1.info[1] = 0; a1.info[2] = 0; a1.info[3] = 0; a1.info[4] = 0; a1.info[5] = 1;
	//InfoPosMachineTool a2; a2.info[0] = 2.0; a2.info[1] = 0; a2.info[2] = 0; a2.info[3] = 0; a2.info[4] = 0; a2.info[5] = 1;
	//InfoPosMachineTool a3; a3.info[0] = 3.0; a3.info[1] = 0; a3.info[2] = 0; a3.info[3] = 0; a3.info[4] = 0; a3.info[5] = 1;
	//InfoPosMachineTool a4; a4.info[0] = 4.0; a4.info[1] = 0; a4.info[2] = 0; a4.info[3] = 0; a4.info[4] = 0; a4.info[5] = 1;
	//InfoPosMachineTool a5; a5.info[0] = 5.0; a5.info[1] = 0; a5.info[2] = 0; a5.info[3] = 0; a5.info[4] = 0; a5.info[5] = 1;
	//InfoPosMachineTool a6; a6.info[0] = 6.0; a6.info[1] = 0; a6.info[2] = 0; a6.info[3] = 0; a6.info[4] = 0; a6.info[5] = 1;
	//InfoPosMachineTool a7; a7.info[0] = 7.0; a7.info[1] = 0; a7.info[2] = 0; a7.info[3] = 0; a7.info[4] = 0; a7.info[5] = 1;
	//InfoPosMachineTool a8; a8.info[0] = 8.0; a8.info[1] = 0; a8.info[2] = 0; a8.info[3] = 0; a8.info[4] = 0; a8.info[5] = 1;
	//InfoPosMachineTool a9; a9.info[0] = 9.0; a9.info[1] = 0; a9.info[2] = 0; a9.info[3] = 0; a9.info[4] = 0; a9.info[5] = 1;
	//InfoPosMachineTool a10; a10.info[0] = 10.0; a10.info[1] = 0; a10.info[2] = 0; a10.info[3] = 0; a10.info[4] = 0; a10.info[5] = 1;
	//_toolpath.one_block.push_back(a0);
	//_toolpath.one_block.push_back(a1);
	//_toolpath.one_block.push_back(a2);
	//_toolpath.one_block.push_back(a3);
	//_toolpath.one_block.push_back(a4);
	//_toolpath.one_block.push_back(a5);
	//_toolpath.one_block.push_back(a6);
	//_toolpath.one_block.push_back(a7);
	//_toolpath.one_block.push_back(a8);
	//_toolpath.one_block.push_back(a9);
	//_toolpath.one_block.push_back(a10);
	//
	//Mesh aa = stl_tool.sweep(_toolpath);

	////////////////////////////////////////////////////////////////////////////////////
	//                                  测试扫掠体(成功)
	////////////////////////////////////////////////////////////////////////////////////

//QString tool_path = "D6.STL";
//PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();
//vtkActor_ptr tool_vtkptr = ptr_tool->import_stl_model_without_refresh(tool_path);
//
//InfoPosMachineToolBlock _toolpath;
//InfoPosMachineTool a0; a0.info[0] = 0.0; a0.info[1] = 0; a0.info[2] = 0; a0.info[3] = 0; a0.info[4] = 0; a0.info[5] = 1;
//InfoPosMachineTool a1; a1.info[0] = 1.0; a1.info[1] = 0; a1.info[2] = 0; a1.info[3] = 0; a1.info[4] = 0; a1.info[5] = 1;
//InfoPosMachineTool a2; a2.info[0] = 2.0; a2.info[1] = 0; a2.info[2] = 0; a2.info[3] = 0; a2.info[4] = 0; a2.info[5] = 1;
//InfoPosMachineTool a3; a3.info[0] = 3.0; a3.info[1] = 0; a3.info[2] = 0; a3.info[3] = 0; a3.info[4] = 0; a3.info[5] = 1;
//InfoPosMachineTool a4; a4.info[0] = 4.0; a4.info[1] = 0; a4.info[2] = 0; a4.info[3] = 0; a4.info[4] = 0; a4.info[5] = 1;
//InfoPosMachineTool a5; a5.info[0] = 5.0; a5.info[1] = 0; a5.info[2] = 0; a5.info[3] = 0; a5.info[4] = 0; a5.info[5] = 1;
//InfoPosMachineTool a6; a6.info[0] = 6.0; a6.info[1] = 0; a6.info[2] = 0; a6.info[3] = 0; a6.info[4] = 0; a6.info[5] = 1;
//InfoPosMachineTool a7; a7.info[0] = 7.0; a7.info[1] = 0; a7.info[2] = 0; a7.info[3] = 0; a7.info[4] = 0; a7.info[5] = 1;
//InfoPosMachineTool a8; a8.info[0] = 8.0; a8.info[1] = 0; a8.info[2] = 0; a8.info[3] = 0; a8.info[4] = 0; a8.info[5] = 1;
//InfoPosMachineTool a9; a9.info[0] = 9.0; a9.info[1] = 0; a9.info[2] = 0; a9.info[3] = 0; a9.info[4] = 0; a9.info[5] = 1;
//InfoPosMachineTool a10; a10.info[0] = 10.0; a10.info[1] = 0; a10.info[2] = 0; a10.info[3] = 0; a10.info[4] = 0; a10.info[5] = 1;
//_toolpath.one_block.push_back(a0);
//_toolpath.one_block.push_back(a1);
//_toolpath.one_block.push_back(a2);
//_toolpath.one_block.push_back(a3);
//_toolpath.one_block.push_back(a4);
//_toolpath.one_block.push_back(a5);
//_toolpath.one_block.push_back(a6);
//_toolpath.one_block.push_back(a7);
//_toolpath.one_block.push_back(a8);
//_toolpath.one_block.push_back(a9);
//_toolpath.one_block.push_back(a10);
//
//// 记录时间开始
//QDateTime startTime = QDateTime::currentDateTime();
//
//std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();
//vtkActor_ptr blank_actor = ptr_tool->create_tool_sweep_dexel(75, _toolpath, res_dex);
//
//// 记录时间终止
//QDateTime endTime = QDateTime::currentDateTime();
//// 计算时间差（毫秒）
//qint64 intervalTimeMS = startTime.msecsTo(endTime);
//// 显示时间
//QString time_interval = QString::number(intervalTimeMS);
//QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);
//
//renderer_ptr_->AddActor(blank_actor);
//slotUpdateRender();

	////////////////////////////////////////////////////////////////////////////////////
	//                                  网格简化
	////////////////////////////////////////////////////////////////////////////////////

	//// -----------------------------------读取数据-----------------------------------------
	//const std::string filename = "eight.off";
	//Triangle_mesh mesh;
	//if (!CGAL::IO::read_polygon_mesh(filename, mesh) ||
	//	CGAL::is_empty(mesh) || !CGAL::is_triangle_mesh(mesh))
	//{
	//	std::cerr << "Invalid input file." << std::endl;
	//}

	//std::cout << "网格点数量: " << mesh.num_vertices() <<
	//	",网格面片数量: " << mesh.num_faces() << std::endl;

	//// -----------------------------------网格简化-----------------------------------------
	//std::vector<K::Point_3> anchors;
	//std::vector<std::array<std::size_t, 3> > triangles;
	//bool is_manifold = VSA::approximate_triangle_mesh(mesh,
	//	CGAL::parameters::seeding_method(VSA::HIERARCHICAL). // 分级种子
	//	max_number_of_proxies(200). // 最大代理种子数量
	//	number_of_iterations(30). // 聚类迭代次数
	//	anchors(std::back_inserter(anchors)). // 锚点
	//	triangles(std::back_inserter(triangles))); // 三角形索引

	//std::cout << "锚点数量: " << anchors.size() << std::endl;
	//std::cout << "三角形数量: " << triangles.size() << std::endl;

	//// -----------------------------------保存数据-----------------------------------------
	//if (is_manifold) {
	//	std::cout << "符合二维流形条件..." << std::endl;
	//	// 从无序（汤）网格转换为表面网格
	//	PMP::orient_polygon_soup(anchors, triangles);
	//	Triangle_mesh output;
	//	PMP::polygon_soup_to_polygon_mesh(anchors, triangles, output);
	//	if (CGAL::is_closed(output) && (!PMP::is_outward_oriented(output)))
	//		PMP::reverse_face_orientations(output);
	//	std::ofstream out("eight_output.off");
	//	out << output;
	//	out.close();
	//}

	//std::cout << "计算成功！" << std::endl;

	////////////////////////////////////////////////////////////////////////////////////
	//                                  并行计算加工测试
	////////////////////////////////////////////////////////////////////////////////////

 //   bool m_if_simu   = true;
	//int cur_tool_id  = 0;
	//int path_tool_id = 0;
	//int path_counter = 0;

	//// 得到轨迹
	//robot_component* p = treeViewWidget->get_current_robot_component();
	//repository_path* pp = dynamic_cast<repository_path*>(p);
	//std::vector<InfoPosMachineToolBlock_Tool> simu_path = pp->get_path_after_interpolate();

	//// 得到毛坯
	//std::shared_ptr<CTriDexel>   dexel_workpiece = std::make_shared<CTriDexel>();
	//std::shared_ptr<CFCLObject> obj_blank = repository_path_simuThread_Buffer::get_instance()->m_workblank->getCollisionObject();
	//blank_actor = vtkActor::New();
	//blank_actor = dexel_workpiece->creatDexelModel(obj_blank);
	//renderer_ptr_->AddActor(blank_actor);
	//renderer_ptr_->Render();

	//// 新建刀具
	//PTR_repository_machineNodeS  mp_tools_ = std::make_shared<repository_machineNode_S>();

	//while (m_if_simu)
	//{
	//	if (path_tool_id < simu_path.size())
	//	{
	//		InfoPosMachineToolBlock_Tool current_path = simu_path.at(path_tool_id);
	//		std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();

	//		if (current_path.tool_id != cur_tool_id && current_path.tool_id > 0)
	//		{
	//			// 根据名称到道具库中查找刀具信息             
	//			InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(current_path.tool_id);

	//			// 根据刀具信息进行刀具自动加载
	//			mp_tools_->update_tool_sys_raw(tool_info);
	//			cur_tool_id = current_path.tool_id;
	//			path_counter = 0;
	//		}
	//		else if (current_path.tool_id > 0)
	//		{
	//			if (path_counter < current_path.number())
	//			{
	//				InfoPosMachineToolBlock _toolpath = current_path.get_block_by_id(path_counter);

	//				if (_toolpath.if_all_in_machineCoord())
	//				{
	//					// (1)刀具扫掠体
	//					res_dex = mp_tools_->create_tool_dexel(_toolpath);
	//					dexel_workpiece->cutByAnotherTriDexel(res_dex);
	//					slotRemoveVTK(blank_actor);
	//					blank_actor = dexel_workpiece->updateDexelActor();
	//					slotAddRender(blank_actor);
	//				}

	//				// (2)刀具位置更新
	//				InfoPosMachineTool current_point = _toolpath.get_point_by_id(_toolpath.number() - 1);
	//				mp_tools_->set_Move_by_clp(current_point);

	//				slotUpdateRender();

	//				path_counter++;
	//			}
	//			else
	//			{
	//				path_tool_id++;
	//			}

	//		}
	//	}
	//	else
	//	{
	//		m_if_simu = false;
	//		//slot_outputResult_points();
	//	}
	//	
	//}

	////slot_outputResult_points();
	////////////////////////////////////////////////////////////////////////////////////
	//                                  两个模型并集测试
	////////////////////////////////////////////////////////////////////////////////////

	//const std::string filename1 = "D6.STL";
	//CGALMesh mesh1;
	//if (!CGAL::IO::read_polygon_mesh(filename1, mesh1) ||
	//CGAL::is_empty(mesh1) || !CGAL::is_triangle_mesh(mesh1))
	//{
	//	std::cerr << "Invalid input file." << std::endl;
	//}

	//const std::string filename2 = "cubic3.STL";
	//CGALMesh mesh2;
	//if (!CGAL::IO::read_polygon_mesh(filename2, mesh2) ||
	//	CGAL::is_empty(mesh2) || !CGAL::is_triangle_mesh(mesh2))
	//{
	//	std::cerr << "Invalid input file." << std::endl;
	//}

	//CGALMesh meshout1;
	//bool valid_union1 = PMP::corefine_and_compute_union(mesh1, mesh2, meshout1);

	//std::string outputFile = "union.stl";
	//CGAL::IO::write_polygon_mesh(outputFile, meshout1);

	//////////////////////////////////////////////////////////////////////////////////////////////
	//              测试1
	//////////////////////////////////////////////////////////////////////////////////////////////

	//std::vector<K::Point_3> points;
	//std::string outputFile2 = "resultPointCloudGood.txt";
	//if (!CGAL::IO::read_XYZ(outputFile2, std::back_inserter(points)))
	//{
	//	std::cerr << "Error: cannot save file " << outputFile2 << std::endl;
	//}

	//std::vector<Facet> facets;
	//CGAL::advancing_front_surface_reconstruction(points.begin(), points.end(), std::back_inserter(facets));


	//CGAL::Surface_mesh<Point> complex_mesh;
	//CGAL::Polygon_mesh_processing::polygon_soup_to_polygon_mesh(points, facets, complex_mesh);
	//std::ofstream out("complex_mesh.stl");
	//out << complex_mesh;
	//out.close();

	//////////////////////////////////////////////////////////////////////////////////////////////
	//              测试2
	//////////////////////////////////////////////////////////////////////////////////////////////

	//// Read the data.
	//std::string fname = "XXXX2.xyz";
	//std::cerr << "Reading " << std::flush;
	//std::vector<Point> points;
	//if (!CGAL::IO::read_points(fname, std::back_inserter(points)))
	//{
	//	std::cerr << "Error: cannot read file" << std::endl;
	//}
	//std::cerr << "done: " << points.size() << " points." << std::endl;
	//std::cerr << "Reconstruction ";
	//CGAL::Timer t;
	//t.start();
	//// Construct the mesh in a scale space.
	//Reconstruction2 reconstruct(points.begin(), points.end());
	//reconstruct.increase_scale(1);
	//reconstruct.reconstruct_surface();
	//std::cerr << "done in " << t.time() << " sec." << std::endl;
	//t.reset();
	//std::ofstream out("out.off");
	//out << reconstruct;
	//std::cerr << "Writing result in " << t.time() << " sec." << std::endl;
	//std::cerr << "Done." << std::endl;

	////////////////////////////////////////////////////////////////////////////////////
	//                                  测试扫掠体(成功)
	////////////////////////////////////////////////////////////////////////////////////

	//PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();

	//InfoPosMachineToolBlock _toolpath;
	//_toolpath.Gcode_type = 1;
	//InfoPosMachineTool a0; a0.info[0] = 0.0; a0.info[1] = 0; a0.info[2] = 0; a0.info[3] = 0; a0.info[4] = 0; a0.info[5] = 1;
	//InfoPosMachineTool a1; a1.info[0] = 1.0; a1.info[1] = 0; a1.info[2] = 0; a1.info[3] = 0; a1.info[4] = 0; a1.info[5] = 1;
	//InfoPosMachineTool a2; a2.info[0] = 2.0; a2.info[1] = 0; a2.info[2] = 0; a2.info[3] = 0; a2.info[4] = 0; a2.info[5] = 1;
	//InfoPosMachineTool a3; a3.info[0] = 3.0; a3.info[1] = 0; a3.info[2] = 0; a3.info[3] = 0; a3.info[4] = 0; a3.info[5] = 1;
	//InfoPosMachineTool a4; a4.info[0] = 4.0; a4.info[1] = 0; a4.info[2] = 0; a4.info[3] = 0; a4.info[4] = 0; a4.info[5] = 1;
	//InfoPosMachineTool a5; a5.info[0] = 5.0; a5.info[1] = 0; a5.info[2] = 0; a5.info[3] = 0; a5.info[4] = 0; a5.info[5] = 1;
	//InfoPosMachineTool a6; a6.info[0] = 6.0; a6.info[1] = 0; a6.info[2] = 0; a6.info[3] = 0; a6.info[4] = 0; a6.info[5] = 1;
	//InfoPosMachineTool a7; a7.info[0] = 7.0; a7.info[1] = 0; a7.info[2] = 0; a7.info[3] = 0; a7.info[4] = 0; a7.info[5] = 1;
	//InfoPosMachineTool a8; a8.info[0] = 8.0; a8.info[1] = 0; a8.info[2] = 0; a8.info[3] = 0; a8.info[4] = 0; a8.info[5] = 1;
	//InfoPosMachineTool a9; a9.info[0] = 9.0; a9.info[1] = 0; a9.info[2] = 0; a9.info[3] = 0; a9.info[4] = 0; a9.info[5] = 1;
	//InfoPosMachineTool a10; a10.info[0] = 10.0; a10.info[1] = 0; a10.info[2] = 0; a10.info[3] = 0; a10.info[4] = 0; a10.info[5] = 1;
	//_toolpath.one_block.push_back(a0);
	//_toolpath.one_block.push_back(a1);
	//_toolpath.one_block.push_back(a2);
	//_toolpath.one_block.push_back(a3);
	//_toolpath.one_block.push_back(a4);
	//_toolpath.one_block.push_back(a5);
	//_toolpath.one_block.push_back(a6);
	//_toolpath.one_block.push_back(a7);
	//_toolpath.one_block.push_back(a8);
	//_toolpath.one_block.push_back(a9);
	//_toolpath.one_block.push_back(a10);

	//// 记录时间开始
	//QDateTime startTime = QDateTime::currentDateTime();
	//

	//std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();

	////CDelaunayMesh sweep_mesh;
	////sweep_mesh.input_stl_file();

	////vtkActor_ptr res_actor = res_dex->creatDexelModel(sweep_mesh);
	//
	//vtkActor_ptr blank_actor = ptr_tool->create_tool_sweep_dexel(_toolpath, res_dex);

	//// 记录时间终止
	//QDateTime endTime = QDateTime::currentDateTime();
	//// 计算时间差（毫秒）
	//qint64 intervalTimeMS = startTime.msecsTo(endTime);
	//// 显示时间
	//QString time_interval = QString::number(intervalTimeMS);
	//QMessageBox::information(nullptr, QString::fromLocal8Bit("结果"), time_interval);

	//renderer_ptr_->AddActor(blank_actor);
	//slotUpdateRender();

	////////////////////////////////////////////////////////////////////////////////////
	//                                  圆弧测试扫掠体
	////////////////////////////////////////////////////////////////////////////////////
	//PTR_repository_tool ptr_tool = std::make_shared<repository_tool>();

	//InfoGArc _info;
	//_info.ifAcw = true;
	//_info.ang_start = 0;
	//_info.ang_move = -120;
	//_info.radius = 20;
	//_info.p_center.p[0] = 10; _info.p_center.p[1] = 0; _info.p_center.p[2] = 0;
	//_info.p_start.p[0] = 30; _info.p_start.p[1] = 0; _info.p_start.p[2] = 0;
	//_info.p_end.p[0] = 0; _info.p_end.p[1] = -17.32; _info.p_end.p[2] = 0;

	//InfoPosMachineToolBlock _toolpath;
	//_toolpath.Gcode_type = 2;
	//_toolpath.Gcode_id = 2;
	//_toolpath.GCode_info = _info;
	//InfoPosMachineTool a0; a0.info[0] = 30.0; a0.info[1] = 0; a0.info[2] = 0; a0.info[3] = 0; a0.info[4] = 0; a0.info[5] = 1;
	//InfoPosMachineTool a1; a1.info[0] = 0.0; a1.info[1] = -17.32; a1.info[2] = 0; a1.info[3] = 0; a1.info[4] = 0; a1.info[5] = 1;
	//_toolpath.one_block.push_back(a0);
	//_toolpath.one_block.push_back(a1);

	//std::shared_ptr<CTriDexel> res_dex = std::make_shared<CTriDexel>();
	//vtkActor_ptr blank_actor = ptr_tool->create_tool_sweep_dexel(_toolpath, res_dex);
	//renderer_ptr_->AddActor(blank_actor);
	//slotUpdateRender();