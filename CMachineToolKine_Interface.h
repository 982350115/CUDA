#pragma once
#include "CGeoPoint3D.h"
#include "defines_typedef.h"

struct machineStructParas
{
	CGeoPoint3D _M; 
	CGeoPoint3D _V;
	CGeoPoint3D _L;
	CGeoPoint3D _D;
	double _TL;
};

class CMachineToolKine_Interface
{
public:
	CMachineToolKine_Interface();
	virtual ~CMachineToolKine_Interface();

	void initialParas(machineStructParas& _para);
	void initialParas(CGeoPoint3D& _M, CGeoPoint3D& _V, CGeoPoint3D& _L, CGeoPoint3D& _D, double& _TL);

	virtual std::vector<InfoPosMachineToolBlock> normal_solution(std::vector<InfoPosMachineToolBlock> _machineVals);
	virtual std::vector<InfoPosMachineToolBlock> inverse_solution(std::vector<InfoPosMachineToolBlock> _workpieceVals);

	virtual std::vector<InfoPosMachineTool> normal_solution(std::vector<InfoPosMachineTool> _machineVals);
	virtual std::vector<InfoPosMachineTool> inverse_solution(std::vector<InfoPosMachineTool> _workpieceVals, double HL_ = 0);

	virtual InfoPosMachineTool normal_solution(InfoPosMachineTool _machineVal) = 0;
	virtual InfoPosMachineTool inverse_solution(InfoPosMachineTool _workpieceVal, double HL_ = 0) = 0;

	double regularZeroAndOne(double _val);

protected:
	//CGeoVector3D M_; 
	//CGeoVector3D V_;
	//CGeoVector3D L_;
	//CGeoVector3D D_;

	double TL_ = 0;

	double Mx = 0;
	double My = 0;
	double Mz = 0;

	double Vx = 0;
	double Vy = 0;
	double Vz = 0;

	double Lx = 0;
	double Ly = 0;
	double Lz = 0;

	double Dx = 0; 
	double Dy = 0;
	double Dz = 0;
};

typedef std::shared_ptr<CMachineToolKine_Interface> PTR_CMachineToolKine;

