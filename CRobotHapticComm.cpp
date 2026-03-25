//----------------------------------------------------------
//   名称：遥操作控制类   作者：祁若龙 SIA   日期：2012.6.11
//----------------------------------------------------------

#include "StdAfx.h"
#include "CRobotHapticComm.h"
#include <math.h>
using namespace std;

const int CLAF_Mini = 1;

int CRobotHapticComm::m_activeDeltaDevices = 0;
shared_ptr<CRobotHapticComm> CRobotHapticComm::uniqueInstance;

CRobotHapticComm::CRobotHapticComm(unsigned int a_deviceNumber)
{
	// init variables
	statusEnableForcesFirstTime = true;

	// name of the device manufacturer
	m_specifications.m_manufacturerName = "Force Dimension";

	// device is not yet available or ready
	m_systemAvailable = false;
	m_systemReady = false;
	m_deviceType = -1;
	m_activeDeltaDevices++;

	// get the number ID of the device we wish to communicate with
	m_deviceID = a_deviceNumber;

	// get the number of Force Dimension devices connected to this computer
	int numDevices = clafGetDeviceCount();

	//m_deviceID = dhdGetDeviceID();

	// check if such device is available
	if ((a_deviceNumber + 1) > (unsigned int)numDevices)
	{
		// no, such ID does not lead to an existing device
		m_systemAvailable = false;
	}
	else
	{
		// yes, this ID leads to an existing device
		m_systemAvailable = true;

		// open the device to read all the technical specifications about it
		//open();

		// close the device
		//close();
	}

	// init code to handle buttons
	int i = 0;
	for (i=0; i<8; i++)
	{
		m_userSwitchCount[i] = 0;
		m_userSwitchStatus[i] = 0;
		//m_userSwitchClock[i].reset();
		//m_userSwitchClock[i].start();
	}

}

CRobotHapticComm::~CRobotHapticComm(void)
{
	// close connection to device
	if (m_systemReady)
	{
		close();
	}

	m_activeDeltaDevices--;
}

shared_ptr<CRobotHapticComm> CRobotHapticComm::GetInstance()
{
	if (!uniqueInstance.get())
	{
		shared_ptr<CRobotHapticComm> temp(new CRobotHapticComm());
		uniqueInstance = temp;
	}
	return uniqueInstance;
}

void CRobotHapticComm::InitDevice(unsigned int a_deviceNumber)
{
	// init variables
	statusEnableForcesFirstTime = true;

	// name of the device manufacturer
	m_specifications.m_manufacturerName = "CLAF";

	// device is not yet available or ready
	m_systemAvailable = false;
	m_systemReady = false;
	m_deviceType = -1;
	m_activeDeltaDevices++;

	// get the number ID of the device we wish to communicate with
	m_deviceID = a_deviceNumber;

	// get the number of Force Dimension devices connected to this computer
	int numDevices = clafGetDeviceCount();

	// check if such device is available
	if ((a_deviceNumber + 1) > (unsigned int)numDevices)
	{
		// no, such ID does not lead to an existing device
		m_systemAvailable = false;
	}
	else
	{
		// yes, this ID leads to an existing device
		m_systemAvailable = true;

		//// open the device to read all the technical specifications about it
		//open();
		
		initialize();

		//// close the device
		//close();
		
	}

	
}
//===========================================================================
/*!
    Open connection to the omega.x or delta.x device.

    \fn     int cDeltaDevice::open()
*/
//===========================================================================
int CRobotHapticComm::open()
{
    // check if the system is available
    if (!m_systemAvailable) return (-1);

    // if system is already opened then return
    if (m_systemReady) return (0);

    // check if DHD-API call is available
    //if (!sdhdOpenID) return (-1);

    // try to open the device
	int result = clafOpenID(m_deviceID);

    // update device status
    if (result >= 0)
    {
        m_systemReady = true;
    }
    else
    {
        m_systemReady = false;
        return (-1);
    }

    // init force status
    statusEnableForcesFirstTime = true;

    // read the device type
	m_deviceType = clafGetSystemType(m_deviceID);

    // left/right hand
    bool leftHandOnly = false;

	leftHandOnly = clafIsLeftHanded(m_deviceID);

    // default information
	m_specifications.m_modelName = clafGetSystemName(m_deviceID);
    m_specifications.m_maxForce                      = 12.0;    // [N]
    m_specifications.m_maxForceStiffness             = 5000.0;  // [N/m]
    m_specifications.m_maxTorque                     = 0.0;     // [N*m]
    m_specifications.m_maxTorqueStiffness            = 0.0;     // [N*m/Rad]
    m_specifications.m_maxGripperTorque              = 0.0;     // [N]
    m_specifications.m_maxGripperTorqueStiffness     = 0.0;     // [N*m/m]
    m_specifications.m_maxLinearDamping              = 40.0;    // [N/(m/s)]
    m_specifications.m_workspaceRadius               = 0.075;   // [m]
    m_specifications.m_sensedPosition                = true;
    m_specifications.m_sensedRotation                = false;
    m_specifications.m_sensedGripper                 = false;
    m_specifications.m_actuatedPosition              = true;
    m_specifications.m_actuatedRotation              = false;
    m_specifications.m_actuatedGripper               = false;
    m_specifications.m_leftHand                      = true;
    m_specifications.m_rightHand                     = true;

    // setup information regarding device
    switch (m_deviceType)
    {
        //------------------------------------------------------------------
        // devices
        //------------------------------------------------------------------
		case (CLAF_DEVICE_MINI) :
        {
            m_specifications.m_modelName                     = "CLAF_Mini6";
            m_specifications.m_maxForce                      = 20.0;    // [N]
            m_specifications.m_maxForceStiffness             = 4000.0;  // [N/m]
            m_specifications.m_maxTorque                     = 0.2;     // [N*m]
            m_specifications.m_maxTorqueStiffness            = 1.0;     // [N*m/Rad]
            m_specifications.m_maxGripperTorque              = 0.0;     // [N]
            m_specifications.m_maxGripperTorqueStiffness     = 0.0;     // [N*m/m]
            m_specifications.m_maxLinearDamping              = 40.0;    // [N/(m/s)]
            m_specifications.m_workspaceRadius               = 0.15;    // [m]
            m_specifications.m_sensedPosition                = true;
            m_specifications.m_sensedRotation                = true;
            m_specifications.m_sensedGripper                 = false;
            m_specifications.m_actuatedPosition              = true;
            m_specifications.m_actuatedRotation              = true;
            m_specifications.m_actuatedGripper               = false;
            m_specifications.m_leftHand                      = true;
            m_specifications.m_rightHand                     = true;
        }
        break;
		default:
			break;
    }

    return (result);
}


//===========================================================================
/*!
    Close connection to the omega.x or delta.x device.

    \fn     int cDeltaDevice::close()
*/
//===========================================================================
int CRobotHapticComm::close()
{
    // check if the system has been opened previously
    //if (!m_systemReady) return (-1);

	int result = clafEnableGripperForce(CLAF_OFF);
	result = clafEnableForce(CLAF_OFF);

    // yes, the device is open so let's close it
	result = clafEnableExpertMode();
	result = clafEnableDevice(false);
	result = clafDisableExpertMode();

	result = clafClose();

    // update status
    m_systemReady = false;

    // reset force status
    statusEnableForcesFirstTime = true;

    return (result);
}


//===========================================================================
/*!
    Calibrate the omega.x or delta.x device.

    This function does nothing right now; the a_resetEncoders parameter is ignored.

    \fn     int cDeltaDevice::initialize(const bool a_resetEncoders = false)
    \param  a_resetEncoders Ignored; exists for forward compatibility.
    \return Always 0
*/
//===========================================================================
int CRobotHapticComm::initialize(const bool a_resetEncoders)
{
	int m_DeviceCount = clafGetDeviceCount();
	if (!m_DeviceCount)
	{
		cout << "No CLAF Haptic Device Detected!" << endl;
		return -1;
	}

	int error = 0;

	error = clafOpen();
	if (error < 0)
	{
		cout << "Open the CLAF Haptic Device Failed!" << endl;
		return 0;
	}
	m_bOpen = true;

	error = clafInit();
	if (error == 0)
	{
		cout << "Init the CLAF Haptic Device Failed!" << endl;
		return 0;
	}
	m_bInit = true;

	error = clafCalibrateDevice();
	if (error == 0)
	{
		cout << "Calibrate the CLAF Haptic Device Failed!" << endl;
		return 0;
	}
	m_bCalibrate = true;

	clafEnableExpertMode();

	error = clafEnableDevice(true);
	if (error == 0)
	{
		cout << "Failed to Enable Haptice Device!" << endl;
		return 0;
	}
	m_bDeviceEnable = true;

	clafDisableExpertMode();

	error = clafEnableForce(CLAF_ON);
	if (error == 0)
	{
		cout << "Failed to Enable Force Mode!" << endl;
		return 0;
	}
	m_bForceEnable = true;

	error = clafSetGravityCompensation(CLAF_ON);
	if (error == 0)
	{
		cout << "Failed to Set Gravity Compensation!" << endl;
		return 0;
	}

    return 1;
}

//===========================================================================
/*!
    Returns the number of devices available from this class of device.

    \fn      unsigned int cDeltaDevice::getNumDevices();
    \return  Returns the result
*/
//===========================================================================
unsigned int CRobotHapticComm::getNumDevices()
{
    // check if the system is available
    if (!m_systemAvailable) return (0);

	int result = clafGetDeviceCount();
    return (result);
}


int CRobotHapticComm::GetPosIncAndRotInc(CRobotMatrix& a_Matrix)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = 0;

	double M[16]= {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
	double temp_x= 0; double temp_y= 0; double temp_z= 0;//角度差
	double current_x, current_y, current_z;//当前角度
	double cur_pos_x, cur_pos_y, cur_pos_z;//位置
	double temp_posx= 0;double temp_posy= 0; double temp_posz= 0;//位置差
	int intX; int intY; int intZ;

	//error = dhdGetPosition(&_x, &_y, &_z, m_deviceID);

	error = clafGetPosition(&cur_pos_x, &cur_pos_y, &cur_pos_z);
	error = clafGetOrientationRad(&current_x, &current_y, &current_z);

	temp_x = current_x - m_last_anglex;
	temp_y = current_y - m_last_angley;
	temp_z = current_z - m_last_anglez;

	temp_posx = cur_pos_x*100  - m_last_posx;
	temp_posy = cur_pos_y*100  - m_last_posy;
	temp_posz = cur_pos_z*100  - m_last_posz;
	// compute rotation matrix
	M[0] = cos(temp_z)*cos(temp_y);
	M[1] = cos(temp_z)*sin(temp_y)*sin(temp_x) - sin(temp_z)*cos(temp_x);
	M[2] = cos(temp_z)*sin(temp_y)*cos(temp_x) + sin(temp_z)*sin(temp_x);

	M[4] = sin(temp_z)*cos(temp_y);
	M[5] = sin(temp_z)*sin(temp_y)*sin(temp_x) + cos(temp_z)*cos(temp_x);
	M[6] = sin(temp_z)*sin(temp_y)*cos(temp_x) - cos(temp_z)*sin(temp_x);

	M[8] = (-1)*sin(temp_y);
	M[9] = cos(temp_y)*sin(temp_x);
	M[10] = cos(temp_y)*cos(temp_x);

	M[3]  = temp_posx;
	M[7]  = temp_posy;
	M[11] = temp_posz;

	// record last angle
	m_last_posx = cur_pos_x * 100;
	m_last_posy = cur_pos_y * 100;
	m_last_posz = cur_pos_z * 100;

	m_last_anglex = current_x;
	m_last_angley = current_y;
	m_last_anglez = current_z;

	a_Matrix.SetRobotMatrix(M);

	return error;
}

//===========================================================================
/*!
    Read the position of the device. Units are meters [m].

    \fn     int cDeltaDevice::getPosition(cVector3d& a_position)
    \param  a_position  Return value.
    \return Return 0 if no error occurred.
*/
//===========================================================================

int CRobotHapticComm::getPosition(double &_x, double &_y, double &_z)
{
    // check if the system is available
    if (!m_systemAvailable) return (-1);

    int error = -1;

	error = clafGetPosition(&_x, &_y, &_z);

//#if !defined(_MACOSX) & !defined(_LINUX)
//    estimateLinearVelocity(a_position);
//#endif
    return (error);
}

int CRobotHapticComm::getRotation(double &_rx, double &_ry, double &_rz)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = -1;

	error = clafGetOrientationDeg(&_rx, &_ry, &_rz);

	//#if !defined(_MACOSX) & !defined(_LINUX)
	//    estimateLinearVelocity(a_position);
	//#endif
	return (error);
}

int CRobotHapticComm::getPosition_with_rate(double &_rate, double &_x, double &_y, double &_z)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = -1;

	error = clafGetPosition(&_x, &_y, &_z);

	_x = _rate * _x;
	_y = _rate * _y;
	_z = _rate * _z;
	//#if !defined(_MACOSX) & !defined(_LINUX)
	//    estimateLinearVelocity(a_position);
	//#endif
	return (error);
}

int CRobotHapticComm::geRotation_with_rate(double &_rate, double &_rx, double &_ry, double &_rz)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = -1;

	error = clafGetOrientationDeg(&_rx, &_ry, &_rz);

	_rx = _rate * _rx;
	_ry = _rate * _ry;
	_rz = _rate * _rz;
	//#if !defined(_MACOSX) & !defined(_LINUX)
	//    estimateLinearVelocity(a_position);
	//#endif
	return (error);
}

int CRobotHapticComm::getPositionInc(double &_x, double &_y, double &_z)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = 0;
	double current_x, current_y, current_z;

	if (CheckBtSwitch())
	{
		if (CheckBtState())
		{
			// check if DHD-API call is available
			error = clafGetPosition(&current_x, &current_y, &current_z);

			// record last angle
			m_last_posx= current_x*1000*(-1);
			m_last_posy= current_y*1000*(-1);
			m_last_posz= current_z*1000;
		}
	} 
	else
	{
		if (CheckBtState())
		{
			// check if DHD-API call is available
			error = clafGetPosition(&current_x, &current_y, &current_z);

			_x= current_x*1000*(-1)- m_last_posx;
			_y= current_y*1000*(-1)- m_last_posy;
			_z= current_z*1000- m_last_posz;

			// record last angle
			m_last_posx= current_x*1000*(-1);
			m_last_posy= current_y*1000*(-1);
			m_last_posz= current_z*1000;
		}
	}

	return error;
}


//===========================================================================
/*!
    Read the linear velocity of the device. Units are in [m/s].

    \fn     int cDeltaDevice::getLinearVelocity(cVector3d& a_linearVelocity)
    \param  a_linearVelocity  Return value.
    \return Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::getLinearVelocity(CGeoVector3D& a_linearVelocity)
{
    // check if the system is available
    if (!m_systemAvailable) return (-1);

    int error = 0;

//#if defined(_MACOSX) | defined(_LINUX)
//    double vx,vy,vz;
//    error = dhdGetLinearVelocity(&vx, &vy, &vz, m_deviceID);
//    m_linearVelocity.set(vx, vy, vz);
//#endif
//
//    a_linearVelocity = m_linearVelocity;

    return (error);
}


//===========================================================================
/*!
    Read the orientation frame of the device end-effector

    \fn     int cDeltaDevice::getRotation(cMatrix3d& a_rotation)
    \param  a_rotation  Return value.
    \return Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::getRotationInc(CRobotMatrix& a_rotation)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = 0;

	double M[16]= {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
	double temp_x= 0; double temp_y= 0; double temp_z= 0;
	double current_x, current_y, current_z;

	if (CheckBtSwitch())
	{
		if (CheckBtState())
		{
			// check if DHD-API call is available
			error = clafGetOrientationRad(&current_x, &current_y, &current_z);

			// record last angle
			m_last_anglex= current_x;
			m_last_angley= current_y;
			m_last_anglez= current_z;


		}
	} 
	else
	{
		if (CheckBtState())
		{
			// check if DHD-API call is available
			error = clafGetOrientationRad(&current_x, &current_y, &current_z);

			// compute rotation matrix
			M[0]= cos(temp_z)*cos(temp_y);
			M[1]= cos(temp_z)*sin(temp_y)*sin(temp_x)- sin(temp_z)*cos(temp_x);
			M[2]= cos(temp_z)*sin(temp_y)*cos(temp_x)+ sin(temp_z)*sin(temp_x);

			M[4]= sin(temp_z)*cos(temp_y);
			M[5]= sin(temp_z)*sin(temp_y)*sin(temp_x)+ cos(temp_z)*cos(temp_x);
			M[6]= sin(temp_z)*sin(temp_y)*cos(temp_x)- cos(temp_z)*sin(temp_x);

			M[8]= (-1)*sin(temp_y);
			M[9]= cos(temp_y)*sin(temp_x);
			M[10]= cos(temp_y)*cos(temp_x);

			// record last angle
			m_last_anglex= temp_x;
			m_last_angley= temp_y;
			m_last_anglez= temp_z;
		}
	}

	a_rotation.SetRobotMatrix(M);

	return error;
}

int CRobotHapticComm::getRotationInc(double& xr, double& yr, double& zr)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = 0;
	double current_x, current_y, current_z;

	if (CheckBtSwitch())
	{
		if (CheckBtState())
		{
			// check if DHD-API call is available
			error = clafGetOrientationRad(&current_x, &current_y, &current_z);

			// record last angle
			m_last_anglex= current_x*(-1);
			m_last_angley= current_y*(-1);
			m_last_anglez= current_z;


		}
	} 
	else
	{
		if (CheckBtState())
		{
			// check if DHD-API call is available
			error = clafGetOrientationRad(&current_x, &current_y, &current_z);

			xr= current_x*(-1)- m_last_anglex;
			yr= current_y*(-1)- m_last_angley;
			zr= current_z- m_last_anglez;

			// record last angle
			m_last_anglex= current_x*(-1);
			m_last_angley= current_y*(-1);
			m_last_anglez= current_z;
		}
	}

	return error;
}



//===========================================================================
/*!
    Read the gripper angle in radian.

    \fn     int cDeltaDevice::getGripperAngleRad(double& a_angle)
    \param  a_angle  Return value.
    \return Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::getGripperAngleRad(double& a_angle)
{
    // check if the system is available
    if (!m_systemAvailable) return (-1);

	int error = clafGetGripperAngleRad(&a_angle);

    return (error);
}

int CRobotHapticComm::getGripperAngleDeg(double& a_angle)
{
	// check if the system is available
	if (!m_systemAvailable) return (-1);

	int error = clafGetGripperAngleDeg(&a_angle);

	return (error);
}

//===========================================================================
/*!
    Send a force [N] to the haptic device

    \fn     int cDeltaDevice::setForce(cVector3d& a_force)
    \param  a_force  Force command to be applied to device.
    \return Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::setForce(double& x_force, double& y_force, double& z_force)
{
    // check if the system is available
    if (!m_systemAvailable) return (-1);

    // check if forces need to be enable (happens only once)
    if (statusEnableForcesFirstTime) { enableForces(true); }

	int error = clafSetForce(x_force, y_force, z_force);
    m_prevForce_x = x_force;
	m_prevForce_y = y_force;
	m_prevForce_z = z_force;
    return (error);
}

int CRobotHapticComm::setForceAndTorque(double& x_force, double& y_force, double& z_force, double& x_torque, double& y_torque, double& z_torque)
{
	if (!m_systemAvailable) return (-1);

	// check if forces need to be enable (happens only once)
	if (statusEnableForcesFirstTime) { enableForces(true); }

    if (abs(x_force) > abs(0.6* m_maxForce))
	{                
		x_force = x_force / abs(x_force) * abs(0.6*m_maxForce);
	}

	if (abs(y_force) > abs(0.6*m_maxForce))
	{
		y_force = y_force / abs(y_force) * abs(0.6*m_maxForce);
	}

	if (abs(z_force) > abs(0.6*m_maxForce))
	{
		z_force = z_force / abs(z_force) * abs(0.6*m_maxForce);
	}

	if (abs(x_torque) > abs(m_maxTorque))
	{
		x_torque = x_torque / abs(x_torque) * abs(m_maxTorque);
	}

	if (abs(y_torque) > abs(m_maxTorque))
	{
		y_torque = y_torque / abs(y_torque) * abs(m_maxTorque);
	}

	if (abs(z_torque) > abs(m_maxTorque))
	{
		z_torque = z_torque / abs(z_torque) * abs(m_maxTorque);
	}

	int error = clafSetForceAndTorque(x_force, y_force, z_force, x_torque, y_torque, z_torque);
	m_prevForce_x = x_force;
	m_prevForce_y = y_force;
	m_prevForce_z = z_force;
	m_prevTorque_x = x_torque;
	m_prevTorque_y = y_torque;
	m_prevTorque_z = z_torque;
	return (error);
}


//===========================================================================
/*!
    Send a torque [N*m] to the haptic device

    \fn     int cDeltaDevice::setTorque(cVector3d& a_torque)
    \param  a_torque Force command to be applied to device.
    \return Return 0 if no error occurred.
*/
//===========================================================================
//int CRobotHapticComm::setTorque(double& x_torque, double& y_torque, double& z_torque)
//{
//    // check if the system is available
//    if (!m_systemAvailable) return (-1);
//
//    // check if forces need to be enable (happens only once)
//    if (statusEnableForcesFirstTime) { enableForces(true); }
//
//    int error = dhdSetTorque(x_torque, y_torque, z_torque, m_deviceID);
//    m_prevTorque_x = x_torque;
//	m_prevTorque_y = y_torque;
//	m_prevTorque_z = z_torque;
//
//    return (error);
//}


//===========================================================================
/*!
    Send a torque [N*m] to the gripper

    \fn     int cDeltaDevice::setGripperTorque(double a_gripperTorque)
    \param  a_gripperTorque  Torque command to be sent to gripper.
    \return Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::setGripperTorque(double a_gripperTorque)
{
    // check if the system is available
    if (!m_systemAvailable) return (-1);

    // check if forces need to be enable (happens only once)
    if (statusEnableForcesFirstTime) { enableForces(true); }

	int error = 0;
    m_prevGripperTorque = a_gripperTorque;
    return (error);
}


//===========================================================================
/*!
    Send a force [N] and a torque [N*m] and gripper torque [N*m] to the haptic device.

    \fn     int cDeltaDevice::setForceAndTorqueAndGripper(cVector3d& a_force,
            cVector3d& a_torque, double a_gripperTorque)
    \param  a_force  Force command.
    \param  a_torque  Torque command.
    \param  a_gripperTorque  Gripper torque command.
    \return Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::setForceAndTorqueAndGripper(double& x_force, double y_force, double z_force, double& x_torque, double& y_torque, double& z_torque, double a_gripperTorque)
{
	if (!m_systemAvailable) return (-1);

	// check if forces need to be enable (happens only once)
	if (statusEnableForcesFirstTime) { enableForces(true); }

	if (abs(x_force) > abs(0.6* m_maxForce))
	{
		x_force = x_force / abs(x_force) * abs(0.6*m_maxForce);
	}

	if (abs(y_force) > abs(0.6*m_maxForce))
	{
		y_force = y_force / abs(y_force) * abs(0.6*m_maxForce);
	}

	if (abs(z_force) > abs(0.6*m_maxForce))
	{
		z_force = z_force / abs(z_force) * abs(0.6*m_maxForce);
	}

	if (abs(x_torque) > abs(m_maxTorque))
	{
		x_torque = x_torque / abs(x_torque) * abs(m_maxTorque);
	}

	if (abs(y_torque) > abs(m_maxTorque))
	{
		y_torque = y_torque / abs(y_torque) * abs(m_maxTorque);
	}

	if (abs(z_torque) > abs(m_maxTorque))
	{
		z_torque = z_torque / abs(z_torque) * abs(m_maxTorque);
	}

	int error = clafSetForceAndTorqueAndGripperForce(x_force, y_force, z_force, x_torque, y_torque, z_torque, a_gripperTorque);
	m_prevForce_x = x_force;
	m_prevForce_y = y_force;
	m_prevForce_z = z_force;
	m_prevTorque_x = x_torque;
	m_prevTorque_y = y_torque;
	m_prevTorque_z = z_torque;
	return (error);
}

//===========================================================================
/*!
    Enable/Disable the motors of the omega.x device.
    This function overrides the force button located at the base of the
    device or on the controller panel.

    \fn         int cDeltaDevice::enableForces(bool a_value)
    \param      a_value  force status.
    \return     Return 0 if no error occurred.
*/
//===========================================================================
int CRobotHapticComm::enableForces(bool a_value)
{
    // check if DHD-API call is available
    if (a_value)
    {
        // enable forces
		//clafEnableExpertMode();
		clafEnableForce(CLAF_ON);
		clafEnableGripperForce(CLAF_ON);
		//clafDisableExpertMode();
        statusEnableForcesFirstTime = false;
    }
    else
    {
        // disable forces
		//clafEnableExpertMode();
		clafEnableForce(CLAF_OFF);
		clafEnableGripperForce(CLAF_OFF);
		//clafDisableExpertMode();
    }

    return (0);
}

int CRobotHapticComm::enableGravityCompensation(bool a_value)
{
	int res = 0;

	if (a_value)
	{
		res = clafSetGravityCompensation(CLAF_ON);
	} 
	else
	{
		res = clafSetGravityCompensation(CLAF_OFF);
	}

	return res;
}


bool CRobotHapticComm::CheckBtState(void)
{
	if (!m_systemAvailable) return false;
	else
	{
		if (clafGetButton(0)==1)
		{
			m_bt_state_last= true;
			return true;
		}
		else
		{
			m_bt_state_last= false;
			return false;
		}
			
	}
}


bool CRobotHapticComm::CheckBtSwitch(void)
{
	if (!m_systemAvailable) return false;
	else
	{
		if (!m_bt_state_last && CheckBtState())
			return true;
		else
			return false;
	}
}



