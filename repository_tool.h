#pragma once
#include "repository.h"
#include "robot_module.h"
#include "CFCLObject.h"
#include "CTriDexel.h"
#include "repository_machineNode.h"
#include "../CAMToolsOCCDll/COCCCylinder.h"
#include "InfoSetting.h"
#include "VTK_Coord.h"
#include "CDelaunayToolInterface.h"
class CGAL_model_STL;

class CAMTOOLSQILIB_EXPORT repository_tool : public repository_machineNode
{
public:
	repository_tool();
	virtual ~repository_tool();

	virtual vtkActor_ptr					   import_stl_model_without_refresh(QString _pathString);
	virtual void							   set_Move(InfoPosMachineTool _infos);
	virtual void							   set_InitialState(InfoSetting _sets);
	virtual void							   activate();

	//void									   import_cgal_model(QString _pathString);
public:
	// 序列化
	virtual QJsonObject						   output_Json();
	virtual void							   init_by_Json(QJsonObject& rootObject) {}

public:
	std::string								   get_path() { return _stl_path; }
	InfoSetting								   get_info() { return _sets_part; }
	void									   set_info(InfoSetting _info) { _sets_part = _info; }

	void									   create_tool(InfoSetting _sets_info);
	void									   create_tool_flatEnd(InfoSetting _sets_info);
	void									   create_tool_ballEnd(InfoSetting _sets_info);
	void									   create_tool_Tshape(InfoSetting _sets_info);

	std::shared_ptr<CTriDexel>				   create_tool_dexel();
	std::vector<std::shared_ptr<CTriDexel>>    create_tool_sweep_dexeles(InfoPosMachineToolBlock& _infos);

	//std::shared_ptr<CTriDexel>			   create_tool_sweep_dexel(double _tool_len, InfoPosMachineToolBlock& _infos);
	//std::shared_ptr<CTriDexel>			   create_tool_sweep_dexel(InfoPosMachineToolBlock& _infos);
	//CGAL临时移除
	//vtkActor_ptr create_tool_sweep_dexel(double _tool_len, InfoPosMachineToolBlock& _infos, std::shared_ptr<CTriDexel>& output_dexel);
	//vtkActor_ptr create_tool_sweep_dexel(InfoPosMachineToolBlock& _infos, std::shared_ptr<CTriDexel>& output_dexel);
private:
	std::string					_stl_path;
	InfoSetting					_sets_part;
	COCCCylinder				c_tool;
	VTK_Coord					tool_end_frame;
	robot_module_ptr			tool_module;
	
public:
	std::shared_ptr<CFCLObject> tool_mesh;
	vtkSmartPointer<vtkActor>   tool_actor;
	//std::shared_ptr<CGAL_model_STL> cgal_tool; //CGAL临时移除
	
	// Delaunay新方法
	InfoTool temp_info;
	std::shared_ptr<CDelaunayToolInterface>    tool_Delaunay;
	void                                       create_Delaunay_tool(InfoTool& _info);
};

typedef std::shared_ptr<repository_tool> PTR_repository_tool;