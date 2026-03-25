#pragma once
#include "defines_vtk.h"
#include "CRobotMatrix.h"
#include "VTK_Coord.h"
#include "CFCLObject.h"
#include "repository.h"
//class VTK_Coord;

class robot_module : public repository
{
	Q_OBJECT
public:
	robot_module();
	virtual ~robot_module();

public:
	virtual QJsonObject         output_Json();
	virtual void                init_by_Json(QJsonObject& _rootVal);

public:
	vtkActor_ptr load_robot_module_stl(const std::string& _file_name, vtkRBG _color);
	vtkActor_ptr load_robot_module_stl(vtkSmartPointer<vtkRenderer> _renderer_ptr, const std::string& _file_name, vtkRBG _color);
	vtkActor_ptr load_robot_module_imp(const std::string& _file_name, vtkRBG _color);

	void unload_robot_module_stl();
	void set_initial_matrix(CRobotMatrix& _im);
	void set_transfer_matrix(CRobotMatrix& _m);
	void set_current_matrix(CRobotMatrix _m);
	void update_module(void);
	void set_frame_visiable(bool _if_visiable);
	void set_model_color(vtkRBG _color);
	void set_model_color_by_collide();

	std::shared_ptr<CFCLObject> getCollisionObject();
	//std::vector<CInfoCollision> collide(std::vector<std::shared_ptr<CFCLObject>>& _Objects);
	std::vector<CInfoCollision> collide(std::vector<std::shared_ptr<robot_module>>& _Objects);
	void                        set_collide(bool _state);

protected:
	CRobotMatrix initial_matrix;           // 初始位置相对于零点的矩阵
	CRobotMatrix initial_matrix_pinv;      // 初始位置相对于零点的伪逆矩阵
	CRobotMatrix current_matrix;           // 当前矩阵

	vtkActor_ptr module_actor = nullptr;
	VTK_Coord    module_frame;
	vtkRBG       module_color;
	std::shared_ptr<CFCLObject>  module_obj;

	bool if_collide = false;
//
//signals:
//	void signal_unloadVTK(vtkSmartPointer<vtkActor> _vtkPtr);
};

typedef std::shared_ptr <robot_module> robot_module_ptr;

