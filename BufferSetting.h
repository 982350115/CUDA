#pragma once
#include "CTriDexel.h"
#include "CMachineToolAddress.h"
#include "CDatabase_D.h"
#include "CDatabase_H.h"
#include "CDatabase_G.h"
#include "CDatabase_Order.h"
#include "CGCommonFunc.h"
#include "CRobotMatrix.h"
#include "defines_vtk.h"

enum GFrameID
{
	frame_G54 = 1, 
	frame_G55 = 2,
	frame_G56 = 3,
	frame_G57 = 4,
	frame_G58 = 5,
	frame_G59 = 6,
};

class BufferSetting
{
public:
	BufferSetting();
	~BufferSetting();

	static std::shared_ptr<BufferSetting> get_instance();
	static std::shared_ptr<BufferSetting> uniqueInstance;

	void                     initial();

	void					 G_set_all();
	CGPos6                   get_G54();
	CGPos6                   get_G55();
	CGPos6                   get_G56();
	CGPos6                   get_G57();
	CGPos6                   get_G58();
	CGPos6                   get_G59();
	CGPos6                   get_Ref();

	CRobotMatrix             get_frame_by_id(int _id_frame);
	CRobotMatrix             get_G54_Frame();
	CRobotMatrix             get_G55_Frame();
	CRobotMatrix             get_G56_Frame();
	CRobotMatrix             get_G57_Frame();
	CRobotMatrix             get_G58_Frame();
	CRobotMatrix             get_G59_Frame();
	CRobotMatrix             get_Ref_Frame();
	CGeoPoint3D              get_Ref_Point();

	void                     set_frame_fixture_in_default(CRobotParaEuler _para);
	CRobotMatrix             get_frame_fixture_in_default();

	void                     set_default_Frame(GFrameID _ID); // 
	CRobotMatrix             get_default_Frame();

	CGPos6                   Pos_G54;
	CGPos6                   Pos_G55;
	CGPos6                   Pos_G56;
	CGPos6                   Pos_G57;
	CGPos6                   Pos_G58;
	CGPos6                   Pos_G59;
	CGPos6                   Pos_Ref;
	CGPos6                   Pos_def;					// 缺省坐标系，在G54~G59中选一个缺省坐标系，他代表编程时的坐标系，这个在坐标系通常同时也是工件和夹具的坐标系
	GFrameID                 frame_id_def = frame_G54;
	CRobotMatrix             frame_fixture_in_default;  // 在多个工件的情况下，编程的坐标系Pos_def可能是任意一个，那么夹具坐标系就是

	CRobotMatrix			 frame_G54_in_M;
	CRobotMatrix			 frame_G55_in_M;
	CRobotMatrix			 frame_G56_in_M;
	CRobotMatrix			 frame_G57_in_M;
	CRobotMatrix			 frame_G58_in_M;
	CRobotMatrix			 frame_G59_in_M;
	CRobotMatrix			 frame_Ref_in_M;
	CGeoPoint3D              point_Ref_in_M;
////////////////////////////////////////////////////////////////////
	void					 D_clear_all();
	void					 D_update_all(std::vector<addressInfo> _infos);

	void					 H_clear_all();
	void					 H_update_all(std::vector<addressInfo> _infos);

	std::vector<addressInfo> D_get_all_db();

	void					 D_clear(int _key);
	void					 D_insert(int _key, double _val);
	int						 D_number();
	bool					 D_if_have(int _key);
	double					 D_get(int _key);
	std::vector<addressInfo> D_get_all();

	void					 H_clear(int _key);
	void					 H_insert(int _key, double _val);
	int						 H_number();
	bool					 H_if_have(int _key);
	double					 H_get(int _key);
	std::vector<addressInfo> H_get_all();

	CMachineToolAddress		 D_address;
	CMachineToolAddress		 H_address;

	CDatabase_D				 dbTool_D;
	CDatabase_H				 dbTool_H;
	CDatabase_G				 dbTool_G;
	CDatabase_Order          dbTool_F;
////////////////////////////////////////////////////////////////////
	std::vector<InfoOrdersCp> get_standard_orders();
////////////////////////////////////////////////////////////////////
	void setActivePointer_triDexelWorkpiece(std::shared_ptr<CTriDexel> _active_w);
	void setActivePointer_triDexelTool(std::shared_ptr<CTriDexel> _active_t);
	void setActivePointer_meshTool(std::shared_ptr<CFCLObject> _active_t);
	std::shared_ptr<CTriDexel>  getActivePointer_triDexelWorkpiece();
	std::shared_ptr<CTriDexel>  getActivePointer_triDexelTool();
	std::shared_ptr<CFCLObject> getActivePointer_meshTool();

	//std::vector<repository_simu> 
	bool if_simulate = true;

	// 激活的实时计算指针
	// 激活的工件指针
	std::shared_ptr<CTriDexel>  activeTriDexel_workpiece;
	// 激活的工具指针
	std::shared_ptr<CTriDexel>  activeTriDexel_tool;
	std::shared_ptr<CFCLObject> activeMesh_tool;

	// 多线程
	std::thread::id main_thread_id;


};

