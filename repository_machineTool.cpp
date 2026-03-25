#include "stdafx.h"
#include "CAMToolsQiPlugin.h"
#include "repository_machineTool.h"
#include "defines_qt.h"
#include "defines_icon.h"
#include "command_concrete.h"
#include "repository_machineNode_Base.h"
#include "repository_machineNode_X.h"
#include "repository_machineNode_Y.h"
#include "repository_machineNode_Z.h"
#include "repository_machineNode_A.h"
#include "repository_machineNode_B.h"
#include "repository_machineNode_C.h"
#include "repository_machineNode_S.h"
#include "repository_tools.h"

#include "CMachineToolKine_SpindleASpindleB.h"
#include "CMachineToolKine_SpindleBSpindleA.h"
#include "CMachineToolKine_SpindleCSpindleA.h"
#include "CMachineToolKine_SpindleCSpindleB.h"
#include "CMachineToolKine_SpindleATableB.h"
#include "CMachineToolKine_SpindleATableC.h"
#include "CMachineToolKine_SpindleBTableA.h"
#include "CMachineToolKine_SpindleBTableC.h"
#include "CMachineToolKine_TableATableB.h"
#include "CMachineToolKine_TableATableC.h"
#include "CMachineToolKine_TableBTableA.h"
#include "CMachineToolKine_TableBTableC.h"
#include <QString>
#include "CGeoPoint3D.h"



repository_machineTool::repository_machineTool()
{
	name_ = "新机床";
	type_name_ = "machine";
	icon_string_ = STATION_16_ICON;

	std::shared_ptr<command_machine> c = std::make_shared<command_machine>();
	set_command(c);

	connect(this, SIGNAL(signal_updataTree()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdataTree()));

	// 仿真相关
	simu_timer_ptr = std::make_shared<QTimer>();
	connect(&(*simu_timer_ptr), SIGNAL(timeout()), this, SLOT(slotOnTimerOut()));

	// 换刀相关
	connect(&(*singleton<repository_machineNode_S>::get_instance()), SIGNAL(signal_updataToolDone()), this, SLOT(slotToolChangeDone()));
	
}

repository_machineTool::~repository_machineTool()
{

}

std::vector<PTR_robot_component> repository_machineTool::collectAllEntities()
{
	std::vector<PTR_robot_component> res;

	std::vector<PTR_robot_component> all_components = this->get_all_sub_components<robot_component>();

	for (int i = 0; i < all_components.size(); i++)
	{
		if (all_components.at(i)->type_name() != "frame")
		{
			res.push_back(all_components.at(i));
		}
	}

	return res;
}

bool repository_machineTool::hasEntity(std::string _name)
{
	bool res = false;

	std::vector<PTR_robot_component> all_entities = collectAllEntities();

	int num = all_entities.size();
	for (int i = 0; i < num; i++)
	{
		if (all_entities[i]->get_name() == _name)
		{
			res = true;
			break;
		}
	}

	return res;
}

bool repository_machineTool::getEntity_X(PTR_repository_machineNode& part_X_)
{
	bool res = false;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "X")
		{
			part_X_ = std::static_pointer_cast<repository_machineNode_X>(p);
			return true;
		}
	}

	return res;
}

bool repository_machineTool::getEntity_Y(PTR_repository_machineNode& part_Y_)
{
	bool res = false;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "Y")
		{
			part_Y_ = std::static_pointer_cast<repository_machineNode_Y>(p);
			return true;
		}
	}

	return res;
}

bool repository_machineTool::getEntity_Z(PTR_repository_machineNode& part_Z_)
{
	bool res = false;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "Z")
		{
			part_Z_ = std::static_pointer_cast<repository_machineNode_Z>(p);
			return true;
		}
	}

	return res;
}

bool repository_machineTool::getEntity_A(PTR_repository_machineNode& part_A_)
{
	bool res = false;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "A")
		{
			part_A_ = std::static_pointer_cast<repository_machineNode_A>(p);
			return true;
		}
	}

	return res;
}

bool repository_machineTool::getEntity_B(PTR_repository_machineNode& part_B_)
{
	bool res = false;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "B")
		{
			part_B_ = std::static_pointer_cast<repository_machineNode_B>(p);
			return true;
		}
	}

	return res;
}

bool repository_machineTool::getEntity_C(PTR_repository_machineNode& part_C_)
{
	bool res = false;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "C")
		{
			part_C_ = std::static_pointer_cast<repository_machineNode_C>(p);
			return true;
		}
	}

	return res;
}

std::vector<robot_module_ptr> repository_machineTool::getModules_down()
{
	std::vector<robot_module_ptr> res_module;

	PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

	int num_stru = _base_part->num_subNodes();
	if (num_stru == 2)
	{
		//PTR_repository_machineNode _down_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(1));
		//PTR_repository_machineNode _up_part = _base_part->getSubNode(0);
		PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

		std::vector<PTR_robot_component> all_components = _down_part->get_all_sub_components<robot_component>();

		int num_comps = all_components.size();
		for (int i = 0; i < num_comps; i++)
		{
			if (all_components.at(i)->type_name() == "subPart")
			{
				res_module.push_back(std::static_pointer_cast<robot_module>(all_components.at(i)));
			}
		}
	}
	
	return res_module;
}

std::vector<robot_module_ptr> repository_machineTool::getModules_handle()
{
	std::vector<robot_module_ptr> res_module;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && (p->get_name() == "刀柄" || p->get_name() == "加长杆" || p->get_name() == "刀具"))
		{
			int num = std::static_pointer_cast<repository_machineNode>(p)->num_components();
			
			for (int i = 0; i < num; i++)
			{
				robot_component_ptr sub_model = std::static_pointer_cast<repository_machineNode>(p)->component_n(i);

				if (sub_model->type_name() == "subPart")
				{
					res_module.push_back(std::static_pointer_cast<robot_module>(sub_model));
				}
			}
		}
	}

	return res_module;
}

std::vector<robot_module_ptr> repository_machineTool::getModule_tool()
{
	std::vector<robot_module_ptr> res_module;

	std::vector<PTR_robot_component> all_parts = collectAllEntities();
	for (auto p : all_parts)
	{
		if (p->type_name() == "nodePart" && p->get_name() == "刀具")
		{
			int num = std::static_pointer_cast<repository_machineNode>(p)->num_components();

			for (int i = 0; i < num; i++)
			{
				robot_component_ptr sub_model = std::static_pointer_cast<repository_machineNode>(p)->component_n(i);

				if (sub_model->type_name() == "subPart")
				{
					res_module.push_back(std::static_pointer_cast<robot_module>(sub_model));
				}
			}
		}
	}

	return res_module;
}

void repository_machineTool::tree_sendMoveInfos(InfoPosMachineTool _infos)
{
	std::vector<PTR_robot_component> all_comps = collectAllEntities();
	int num = all_comps.size();

	for (int i = 0; i < num; i++)
	{
		if (all_comps.at(i)->type_name() == "nodePart")
		{
			PTR_repository_machineNode one_node = std::static_pointer_cast<repository_machineNode>(all_comps.at(i));
			one_node->set_Move(_infos);
		}
	}
}

bool repository_machineTool::if_load_machine()
{
	PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

	int num_stru = _base_part->num_subNodes();
	if (num_stru > 0)
		return true;
	else
		return false;
}

machine_type repository_machineTool::machineType()
{
	machine_type res_type = wrong;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		//int num_stru = _base_part->num_components();
		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			PTR_repository_machineNode _up_part = _base_part->getSubNode(0);
			PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

			// 如果上下各有转动轴，则为hybrid类型
			if (_up_part->ifTreeHasABCAxis() && _down_part->ifTreeHasABCAxis())
			{
				res_type = hybrid;
				return res_type;
			}
			// 如果上面有转动轴，下面没有转动轴
			else if (_up_part->ifTreeHasABCAxis() && !_down_part->ifTreeHasABCAxis())
			{
				res_type = spindle;
				return res_type;
			}
			else
			{
				res_type = table;
				return res_type;
			}

		} 
		else
		{
			QMessageBox::warning(nullptr, "警告！", "结构错误，应该有平台-主轴两条支链！");
		}
	}
	else
	{
		QMessageBox::warning(nullptr, "警告！", "结构错误，缺少基体！");
	}

	return res_type;
}

machine_mode repository_machineTool::machineMode(machine_type _type)
{
	machine_mode res_mode = node_wrong;

	switch (_type)
	{
	case table:
		res_mode = machineMode_Table();
		break;
	case spindle:
		res_mode = machineMode_Spindle();
		break;
	case hybrid:
		res_mode = machineMode_Hybrid();
		break;
	default:
		break;
	}

	return res_mode;
}

machine_mode repository_machineTool::machineMode_Hybrid()
{
	machine_mode res_mode = node_wrong;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			//PTR_repository_machineNode _up_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(0));
			//PTR_repository_machineNode _down_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(1));
			PTR_repository_machineNode _up_part   = _base_part->getSubNode(0);
			PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

			// 如果上面的一个是A轴
			if (_up_part->ifTreeHasAxis_A())
			{
				if (_down_part->ifTreeHasAxis_B())
				{
					res_mode = spindleA_tableB;
				}
				else if (_down_part->ifTreeHasAxis_C())
				{
					res_mode = spindleA_tableC;
				}
			}
			// 如果上面的一个是B轴
			else if (_up_part->ifTreeHasAxis_B())
			{
				if (_down_part->ifTreeHasAxis_A())
				{
					res_mode = spindleB_tableA;
				}
				else if (_down_part->ifTreeHasAxis_C())
				{
					res_mode = spindleB_tableC;
				}
			}

		}
	}

	return res_mode;
}

machine_mode repository_machineTool::machineMode_Spindle()
{
	machine_mode res_mode = node_wrong;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			//PTR_repository_machineNode _up_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(0));

			PTR_repository_machineNode _up_part = _base_part->getSubNode(0);

			// 如果上面的一个是A轴
			std::vector<std::string> axis_name = _up_part->getABCAxis();

			if (axis_name.size() == 2)
			{
				if (axis_name[0] == "A" && axis_name[1] == "B")
				{
					res_mode = spindleA_spindleB;
				}
				else if (axis_name[0] == "B" && axis_name[1] == "A")
				{
					res_mode = spindleB_spindleA;
				}
				else if (axis_name[0] == "C" && axis_name[1] == "A")
				{
					res_mode = spindleC_spindleA;
				}
				else if (axis_name[0] == "C" && axis_name[1] == "B")
				{
					res_mode = spindleC_spindleB;
				}
			} 
			else if (axis_name.size() == 1)
			{
				if (axis_name[0] == "A")
				{
					res_mode = spindleA_spindleB;
				} 
				else if (axis_name[0] == "B")
				{
					res_mode = spindleB_spindleA;
				}
				else if (axis_name[0] == "C")
				{
					res_mode = spindleC_spindleA;
				}
			}
		}
	}

	return res_mode;
}

machine_mode repository_machineTool::machineMode_Table()
{
	machine_mode res_mode = node_wrong;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			//PTR_repository_machineNode _up_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(0));
			//PTR_repository_machineNode _down_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(1));
			PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

			// 如果上面的一个是A轴
			std::vector<std::string> axis_name = _down_part->getABCAxis();

			if (axis_name.size() == 2)
			{
				if (axis_name[0] == "A" && axis_name[1] == "B")
				{
					res_mode = tableA_tableB;
				}
				else if (axis_name[0] == "A" && axis_name[1] == "C")
				{
					res_mode = tableA_tableC;
				}
				else if (axis_name[0] == "B" && axis_name[1] == "A")
				{
					res_mode = tableB_tableA;
				}
				else if (axis_name[0] == "B" && axis_name[1] == "C")
				{
					res_mode = tableB_tableC;
				}
			}
			else if (axis_name.size() == 1)
			{
				if (axis_name[0] == "A")
				{
					res_mode = tableA_tableB;
				}
				else if (axis_name[0] == "B")
				{
					res_mode = tableA_tableB;
				}
				else if (axis_name[0] == "C")
				{
					res_mode = tableA_tableC;
				}
			}
			else
			{
				res_mode = tableA_tableC;
			}
		}
	}

	return res_mode;
}

machineStructParas repository_machineTool::collectPara_Hybrid()
{
	machineStructParas res_para;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			//PTR_repository_machineNode _up_part   = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(0));
			//PTR_repository_machineNode _down_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(1));
			PTR_repository_machineNode _up_part   = _base_part->getSubNode(0);
			PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

			// 如果上面的一个是A轴
			CGeoPoint3D p_spindle     = _up_part->getTreeFirstVec();
			CGeoPoint3D p_table       = _down_part->getTreeFirstVec();
			CGeoPoint3D p_table_end   = _down_part->getTreeEndVec() - p_table;
			CGeoPoint3D p_spindle_end = _up_part->getTreeEndVec() - p_spindle;

			res_para._M  = p_spindle;
			res_para._V  = p_table;
			res_para._L  = p_table_end;
			res_para._TL = p_spindle_end.Lenght();

		}
	}

	return res_para;
}

machineStructParas repository_machineTool::collectPara_Spindle()
{
	machineStructParas res_para;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			//PTR_repository_machineNode _up_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(0));
			//PTR_repository_machineNode _down_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(1));
			PTR_repository_machineNode _up_part   = _base_part->getSubNode(0);
			PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

			// 如果上面的一个是A轴
			CGeoPoint3D p_spindle1    = _up_part->getTreeFirstVec();
			CGeoPoint3D p_spindle2    = _up_part->getTreeSecondVec();
			CGeoPoint3D p_table_end   = _down_part->getTreeEndVec();
			CGeoPoint3D p_spindle_end = _up_part->getTreeEndVec() - p_spindle2;

			res_para._M  = p_spindle1;
			res_para._V  = p_spindle2 - p_spindle1;
			res_para._L  = p_table_end;
			res_para._TL = p_spindle_end.Lenght();
		}
	}

	return res_para;
}

machineStructParas repository_machineTool::collectPara_Table()
{
	machineStructParas res_para;

	int num_base = this->num_components();
	if (num_base == 1)
	{
		PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

		int num_stru = _base_part->num_subNodes();
		if (num_stru == 2)
		{
			//PTR_repository_machineNode _up_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(0));
			//PTR_repository_machineNode _down_part = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(1));
			PTR_repository_machineNode _up_part = _base_part->getSubNode(0);
			PTR_repository_machineNode _down_part = _base_part->getSubNode(1);

			// 如果上面的一个是A轴
			CGeoPoint3D p_spindle1 = _down_part->getTreeFirstVec();
			CGeoPoint3D p_spindle2 = _down_part->getTreeSecondVec();
			CGeoPoint3D p_table_end = _down_part->getTreeTableEndVec();
			CGeoPoint3D p_spindle_end = _up_part->getTreeEndVec();

			res_para._M = p_spindle1;
			res_para._V = p_spindle2 - p_spindle1;
			res_para._L = p_table_end - p_spindle2;
			res_para._D = p_spindle_end;
		}
	}

	return res_para;
}

void repository_machineTool::setKinematicTool()
{
	machine_type  type_ = machineType();
	machine_mode  mode_ = machineMode(type_);

	switch (type_)
	{
	case table:
		kine_structPara = collectPara_Table();
		break;
	case spindle:
		kine_structPara = collectPara_Spindle();
		break;
	case hybrid:
		kine_structPara = collectPara_Hybrid();
		break;
	default:
		break;
	}

	switch (mode_)
	{
	case tableA_tableB:
		kine_tool_ptr = std::make_shared<CMachineToolKine_TableATableB>();
		break;
	case tableA_tableC:
		kine_tool_ptr = std::make_shared<CMachineToolKine_TableATableC>();
		break;
	case tableB_tableA:
		kine_tool_ptr = std::make_shared<CMachineToolKine_TableBTableA>();
		break;
	case tableB_tableC:
		kine_tool_ptr = std::make_shared<CMachineToolKine_TableBTableC>();
		break;
	case spindleA_spindleB:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleASpindleB>();
		break;
	case spindleA_tableB:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleATableB>();
		break;
	case spindleA_tableC:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleATableC>();
		break;
	case spindleB_spindleA:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleBSpindleA>();
		break;
	case spindleB_tableA:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleBTableA>();
		break;
	case spindleB_tableC:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleBTableC>();
		break;
	case spindleC_spindleA:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleCSpindleA>();
		break;
	case spindleC_spindleB:
		kine_tool_ptr = std::make_shared<CMachineToolKine_SpindleCSpindleB>();
		break;
	default:
		kine_tool_ptr = std::make_shared<CMachineToolKine_TableATableC>();
		break;
	}

	kine_tool_ptr->initialParas(kine_structPara);
}

//////////////////////////////////////////////////////////////////运动仿真

void repository_machineTool::set_simulate_path_3Axis(std::vector<InfoPosMachineToolBlock_Tool>& _inputPath)
{
	path_to_activate.clear();

	//原始轨迹一般都是工件坐标系轨迹
	int num = _inputPath.size();
	for (int i = 0; i < num; i++)
	{
		path_to_activate.push_back(_inputPath.at(i));
	}

	// 识别加载第一个刀具
	if (num > 0) // 如果轨迹有刀具需要
	{
		int id = -1;
		for (int i = 0; i < num; i++)
		{
			if (_inputPath.at(i).tool_id > 0)
			{
				id = _inputPath.at(i).tool_id;
				break;
			}
		}
		// 获取第一个刀具名称
		changeTool(id);
		simulate_prepare_3Axis();
	}
}

void repository_machineTool::set_simulate_path(std::vector<InfoPosMachineToolBlock_Tool>& _inputPath)
{
	if (if_load_machine())
		set_simulate_path_5Axis(_inputPath);
	//else
	//	set_simulate_path_3Axis(_inputPath);
}

void repository_machineTool::set_simulate_path_5Axis(std::vector<InfoPosMachineToolBlock_Tool>& _inputPath)
{
	path_to_activate.clear();

	//原始轨迹一般都是工件坐标系轨迹
	int num = _inputPath.size();
	for (int i = 0; i < num; i++)
	{
		path_to_activate.push_back(_inputPath.at(i));
	}

	// 识别加载第一个刀具
	if (num > 0) // 如果轨迹有刀具需要
	{
		int id = -1;
		for (int i = 0; i < num; i++)
		{
			if (_inputPath.at(i).tool_id > 0)
			{
				id = _inputPath.at(i).tool_id;
				break;
			}
		}
		// 获取第一个刀具名称
		changeTool(id);
		simulate_prepare_5Axis();
	}
}

void repository_machineTool::simulate_prepare_3Axis()
{
	// 如果有轨迹
	simu_path_counter = 0;		   //记录仿真到轨迹哪个位置的计数器
	simu_block_counter = 0;        //记录仿真到轨迹哪个G代码模块的计数器
	simu_point_counter = 0;        //记录仿真到轨迹哪个位置的计数器
	cutting_length = 0;			   // 累计加工长度
	path_to_simu.clear();

	if (path_to_activate.size() != 0)
	{
		// 分析机床运动学
		//setKinematicTool();

		for (int i = 0; i < path_to_activate.size(); i++)
		{
			InfoPosMachineToolBlock_Tool aToolPath;
			aToolPath.tool_id = path_to_activate.at(i).tool_id;

			//aToolPath.one_tool_trace = kine_tool_ptr->inverse_solution(path_to_activate.at(i).one_tool_trace);

			path_to_simu.push_back(aToolPath);
		}

		// 整理干涉检验数据
		//createCollisionScene();
	}
}

void repository_machineTool::simulate_prepare_5Axis()
{
	// 如果有轨迹
	simu_path_counter = 0;		   //记录仿真到轨迹哪个位置的计数器
	simu_block_counter = 0;        //记录仿真到轨迹哪个G代码模块的计数器
	simu_point_counter = 0;        //记录仿真到轨迹哪个位置的计数器
	cutting_length = 0;			   // 累计加工长度
	path_to_simu.clear();

	if (path_to_activate.size() != 0)
	{
		// 分析机床运动学
		setKinematicTool();

		for (int i = 0; i < path_to_activate.size(); i++)
		{
			InfoPosMachineToolBlock_Tool aToolPath;
			aToolPath.tool_id = path_to_activate.at(i).tool_id;

			aToolPath.one_tool_trace = kine_tool_ptr->inverse_solution(path_to_activate.at(i).one_tool_trace);

			path_to_simu.push_back(aToolPath);
		}

		// 整理干涉检验数据
		createCollisionScene();
	}
}


bool repository_machineTool::if_can_simulate()
{
	int num = path_to_simu.size();
	if (num != 0)
	{
		return true;
	} 
	else
	{
		return false;
	}
}

void repository_machineTool::simulate_Start()
{
	// 如果逆解后轨迹不为零
	bool res_simu = if_can_simulate();

	if (res_simu == true)
	{
		BufferWarning::get_instance()->clear_info(); // 清空显示
		simu_timer_ptr->start(simu_timer_period);
		// 控制多长刀位点显示一次
		cutting_length = 0;
	}
	else
	{
		QMessageBox::warning(nullptr, "警告！", "仿真内存为空，需要在轨迹树中激活有效轨迹！");
	}
}

void repository_machineTool::simulate_Stop()
{
	simu_timer_ptr->stop();

	simu_path_counter = 0;        //记录仿真到轨迹哪个位置的计数器
	simu_block_counter = 0;        //记录仿真到轨迹哪个G代码模块的计数器
	simu_point_counter = 0;        //记录仿真到轨迹哪个位置的计数器
	cutting_length = 0;			   // 累计加工长度
}

void repository_machineTool::simulate_Pause()
{
	simu_timer_ptr->stop();
}

void repository_machineTool::simulate_GoOn()
{
	simu_timer_ptr->start();
}

void repository_machineTool::createSimuThread(QJsonObject _rootObj)
{
	simu_machine_ptr = std::make_shared<repository_machineTool_simuThread>(nullptr, _rootObj);

	connect(&(*simu_machine_ptr), SIGNAL(sendUpdateSignal()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdateRender()));
	connect(&(*simu_machine_ptr), SIGNAL(sendUpdateSignal_Tree()), CAMToolsQiPlugin::camtools_plugin_ptr_, SLOT(slotUpdataTree()));

	//simu_machine_ptr->set_mobile_matrixes(m_mobile_current_matrix);
	simu_machine_ptr->start();
}

void repository_machineTool::update()
{
	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
}

void repository_machineTool::stop_simulate_inThread()
{
	if_simu_inThread = false;
}

void repository_machineTool::slotSetMachineCoord(CRobotParaEuler _euler)
{
	E_modelCoord_to_machineCoord = _euler;
	T_model_to_machine.SetRobotMatrix(_euler);
}

void repository_machineTool::slot_simulate_onePoint(int _line_id)
{
	CInfoCollisions res_cols;
	bool if_block_collide = false;

	int path_tool_counter = 0;
	InfoPosMachineToolBlock the_selected_block;

	// 仿真计算
	int path_size = path_to_simu.size();
	while(path_size != 0 && path_tool_counter < path_size) // 当有轨迹可仿真，并且仿真计数器也就是已经仿真的点数少于总点数时，也可以理解为还没仿真完整个轨迹时
	{
		InfoPosMachineToolBlock_Tool current_path = path_to_simu.at(path_tool_counter);

		if (_line_id > current_path.get_start_lineID() && _line_id < current_path.get_end_lineID())
		{
			the_selected_block = current_path.get_block_by_id(_line_id);
			changeTool(current_path.tool_id);
			break;
		}
		else
		{
			path_tool_counter++;
		}
	}

	int point_size = the_selected_block.one_block.size();
	for (int i = 0; i < point_size; i++)
	{
		// 获取当前仿真点
		InfoPosMachineTool this_pt = the_selected_block.one_block.at(i);

		// 碰撞测试
		if (if_block_collide == false)
		{
			tree_sendMoveInfos(this_pt);
			res_cols = collide_tool.collide_detect();
		}

		// 处理碰撞警告
		if (res_cols.all_infos.size() != 0 && if_block_collide == false) //如果有碰撞信息，而且之前没有碰撞，就显示
		{
			res_cols.G_id		= the_selected_block.Gcode_id;
			res_cols.Gcode_line = the_selected_block.Gcode_line;

			BufferWarning::get_instance()->push_info(res_cols);
			res_cols.reset();
			if_block_collide = true; //这个模块已经有碰撞了
		}

		// 仿真更新
		emit sendUpdateSignal();
	}
}

CRobotParaEuler repository_machineTool::get_M_model_to_machine()
{
	return E_modelCoord_to_machineCoord;
}

void repository_machineTool::simulate_inThread()
{
	CInfoCollisions res_cols;

	// 仿真计算
	int path_size = path_to_simu.size();
	if (path_size != 0) // 当有轨迹可仿真，并且仿真计数器也就是已经仿真的点数少于总点数时，也可以理解为还没仿真完整个轨迹时
	{
		for (int i_path = 0; i_path < path_size; i_path++)
		{
			InfoPosMachineToolBlock_Tool current_path = path_to_simu.at(i_path);
			changeTool(current_path.tool_id);

			int block_size = current_path.one_tool_trace.size();

			for (int i_block = 0; i_block < block_size; i_block++)
			{
				InfoPosMachineToolBlock current_block = current_path.one_tool_trace.at(i_block);
				bool if_block_collide = false; // 这个模块是否已经有碰撞了

				int point_size = current_block.one_block.size();
				for (int i_point = 0; i_point < point_size; i_point++)
				{
					if (if_simu_inThread == true)
					{
						// 获取当前仿真点
						InfoPosMachineTool this_pt = current_block.one_block.at(i_point);

						// 碰撞测试
						if (if_block_collide == false)
						{
							tree_sendMoveInfos(this_pt);
							res_cols = collide_tool.collide_detect();

							// 处理碰撞警告
							if (res_cols.all_infos.size() != 0 && if_block_collide == false) //如果有碰撞信息，而且之前没有碰撞，就显示
							{
								res_cols.G_id = current_block.Gcode_id;
								res_cols.Gcode_line = current_block.Gcode_line;

								BufferWarning::get_instance()->push_info(res_cols);
								res_cols.reset();
								if_block_collide = true; //这个模块已经有碰撞了

								emit sendUpdateSignal();
							}

						}
						else
						{
							continue;
						}
					}
					else
					{
						break;
					}
					
				}
				emit sendUpdateSignal();
			}
		}	
	}
}

void repository_machineTool::slotOnTimerOut()
{
	CInfoCollisions res_cols;

	// 仿真计算
	int path_size = path_to_simu.size();
	if (path_size != 0 && simu_path_counter < path_size) // 当有轨迹可仿真，并且仿真计数器也就是已经仿真的点数少于总点数时，也可以理解为还没仿真完整个轨迹时
	{
		InfoPosMachineToolBlock_Tool current_path = path_to_simu.at(simu_path_counter);

		bool if_block_collide = false; // 这个模块是否已经有碰撞了

		int block_size = current_path.one_tool_trace.size();
		if (block_size != 0 && simu_block_counter < block_size)
		{
			InfoPosMachineToolBlock current_block = current_path.one_tool_trace.at(simu_block_counter);

			int point_size = current_block.one_block.size();
			for (int i = 0; i < point_size; i++)
			{
				// 获取当前仿真点
				InfoPosMachineTool this_pt = current_block.one_block.at(i);

				// 碰撞测试
				if (if_block_collide == false)
				{
					tree_sendMoveInfos(this_pt);
					res_cols = collide_tool.collide_detect();
				}

				// 计算阶段性走的距离
				cutting_length = cutting_length + this_pt.length(last_pt);
				last_pt = this_pt;

				// 处理碰撞警告
				if (res_cols.all_infos.size() != 0 && if_block_collide == false) //如果有碰撞信息，而且之前没有碰撞，就显示
				{
					res_cols.G_id = current_block.Gcode_id;
					res_cols.Gcode_line = current_block.Gcode_line;

					BufferWarning::get_instance()->push_info(res_cols);
					res_cols.reset();
					if_block_collide = true; //这个模块已经有碰撞了

					//update();
					emit sendUpdateSignal();
				}
				else
				{			
					// 仿真更新
					if (cutting_length > simu_block_length)
					{
						emit sendUpdateSignal();
						cutting_length = 0;
					}
				}

			}

			simu_block_counter++;

		}

		if ((simu_block_counter == block_size) || (simu_block_counter > block_size))
		{
			simu_block_counter = 0;
			simu_path_counter++;

			// 这个path结束，开始下一个path
			if (simu_path_counter < path_size)
			{
				InfoPosMachineToolBlock_Tool current_path = path_to_simu.at(simu_path_counter);

				changeTool_and_goOn(current_path.tool_id);
			}
		}
	}
	else
	{
		// 仿真停止
		simulate_Stop();
	}
}

//////////////////////////////////////////////////////////////////碰撞场景构建
void repository_machineTool::createCollisionScene()
{
	// 整理干涉检验数据
	std::vector<robot_module_ptr> thisObjs = getModules_handle();
	std::vector<robot_module_ptr> thatObjs = getModules_down();
	collide_tool.clear();
	collide_tool.pushBack_thisObjs(thisObjs);
	collide_tool.pushBack_thatObjs(thatObjs);
}

//////////////////////////////////////////////////////////////////换刀
void repository_machineTool::changeTool(int _toolID)
{
	if (_toolID > 0)
	{
		simulate_Pause();
		if_toolChanging = true;

		// 根据名称到道具库中查找刀具信息             
		InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_toolID);

		// 根据刀具信息进行刀具自动加载
		singleton<repository_machineNode_S>::get_instance()->update_tool_sys(tool_info);
	}
}

void repository_machineTool::changeTool_and_goOn(int _toolID)
{
	if (_toolID > 0)
	{
		simulate_Pause();
		if_toolChanging = true;

		// 根据名称到道具库中查找刀具信息             
		InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_toolID);

		// 根据刀具信息进行刀具自动加载
		singleton<repository_machineNode_S>::get_instance()->update_tool_sys(tool_info);

		slotToolChangeDone();
	}
}

void repository_machineTool::slotToolChangeDone()
{
	createCollisionScene();
	if_toolChanging = false;
	simulate_GoOn();
}

//////////////////////////////////////////////////////////////////工程输出
void repository_machineTool::projectOutput()
{
	QJsonObject rootObject;

	//QJsonArray eulerArray;// 定义[]对象
	//eulerArray.append(QJsonValue::fromVariant(E_modelCoord_to_machineCoord.x_));// 往数组中添加元素
	//eulerArray.append(QJsonValue::fromVariant(E_modelCoord_to_machineCoord.y_));
	//eulerArray.append(QJsonValue::fromVariant(E_modelCoord_to_machineCoord.z_));
	//eulerArray.append(QJsonValue::fromVariant(E_modelCoord_to_machineCoord.rx_));
	//eulerArray.append(QJsonValue::fromVariant(E_modelCoord_to_machineCoord.ry_));
	//eulerArray.append(QJsonValue::fromVariant(E_modelCoord_to_machineCoord.rz_));
	//rootObject.insert("machine_coord", eulerArray);// 名字 

	PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));

	QString qs_recovered = QString::fromUtf8(QByteArray::fromRawData(_base_part->get_name().c_str(), _base_part->get_name().size()));

	rootObject.insert("name", QJsonValue::fromVariant(qs_recovered));// 名字 

	QJsonArray nodeArray;
	QJsonArray subpArray;

	int num = _base_part->num_components();
	for (int i = 0; i < num; i++)
	{
		if (_base_part->component_n(i)->type_name() == "nodePart")
		{
			PTR_repository_machineNode one_node = std::static_pointer_cast<repository_machineNode>(_base_part->component_n(i));
			QJsonObject nodeObject = one_node->output_Json();
			if (!nodeObject.empty())
			{
				nodeArray.append(nodeObject);
			}
			
		}

		if (_base_part->component_n(i)->type_name() == "subPart")
		{
			robot_module_ptr one_module = std::static_pointer_cast<robot_module>(_base_part->component_n(i));
			QJsonObject nodeObject = one_module->output_Json();
			subpArray.append(nodeObject);
		}
	}

	rootObject.insert("nodeParts", nodeArray);
	rootObject.insert("subpArray", subpArray);


	// 将json对象里的数据转换为字符串
	QJsonDocument doc;
	// 将object设置为本文档的主要对象
	doc.setObject(rootObject);

	QString dir = QDir::currentPath();
	QString filePath = QFileDialog::getSaveFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromUtf8("输出工程文件..."), dir,
		QString::fromUtf8("机床配置文件(*.json)"));

	if (!filePath.isEmpty())
	{
		QFile file(filePath);
		if (file.open(QIODevice::WriteOnly)) {
			QTextStream stream(&file);
			stream.setEncoding(QStringConverter::Utf8);
			//stream.setCodec("utf-8");
			// 写入文件
			stream << doc.toJson();
			file.close();
		}
		else {
			qDebug() << "Failed to open file for writing.";
		}

		//QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	}
}

void repository_machineTool::projectInput()
{
	QString dir = QDir::currentPath();
	QString path = QFileDialog::getOpenFileName(CAMToolsQiPlugin::camtools_plugin_ptr_->GetMainWindow(),
		QString::fromUtf8("导入工程文件..."), dir,
		QString::fromUtf8("机床配置文件(*.json)"));

	QFile file(path);
	if (!file.open(QFile::ReadOnly | QFile::Text)) {
		qDebug() << "can't open error!";
		return;
	}

	// 读取文件的全部内容
	QTextStream stream(&file);
	stream.setEncoding(QStringConverter::Utf8);
	QString str = stream.readAll();
	file.close();

	// QJsonParseError类用于在JSON解析期间报告错误。
	QJsonParseError jsonError;
	// 将json解析为UTF-8编码的json文档，并从中创建一个QJsonDocument。
	// 如果解析成功，返回QJsonDocument对象，否则返回null
	QJsonDocument doc = QJsonDocument::fromJson(str.toUtf8(), &jsonError);
	// 判断是否解析失败
	if (jsonError.error != QJsonParseError::NoError && !doc.isNull()) {
		qDebug() << "Json格式错误！" << jsonError.error;
		return;
	}

	QJsonObject rootObj = doc.object();
	PTR_repository_machineNodeBase _base_part = std::static_pointer_cast<repository_machineNode_Base>(this->component_n(0));
	_base_part->init_by_Json(rootObj);
	//createSimuThread(rootObj);

}

void repository_machineTool::showDemonstrator()
{
	//QString qname = QString::fromLocal8Bit(name_.c_str());
	//demon_tool_ptr = std::make_shared<CFormDemonstrator>(nullptr, this);
	demon_tool_ptr->show();
}

void repository_machineTool::setDemonstrator(PTR_FormInterfaceBase _demon_controller)
{
	demon_tool_ptr = _demon_controller;
}

//void repository_machineTool::simulate_Start()
//{
//	// 如果有轨迹
//	simu_path_counter = 0;		   //记录仿真到轨迹哪个位置的计数器
//	simu_block_counter = 0;        //记录仿真到轨迹哪个G代码模块的计数器
//	simu_point_counter = 0;        //记录仿真到轨迹哪个位置的计数器
//	cutting_length = 0;			   // 累计加工长度
//	path_to_simu.clear();
//
//	//double tool_len = BufferSetting::get_instance()->H_get(len_id);
//
//	if (path_to_activate.size() != 0)
//	{
//		// 分析机床运动学
//		setKinematicTool();
//
//		for (int i = 0; i < path_to_activate.size(); i++)
//		{
//			InfoPosMachineToolBlock_Tool aToolPath;
//			aToolPath.tool_id = path_to_activate.at(i).tool_id;
//
//			aToolPath.one_tool_trace = kine_tool_ptr->inverse_solution(path_to_activate.at(i).one_tool_trace);
//
//			path_to_simu.push_back(aToolPath);
//		}
//		//path_to_simu = kine_tool_ptr->inverse_solution(path_to_activate);
//
//		// 整理干涉检验数据
//		createCollisionScene();
//
//		// 如果逆解后轨迹不为零
//		bool res_simu = if_can_simulate();
//
//		if (res_simu == true)
//		{
//			BufferWarning::get_instance()->clear_info(); // 清空显示
//			simu_timer_ptr->start(simu_timer_period);
//
//			// 控制多长刀位点显示一次
//			cutting_length = 0;
//
//			//connect(&(*this), SIGNAL(sendStartSignal()), &(*this), SLOT(simulate_inThread()));
//			//this->moveToThread(&my_thread);//开辟子线程，将耗时类放入子线程中去
//			//my_thread.start();
//			//emit sendStartSignal();
//
//		}
//		else
//		{
//			QMessageBox::warning(nullptr, "警告！", "仿真内存为空，需要在轨迹树中激活有效轨迹！");
//		}
//	}
//
//}


