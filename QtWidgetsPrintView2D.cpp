#include "stdafx.h"
#include "QtWidgetsPrintView2D.h"
#include <QSurfaceFormat>
#include <QStyleFactory>
#include "singleton.h"
#include <vtkActor2D.h>
#include "vtkAutoInit.h"
#include <QVariant>
VTK_MODULE_INIT(vtkRenderingOpenGL2); // VTK was built with vtkRenderingOpenGL2
VTK_MODULE_INIT(vtkInteractionStyle);

QtWidgetsPrintView2D::QtWidgetsPrintView2D(std::vector<PTR_GElement>& _path_elements, QWidget *parent) : QMainWindow(parent)
{
	ui.setupUi(this);

	if_show = false;
	initialInterface();
	SwitchTo2DMode();

	m_path_elements = _path_elements;
}

QtWidgetsPrintView2D::~QtWidgetsPrintView2D()
{}

void QtWidgetsPrintView2D::resizeEvent(QResizeEvent* size)
{
	//QSize app_size = frameGeometry().size();
	//dockWidgetRight_->setFixedWidth(app_size.width() / 5);

	//QPoint screen_pos_abs = main_widget_2D->mapToGlobal(main_widget_2D->pos());
	//m_left_tree->move(screen_pos_abs.rx(), screen_pos_abs.ry());
}

void QtWidgetsPrintView2D::initialInterface()
{
	//vtkOpenGLRenderWindow::SetGlobalMaximumNumberOfMultiSamples(8);
	//QSurfaceFormat::setDefaultFormat(QVTKOpenGLNativeWidget::defaultFormat());

	// 2D渲染窗口
	mainFrame_2D = new QFrame(this);
	mainLayout_2D = new QVBoxLayout;
	main_widget_2D = new QVTKOpenGLNativeWidget();
	main_widget_2D->setEnableHiDPI(true);
	mainLayout_2D->setContentsMargins(0, 0, 0, 0);
	mainLayout_2D->addWidget(main_widget_2D);
	mainFrame_2D->setLayout(mainLayout_2D);
	this->setCentralWidget(mainFrame_2D);

	Renderer2D = vtkSmartPointer<vtkRenderer>::New();
	Renderer2D->SetBackground(58 / 255.0, 58 / 255.0, 58 / 255.0);

	this->main_widget_2D->renderWindow()->AddRenderer(Renderer2D);

	//交互样式
	//vtkNew<vtkInteractorStyleImage> m_pStyle;
	vtkNew<vtkInteractorStyleTrackballCamera> m_pStyle;
	this->main_widget_2D->renderWindow()->SetInteractor(this->Interactor_2D);
	Interactor_2D->SetInteractorStyle(m_pStyle);
	Interactor_2D->Initialize();

	//m_left_tree = new QLeftDockTree2D(this);
	//m_left_tree->setAttribute(Qt::WA_TranslucentBackground, true);
	//m_left_tree->show();

	//坐标系
	double	axis_len_ = 100.0;
	axes_2D = vtkSmartPointer<vtkAxisActor2D>::New();

	Renderer2D->AddActor2D(axes_2D);
	//Renderer2D->ResetCamera();
	//this->main_widget_2D->update();

	//dockWidgetRight_ = ui.dockWidget;
	//dockWidgetRight_->show();

	////渲染
	////RendererViewer2D->GetRenderer()->ResetCamera();
	//m_trace_ = singleton<CBufferTrace>::get_instance()->getCurrentTrace();
	//m_layer_sum = m_trace_->num_layer();

	//QFormPrintLayerCtrl* p_dlg = new QFormPrintLayerCtrl;
	//dockWidgetRight_->setWidget(p_dlg);
	//p_dlg->initControllers(m_layer_sum);
	//connect(p_dlg, SIGNAL(setLayerId(int)), this, SLOT(updateView(int)));

	//showLayerTrace(0);
	//showTreeWidget();

	//connect(&(*m_left_tree), SIGNAL(signal_selected(QVariant)), &(*p_dlg), SLOT(slotUpdateLineEditLayers(QVariant)));
	//connect(&(*m_left_tree), SIGNAL(signal_showCrafts()), &(*p_dlg), SLOT(slotHideCraftGroup()));

	int num_elem = m_path_elements.size();
	for (int i = 0; i < num_elem; i++)
	{
		if (m_path_elements[i]->isShape())
		{
			PTR_GShape r = std::dynamic_pointer_cast<CGShape>(m_path_elements[i]);

			//vtkActor_ptr actor_elem = r->CreatShape();

			//Renderer2D->AddActor2D(actor_elem);
		}
	}

	Renderer2D->ResetCamera();
	this->main_widget_2D->update();
}

void QtWidgetsPrintView2D::showTreeWidget()
{
	//m_tree_ctrl->setColumnCount(1);
	//QStringList topTitle;
	//topTitle << "分层树列表";
	//m_tree_ctrl->setHeaderLabels(topTitle);

	//m_tree_ctrl->setStyle(QStyleFactory::create(QString::fromUtf8("windows")));

	//m_tree_ctrl->setObjectName(QString::fromUtf8("fatherwidget"));
	//m_tree_ctrl->setContextMenuPolicy(Qt::CustomContextMenu);
	//m_tree_ctrl->setStyleSheet(QString::fromUtf8("#fatherwidget{border-style:none;background:transparent;color: white; font-size: 16px;}"));
	//m_tree_ctrl->setWindowFlags(Qt::FramelessWindowHint);
	//m_tree_ctrl->setAttribute(Qt::WA_TranslucentBackground, true);
	//m_tree_ctrl->setHeaderHidden(true);
}

bool QtWidgetsPrintView2D::showTrace_oneTool()
{
	int num_elem = m_path_elements.size();

	for (int i = 0; i < num_elem; i++)
	{
		PTR_GElement one_elem = m_path_elements.at(i);

		//vtkActor 
	}


	// 显示分层打印轨迹线
	//if (m_trace_->num_layer() > 0)
	//{
	//	PTR_layer_trace onelayer = m_trace_->get_layer(_layerId);

	//	if (!if_show)
	//	{
	//		actor2D = vtkSmartPointer<vtkFollower>::New();
	//		onelayer->render_layer2D(actor2D);
	//		actor2D->SetCamera(Renderer2D->GetActiveCamera());
	//		Renderer2D->AddActor(actor2D);

	//		actor_OrderPts2D = vtkSmartPointer<vtkFollower>::New();
	//		showLayerOrderPts(_layerId);
	//		Renderer2D->AddActor(actor_OrderPts2D);

	//		if_show = true;
	//	}
	//	onelayer->render_layer2D(actor2D);
	//	showLayerOrderPts(_layerId);

	//	Renderer2D->ResetCamera();
	//	main_widget_2D->renderWindow()->Render();
	//	main_widget_2D->update();
	//}

	return true;
}

void QtWidgetsPrintView2D::showLayerOrderPts(int _layerId)
{
	//singleton<CBufferTrace>::get_instance()->render_orders(_layerId, actor_OrderPts2D);
}

void QtWidgetsPrintView2D::SwitchTo2DMode()
{
	vtkCamera* camera = Renderer2D->GetActiveCamera();
	camera->ParallelProjectionOn();
	camera->SetClippingRange(-1000.0, 1000.0);  //设定远、近裁减平面
	camera->SetFocalPoint(0.0, 0.0, 0.0);       //设定焦点位置
	camera->SetPosition(0.0, 0.0, 1000.0);      //设定相机位置
	camera->SetViewUp(0.0, 1.0, 0.0);           //设定相机向上方向
	camera->ComputeViewPlaneNormal();           //设定视平面法线
	vtkSmartPointer<vtkInteractorStyleImage> style =
		vtkSmartPointer<vtkInteractorStyleImage>::New();
	Renderer2D->GetRenderWindow()->GetInteractor()->SetInteractorStyle(style);
	Renderer2D->SetGradientBackground(false);
	Renderer2D->SetBackground(0.0, 0.0, 0.0);
	Renderer2D->GetRenderWindow()->Render();
	OnViewTop();
}

void QtWidgetsPrintView2D::OnViewTop()
{
	vtkCamera* camera = Renderer2D->GetActiveCamera();

	camera->SetClippingRange(-1000, 1000);	//设定远、近裁减平面
	camera->SetFocalPoint(0.0, 0.0, 0.0);		//设定焦点位置
	camera->SetPosition(0.0, 0.0, 1.0);		//设定相机位置
	camera->SetViewUp(0.0, 1.0, 0.0);		//设定相机向上方向
	camera->ComputeViewPlaneNormal();		//设定视平面法线

	Renderer2D->ResetCamera();
	main_widget_2D->update();
}

void QtWidgetsPrintView2D::SwitchTo3DMode()
{
	// Interactor
	auto style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
	Renderer2D->GetRenderWindow()->GetInteractor()->SetInteractorStyle(style);
	// Render
	Renderer2D->GradientBackgroundOn();
	Renderer2D->SetBackground2(151.0 / 255.0, 190.0 / 255.0, 220.0 / 255.0);
	Renderer2D->SetBackground(1.0, 1.0, 1.0);
	Renderer2D->GetRenderWindow()->Render();
	//HidePreview();
	//OnViewIso();
	//singleton<slice_document>::get_instance()->component_n(0)->render();
}

void QtWidgetsPrintView2D::updateView(int _layer_id)
{
	if (if_show_done)
	{
		if_show_done = false;
		//if_show_done = showLayerTrace(_layer_id);
	}
	
}

