#pragma once
#include "camtoolsqilib_global.h"
#include "CRobotMatrix.h"
#include "CRobotParaMatrixes.h"
#include "CGeoVector3D.h"


class CAMTOOLSQILIB_EXPORT CRobotDynamics_Interface
{
public:
	CRobotDynamics_Interface();
	~CRobotDynamics_Interface();

	void inverse_dynamics(CRobotParaMatrixes& _jointMs, double _angular_speed[7], double angular_acceleration[7]);
	void forward_dynamics(CRobotParaMatrixes& _jointMs, CGeoVector3D& _input_end_force, CGeoVector3D& _input_end_torque, CGeoVector3D _input_force_centroid[8], CGeoVector3D _input_torque_centroid[8]);

	CRobotMatrix   inertia_tensor[8];                          // 0:基坐标系角速度为0; 1~6:6个关节; 7:工具  关节坐标系处
	CGeoVector3D   vector_centroid[8];                         // 0:基坐标系质心位置0
	double         mass[8];                                    // 标量 0：基座为0

	CGeoVector3D   vector_angular_velocity_coord[8];           // 0:基坐标系角速度为0; 1~6:6个关节; 7:工具  关节坐标系处
	CGeoVector3D   vector_angular_velocity_centroid[8];        // 0:基坐标系角速度为0; 1~6:6个关节; 7:工具  质心

	CGeoVector3D   vector_angular_acceleration_coord[8];       // 0:基坐标系角速度为0; 1~6:6个关节; 7:工具  关节坐标系处
	CGeoVector3D   vector_angular_acceleration_centroid[8];    // 0:基坐标系角速度为0; 1~6:6个关节; 7:工具  质心

	CGeoVector3D   vector_acceleration_coord[8];			   // 0:基坐标系速度为0; 1~6:6个关节; 7:工具  关节坐标系处
	CGeoVector3D   vector_acceleration_centroid[8];		       // 0:基坐标系速度为0; 1~6:6个关节; 7:工具  质心

	CGeoVector3D   force_coord[8];
	CGeoVector3D   force_centroid[8];
	CGeoVector3D   torque_coord[8];
	CGeoVector3D   torque_centroid[8];

	double         angular_speed[7];                           // 标量 0：基座为0
	double         angular_acceleration[7];                    // 标量 0：基座为0
	double         torque[7] = {0};
	
};

typedef std::shared_ptr<CRobotDynamics_Interface> PTR_RobotDynamics_Interface;


