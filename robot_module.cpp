#include "stdafx.h"
#include "robot_module.h"
#include "CGeoPoint3D.h"
#include "CGeoVector3D.h"
#include "CAMToolsQiPlugin.h"
#include "VTK_Coord.h"
#include <omp.h>
#include "command_concrete.h"
#include "CStringTranslator.h"
#include "defines_vtk.h"

robot_module::robot_module()
{
	type_name_ = "subPart";
	std::shared_ptr<command_stlPart> c = std::make_shared<command_stlPart>();
	set_command(c);

	//connect(this, SIGNAL(signal_unloadVTK(vtkSmartPointer<vtkActor>)), CAMToolsQiPlugin::camtools_plugin_ptr_, CAMToolsQiPlugin::slotDeleteActor(vtkSmartPointer<vtkActor>));
}

robot_module::~robot_module()
{
	//unload_robot_module_stl();
}

vtkActor_ptr robot_module::load_robot_module_stl(const std::string& _file_name, vtkRBG _color)
{
	module_color = _color;

	vtkSmartPointer<vtkSTLReader> reader = vtkSmartPointer<vtkSTLReader>::New();
	reader->SetFileName(_file_name.data());
	reader->Update();

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(reader->GetOutputPort());

	module_actor = vtkSmartPointer<vtkActor>::New();
	module_actor->SetMapper(mapper);
	module_actor->GetProperty()->SetColor(_color.R, _color.G, _color.B);

	//CVTKGUIAPPView::GetInstance()->GetRenderPointer()->AddActor(module_actor);
	//CVTKGUIAPPView::GetInstance()->GetRenderPointer()->ResetCamera();
	CAMToolsQiPlugin::renderer_ptr_->AddActor(module_actor);

	//module_obj = std::make_shared<CFCLObject>();
	//module_obj->creatBVHModel_obj(_file_name);

	return module_actor;
}

vtkActor_ptr robot_module::load_robot_module_stl(vtkSmartPointer<vtkRenderer> _renderer_ptr, const std::string& _file_name, vtkRBG _color)
{
	module_color = _color;

	vtkSmartPointer<vtkSTLReader> reader = vtkSmartPointer<vtkSTLReader>::New();
	reader->SetFileName(_file_name.data());
	reader->Update();

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(reader->GetOutputPort());

	module_actor = vtkSmartPointer<vtkActor>::New();
	module_actor->SetMapper(mapper);
	module_actor->GetProperty()->SetColor(_color.R, _color.G, _color.B);

	_renderer_ptr->AddActor(module_actor);

	//module_obj = std::make_shared<CFCLObject>();
	//module_obj->creatBVHModel_obj(_file_name);

	return module_actor;
}

vtkActor_ptr robot_module::load_robot_module_imp(const std::string& _file_name, vtkRBG _color)
{
	module_color = _color;

	module_obj = std::make_shared<CFCLObject>();
	module_obj->creatBVHModel_obj(_file_name);
	module_actor = vtkSmartPointer<vtkActor>::New();
	module_actor = module_obj->getVtkRender(_color);
	module_actor->GetProperty()->SetOpacity(0.5);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(module_actor);

	return module_actor;
}

void robot_module::unload_robot_module_stl()
{
	//signal_unloadVTK(module_actor);
	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(module_actor);
}

void robot_module::set_initial_matrix(CRobotMatrix& _im)
{
	initial_matrix = _im;
	initial_matrix_pinv = initial_matrix.get_inverse_matrix();
	current_matrix = initial_matrix;

	//module_frame.init_frame(_im);
}

void robot_module::set_transfer_matrix(CRobotMatrix& _m)
{
	CRobotMatrix mm = initial_matrix * _m;
	mm = mm * initial_matrix_pinv;

	vtkSmartPointer<vtkMatrix4x4> m_vtk = vtkSmartPointer<vtkMatrix4x4>::New();

	CGeoVector3D v0_colum = mm.GetRobotMatrixVecX();
	m_vtk->SetElement(0, 0, v0_colum.x());
	m_vtk->SetElement(1, 0, v0_colum.y());
	m_vtk->SetElement(2, 0, v0_colum.z());
	m_vtk->SetElement(3, 0, 0);

	CGeoVector3D v1_colum = mm.GetRobotMatrixVecY();
	m_vtk->SetElement(0, 1, v1_colum.x());
	m_vtk->SetElement(1, 1, v1_colum.y());
	m_vtk->SetElement(2, 1, v1_colum.z());
	m_vtk->SetElement(3, 1, 0);

	CGeoVector3D v2_colum = mm.GetRobotMatrixVecZ();
	m_vtk->SetElement(0, 2, v2_colum.x());
	m_vtk->SetElement(1, 2, v2_colum.y());
	m_vtk->SetElement(2, 2, v2_colum.z());
	m_vtk->SetElement(3, 2, 0);

	CGeoPoint3D v3_colum = mm.GetRobotMatrixPos();
	m_vtk->SetElement(0, 3, v3_colum.xCoord());
	m_vtk->SetElement(1, 3, v3_colum.yCoord());
	m_vtk->SetElement(2, 3, v3_colum.zCoord());
	m_vtk->SetElement(3, 3, 1);

	module_actor->SetUserMatrix(m_vtk);

	if (module_obj != nullptr)
	{
		module_obj->transBVHModel_obj(mm);
	}
}

void robot_module::set_current_matrix(CRobotMatrix _m)
{
	// 设置位姿变换矩阵
	CRobotMatrix mm = initial_matrix.get_inverse_matrix();
	mm = mm *_m;
	set_transfer_matrix(mm);

	//module_frame.trans_matrix(mm);
	//set_model_color_by_collide();
}

void robot_module::set_model_color(vtkRBG _color)
{
	module_color = _color;

	if (module_actor != nullptr)
	{
		module_actor->GetProperty()->SetColor(_color.R, _color.G, _color.B); 
	}
}

void robot_module::set_model_color_by_collide()
{
	// 根据碰撞设置颜色
	if (if_collide)
	{
		module_actor->GetProperty()->SetColor(255, 0, 0);
	}
	else
	{
		set_model_color(module_color);
	}
}


void robot_module::update_module(void)
{
	//Robotica::render_ptr->GetVTKWindow()->Render();
	//set_model_color_by_collide();

	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
}

void robot_module::set_frame_visiable(bool _if_visiable)
{
	module_frame.set_visibility(_if_visiable);
}

//std::vector<CInfoCollision> robot_module::collide(std::vector<std::shared_ptr<CFCLObject>>& _Objects)
//{
//	std::vector<CInfoCollision> res_info;
//
//	for (int i = 0; i < _Objects.size(); i++)
//	{
//		CInfoCollision one_info = module_obj->collideWithObjet(_Objects[i]);
//		res_info.push_back(one_info);
//
//		if (one_info.m_state)
//		{
//		}
//	}
//	
//	return res_info;
//}

std::vector<CInfoCollision> robot_module::collide(std::vector<std::shared_ptr<robot_module>>& _Objects)
{
	std::vector<CInfoCollision> res_info;

	for (int i = 0; i < _Objects.size(); i++)
	{
		CInfoCollision one_info = module_obj->collideWithObjet(_Objects[i]->getCollisionObject());

		if (one_info.m_state == 2) // 根据检测结果，如果碰撞就需要写入信息，压入返回容器
		{
			// 设置输出
			one_info.m_thisObj = std::static_pointer_cast<robot_module>(this->shared_from_this());
			one_info.m_thatObj = _Objects[i];

			one_info.m_this_name = this->get_name();
			one_info.m_that_name = _Objects[i]->get_name();

			res_info.push_back(one_info);

			// 告知碰撞的部件
			this->set_collide(true);
			_Objects[i]->set_collide(true);
		}
		else 
		{
			// 告知碰撞的部件
			this->set_collide(false);
			_Objects[i]->set_collide(false);
		}

	}

	return res_info;
}

void robot_module::set_collide(bool _state)
{ 
	if_collide = _state; 
	set_model_color_by_collide();
}

std::shared_ptr<CFCLObject> robot_module::getCollisionObject()
{
	return module_obj;
}

QJsonObject robot_module::output_Json()
{
	QJsonObject rootObject;

	// 颜色
	QJsonArray colorArray;// 定义[]对象
	colorArray.append(QJsonValue::fromVariant(module_color.R));// 往数组中添加元素
	colorArray.append(QJsonValue::fromVariant(module_color.G));
	colorArray.append(QJsonValue::fromVariant(module_color.B));

	// 存三角面片
	QJsonArray meshArrayJ;// 定义[]对象
	int num_mesh = module_obj->number();
	for (int i = 0; i < num_mesh; i++)
	{
		QJsonObject oneMeshJ;
		Mesh oneMesh = module_obj->get_mesh(i);

		QJsonArray onePtsJ;
		int mum_pts = oneMesh.vertices.size();
		for (int j = 0; j < mum_pts; j++)
		{
			QJsonArray one_ptArrayJ;// 定义[]对象
			one_ptArrayJ.append(QJsonValue::fromVariant( oneMesh.vertices.at(j).x() ));// 往数组中添加元素
			one_ptArrayJ.append(QJsonValue::fromVariant( oneMesh.vertices.at(j).y() ));// 往数组中添加元素
			one_ptArrayJ.append(QJsonValue::fromVariant( oneMesh.vertices.at(j).z() ));// 往数组中添加元素
			onePtsJ.append(one_ptArrayJ);
		}

		QJsonArray oneTriJ;
		int mum_tri = oneMesh.indices.size();
		for (int j = 0; j < mum_tri; j++)
		{
			QJsonArray one_triArrayJ;// 定义[]对象
			one_triArrayJ.append(QJsonValue::fromVariant(oneMesh.indices.at(j)[0]));// 往数组中添加元素
			one_triArrayJ.append(QJsonValue::fromVariant(oneMesh.indices.at(j)[1]));// 往数组中添加元素
			one_triArrayJ.append(QJsonValue::fromVariant(oneMesh.indices.at(j)[2]));// 往数组中添加元素
			oneTriJ.append(one_triArrayJ);
		}

		oneMeshJ.insert("points", onePtsJ);
		oneMeshJ.insert("triangles", oneTriJ);

		meshArrayJ.append(oneMeshJ);
	}

	// 根节点插入元素
	rootObject.insert("name", QJsonValue::fromVariant(QString::fromUtf8(QByteArray::fromRawData(name_.c_str(), name_.size()))));// 名字 
	rootObject.insert("color", colorArray);
	rootObject.insert("meshes", meshArrayJ);

	return rootObject;


	//// 三角面片——存储点
	//QJsonArray ptsArray;// 定义[]对象

	//vtkSmartPointer<vtkPolyDataMapper> pMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	//pMapper = (vtkPolyDataMapper*)module_actor->GetMapper();
	//vtkSmartPointer<vtkPolyData> pData = vtkSmartPointer<vtkPolyData>::New();
	//pData = pMapper->GetInput();
	//vtkSmartPointer<vtkPoints> pPoints = vtkSmartPointer<vtkPoints>::New();
	//pPoints = pData->GetPoints();
	//vtkIdType iSumPts = pPoints->GetNumberOfPoints();//获得三角片点集
	//for (int j = 0; j < iSumPts; j++)
	//{
	//	double tmp[3];
	//	pPoints->GetPoint(j, tmp);
	//	QJsonArray one_ptArray;// 定义[]对象
	//	for (int i = 0; i < 3; i++)
	//	{
	//		one_ptArray.append(QJsonValue::fromVariant(tmp[i]));// 往数组中添加元素
	//	}
	//	
	//	ptsArray.append(one_ptArray);
	//}

	//// 三角面片——存储三角
	//QJsonArray triArray;// 定义[]对象

	//vtkIdType npts; const vtkIdType *tris;
	//vtkSmartPointer<vtkCellArray> pCellArr = vtkSmartPointer<vtkCellArray>::New();
	//pCellArr = pData->GetPolys();
	//// 输出每个三角形的索引，vtk是从左下角开始计数的
	//vtkIdType iSum = pCellArr->GetNumberOfCells();
	//while (pCellArr->GetNextCell(npts, tris)) {

	//	QJsonArray one_triArray;// 定义[]对象
	//	for (int i = 0; i < 3; i++)
	//	{
	//		one_triArray.append(QJsonValue::fromVariant(tris[i]));// 往数组中添加元素
	//	}

	//	triArray.append(one_triArray);
	//}

}

void robot_module::init_by_Json(QJsonObject& _rootVal)
{
	// 名字
	CStringTranslator trans_tool;
	QJsonValue nameValue = _rootVal.value("name");
	QString q_name = nameValue.toString();
	name_ = trans_tool.QString_To_stdString(q_name);

	// 颜色
	QJsonValue colorValue = _rootVal.value("color");
	if (colorValue.type() == QJsonValue::Array) 
	{
		// 转换为QJsonArray类型
		QJsonArray colorArray = colorValue.toArray();
		QJsonValue color_R = colorArray.at(0);
		QJsonValue color_G = colorArray.at(1);
		QJsonValue color_B = colorArray.at(2);
		module_color.R = color_R.toDouble();
		module_color.G = color_G.toDouble();
		module_color.B = color_B.toDouble();
	}

	// 三角面片
	QJsonValue meshesValue = _rootVal.value("meshes");
	if (meshesValue.type() == QJsonValue::Array)
	{
		QJsonArray meshesArray = meshesValue.toArray();

		module_obj = std::make_shared<CFCLObject>();
		module_obj->creatBVHModel_obj(meshesArray);
		module_actor = vtkSmartPointer<vtkActor>::New();
		module_actor = module_obj->getVtkRender(module_color);
		CAMToolsQiPlugin::renderer_ptr_->AddActor(module_actor);
	}

	update_module();  //多线程测试
}