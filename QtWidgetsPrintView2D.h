#pragma once

#include <QMainWindow>
#include "ui_QtWidgetsPrintView2D.h"

#include <vtkInteractorStyleImage.h>
#include <vtkSmartPointer.h>
#include <vtkImageViewer2.h>
#include <vtkNew.h>
#include <vtkAxesActor.h>
#include <vtkAxisActor2D.h>
#include <QVTKInteractor.h>
#include <QVTKOpenGLNativeWidget.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkFollower.h>
#include <QDockWidget>
#include "CGElement.h"

class QtWidgetsPrintView2D : public QMainWindow
{
	Q_OBJECT

public:
	QtWidgetsPrintView2D(std::vector<PTR_GElement>& _path_elements, QWidget *parent = nullptr);
	~QtWidgetsPrintView2D();

	void resizeEvent(QResizeEvent* size);

public:
	void initialInterface();
	bool showTrace_oneTool();
	void showLayerOrderPts(int _layerId);
	void showTreeWidget();
	void SwitchTo2DMode();
	void SwitchTo3DMode();
	void OnViewTop();

public slots:
	void updateView(int _layer_id);
	
private:
	vtkSmartPointer<vtkRenderer>			        Renderer2D;
	QVTKOpenGLNativeWidget*                         main_widget_2D = nullptr;
	vtkNew<QVTKInteractor>					        Interactor_2D;
	
	vtkSmartPointer<vtkAxisActor2D>					axes_2D = nullptr;
	QFrame*                                         mainFrame_2D = nullptr;
	QVBoxLayout*                                    mainLayout_2D = nullptr;
	QDockWidget*                                    dockWidgetRight_ = nullptr;
	//QWidget*										m_left_tree;

	vtkSmartPointer<vtkFollower>                    actor2D = nullptr;
	vtkSmartPointer<vtkFollower>                    actor_OrderPts2D = nullptr;
	bool                                            if_show = false;

	//int                                             m_layer_id  = 0;     // 当前层id
	//int                                             m_layer_sum = 0;     // 总层数
	//PTR_3DPrint_Trace                               m_trace_;            // 所有的轨迹

	std::vector<PTR_GElement>						m_path_elements;

	bool                                            if_show_done = true;
	
private:
	Ui::QtWidgetsPrintView2DClass ui;
};
