#include "stdafx.h"
#include "CGeoVector3D.h"
#include "CRobotDynamics_Interface.h"

CRobotDynamics_Interface::CRobotDynamics_Interface()
{

}

CRobotDynamics_Interface::~CRobotDynamics_Interface()
{

}

void CRobotDynamics_Interface::inverse_dynamics(CRobotParaMatrixes& _jointMs, double _angular_speed[7], double angular_acceleration[7])
{
	CRobotMatrix ParaMatrixes[7];
	for (int i = 0; i < 6; i++)
	{
		ParaMatrixes[i] = _jointMs.mat[i];
	}
	ParaMatrixes[6] = _jointMs.m_hand;


	// 从基坐标系到末端迭代
	for (int i = 1; i < 7; i++)
	{
		CGeoVector3D vec_z(0,0,1);

		// 角速度递推
		CGeoVector3D temp_v1 = _angular_speed[i] * vec_z;
		vector_angular_velocity_coord[i] = ParaMatrixes[i - 1] * vector_angular_velocity_coord[i - 1] + _angular_speed[i] * vec_z;

		// 角加速度递推
		CGeoVector3D temp_v2 = ParaMatrixes[i - 1] * vector_angular_velocity_coord[i - 1];
		vector_angular_acceleration_coord[i] = ParaMatrixes[i - 1] * vector_angular_acceleration_coord[i-1] + temp_v2.Cross(temp_v1) + angular_acceleration[i] * vec_z;

		// 坐标线加速度
		CGeoVector3D temp_v3 = ParaMatrixes[i - 1].GetRobotMatrixPosVector();
		CGeoVector3D temp_v4 = vector_angular_acceleration_coord[i-1].Cross(temp_v3);
		CGeoVector3D temp_v5 = vector_angular_velocity_coord[i - 1].Cross(temp_v3);
		CGeoVector3D temp_v6 = vector_angular_velocity_coord[i - 1].Cross(temp_v5);

		CGeoVector3D temp_v10 = vector_acceleration_coord[i - 1] + temp_v4 + temp_v6;
		vector_acceleration_coord[i] = ParaMatrixes[i - 1]* temp_v10;

		// 质心线加速度
		CGeoVector3D temp_v7 = vector_angular_velocity_coord[i].Cross(vector_centroid[i]);
		CGeoVector3D temp_v8 = vector_angular_velocity_coord[i].Cross(temp_v7);
		vector_acceleration_centroid[i] = vector_acceleration_coord[i] + vector_angular_acceleration_coord[i].Cross(vector_centroid[i]) + temp_v8;

		// 质心力
		force_centroid[i] = mass[i] * vector_acceleration_centroid[i];

		// 质心扭矩
		CGeoVector3D temp_v9 = inertia_tensor[i] * vector_angular_velocity_coord[i];
		torque_centroid[i]   = inertia_tensor[i] * vector_angular_acceleration_coord[i] + vector_angular_velocity_coord[i].Cross(temp_v9);
	}
}

void CRobotDynamics_Interface::forward_dynamics(CRobotParaMatrixes& _jointMs, CGeoVector3D& _input_end_force, CGeoVector3D& _input_end_torque, CGeoVector3D _input_force_centroid[8], CGeoVector3D _input_torque_centroid[8])
{
	CGeoVector3D vec_z(0, 0, 1);

	CRobotMatrix ParaMatrixes[7];
	for (int i = 0; i < 6; i++)
	{
		ParaMatrixes[i] = _jointMs.mat[i];
	}
	ParaMatrixes[6] = _jointMs.m_hand;

	force_coord[7]  = _input_end_force  + _input_force_centroid[7];
	torque_coord[7] = _input_end_torque + _input_torque_centroid[7];
	for (int i = 6; i > 0; i--)
	{
		force_coord[i]  = ParaMatrixes[i] * force_coord[i + 1] + _input_force_centroid[i];
		CGeoVector3D temp_v1 = ParaMatrixes[i] * force_coord[i + 1];
		torque_coord[i] = ParaMatrixes[i] * torque_coord[i + 1] + _input_torque_centroid[i] + vector_centroid[i].Cross(_input_force_centroid[i]) + ParaMatrixes[i].GetRobotMatrixPosVector().Cross(temp_v1);

		torque[i] = torque_coord[i].Dot(vec_z);
	}
}