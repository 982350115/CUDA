//----------------------------------------------------------
//   名称：遥操作控制类   作者：祁若龙 SIA   日期：2012.6.11
//----------------------------------------------------------

#pragma once
#include "CLAF_OPEN.h"
#include "clafDefines.h"
#include "clafVector.h"

#include "CRobotMatrix.h"

struct Specification
{
	QString m_manufacturerName;
	QString m_modelName; 
	double  m_maxForce; // [N]
	double  m_maxForceStiffness; // [N/m]
	double  m_maxTorque; // [N*m]
	double  m_maxTorqueStiffness; // [N*m/Rad]
	double  m_maxGripperTorque; // [N]
	double  m_maxGripperTorqueStiffness; // [N*m/m]
	double  m_maxLinearDamping; // [N/(m/s)]
	double  m_workspaceRadius; // [m]
	bool    m_sensedPosition;
	bool    m_sensedRotation;
	bool    m_sensedGripper;
	bool    m_actuatedPosition;
	bool    m_actuatedRotation;
	bool    m_actuatedGripper;
	bool    m_leftHand;
	bool    m_rightHand;
};

class CRobotHapticComm
{
public:
	CRobotHapticComm(unsigned int a_deviceNumber = 0);
	~CRobotHapticComm(void);

	static std::shared_ptr<CRobotHapticComm> GetInstance();
	static std::shared_ptr<CRobotHapticComm> uniqueInstance;
	//-----------------------------------------------------------------------
	// METHODS:
	//-----------------------------------------------------------------------
	//! Change the deviceID which will be controlled
	void InitDevice(unsigned int a_deviceNumber = 0);

	//! Open connection to haptic device (0 indicates success).
	int open();

	//! Close connection to haptic device (0 indicates success).
	int close();

	//! Initialize or calibrate haptic device (0 indicates success).
	int initialize(const bool a_resetEncoders=false);

	//! Returns the number of devices available from this class of device.
	unsigned int getNumDevices();

	//! Read the position of the device. Units are meters [m].
	int getPosition(double &_x, double &_y, double &_z);

	int getRotation(double &_rx, double &_ry, double &_rz);

	int getPosition_with_rate(double &_rate, double &_x, double &_y, double &_z);

	int geRotation_with_rate(double &_rate, double &_rx, double &_ry, double &_rz);

	int getPositionInc(double &_x, double &_y, double &_z);

	//! Read the linear velocity of the device. Units are meters per second [m/s].
	int getLinearVelocity(CGeoVector3D& a_linearVelocity);

	//! Read the orientation frame of the device end-effector.
	int getRotationInc(CRobotMatrix& a_rotation);

	int getRotationInc(double& xr, double& yr, double& zr);

	//! Read the gripper angle in radian.
	int getGripperAngleRad(double& a_angle);

	//! Read the gripper angle in degree.
	int getGripperAngleDeg(double& a_angle);

	//! Send a force [N] to the haptic device.
	int setForce(double& x_force, double& y_force, double& z_force);

	//! Send a torque [N*m] to the haptic device.
	//int setTorque(double& x_torque, double& y_torque, double& z_torque);
	int setForceAndTorque(double& x_force, double& y_force, double& z_force, double& x_torque, double& y_torque, double& z_torque);

	//! Send a torque [N*m] to the gripper.
	int setGripperTorque(double a_gripperTorque);

	//! Send a force [N] and a torque [N*m] and gripper torque [N*m] to the haptic device.
	int setForceAndTorqueAndGripper(double& x_force, double y_force, double z_force, double& x_torque, double& y_torque, double& z_torque, double a_gripperTorque);

	//! read the status of the user switch [\b true = \b ON / \b false = \b OFF].
	int getUserSwitch(int a_switchIndex, bool& a_status);

	//! Get the increasement of positions ang angles from last state to now;
	int GetPosIncAndRotInc(CRobotMatrix& a_Matrix);

	


	//-----------------------------------------------------------------------
	// METHODS RESTRICTED TO FORCE DIMENSION DEVICES ONLY:
	//-----------------------------------------------------------------------

	//! Return the Force Dimension type of the current device.
	int getDeviceType() { return m_deviceType; }

	//! Overrides the force button switch located at the base of the device.
	int enableForces(bool a_value);

	int enableGravityCompensation(bool a_value);

	//! Check the butten state now;
	bool CheckBtState(void);

	//! Check if the butten switch from down to up; 
	bool CheckBtSwitch(void);

	

protected:

	//! Reference count used to control access to the dhd dll.
	static int m_activeDeltaDevices;

	//! Device ID number.
	int m_deviceID;

	//! Which FD device is actually instantiated here?
	int m_deviceType;

	//! structure for modeling a low-pass filter user switches.
	int m_userSwitchCount[8];

	//! Last state of user switch.
	int m_userSwitchStatus[8];

	//! Timeguard for user switch.
	//cPrecisionClock m_userSwitchClock[8];

	//! Read user switch from end-effector.
	int getUserSwitch(int a_deviceID);

	//! Have forces been enable yet since the connection to the device was opened?
	bool statusEnableForcesFirstTime;

protected:
	HINSTANCE dhdDLL;
	bool m_systemAvailable;
	bool m_systemReady;
	Specification m_specifications;
	int nDeviceCount;
	int nDeviceID;
	//! last positions
	double m_last_posx;
	double m_last_posy;
	double m_last_posz;
	//! last angles
	double m_last_anglex;
	double m_last_angley;
	double m_last_anglez;
	//! last state of butten
	bool m_bt_state_last;
	//! paras of dynamics
	double m_prevForce_x;
	double m_prevForce_y;
	double m_prevForce_z;
	double m_prevTorque_x;
	double m_prevTorque_y;
	double m_prevTorque_z;
	double m_prevGripperTorque;
	//! paras of limitation
	double m_maxForce;
	double m_maxGripperForce;
	double m_maxTorque;

	bool m_bOpen = false;
	bool m_bInit = false;
	bool m_bCalibrate = false;
	bool m_bForceEnable = false;
	bool m_bDeviceEnable = false;

	bool m_bSimulationRunning = false;
	bool m_bSimulationFinished = false;

};
