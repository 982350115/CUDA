#include "stdafx.h"
#include "BufferSetting.h"
#include "CFCLObject.h"

std::shared_ptr<BufferSetting> BufferSetting::uniqueInstance;
std::mutex message_mutex;

BufferSetting::BufferSetting()
{
	//activeTriDexel_workpiece = std::make_shared<CTriDexel>();
	//activeTriDexel_tool      = std::make_shared<CTriDexel>();
	//activeMesh_tool			 = std::make_shared<CFCLObject>();

	initial();


}

BufferSetting::~BufferSetting()
{

}

std::shared_ptr<BufferSetting> BufferSetting::get_instance()
{
	// 加锁，只有当前线程可以获取sg，其他线程均被阻塞(block)
	// 直到当前线程执行sglt_mutex.unlock()
	if (!uniqueInstance.get())
	{
		message_mutex.lock();
		if (!uniqueInstance.get())
		{
			std::shared_ptr<BufferSetting> p(new BufferSetting);
			uniqueInstance = p;
		}
		// 解锁，以便让别的线程获得机会。
		message_mutex.unlock();
	}

	return uniqueInstance;
}

void BufferSetting::initial()
{
	D_clear_all();
	H_clear_all();
	G_set_all();

	std::vector<addressInfo> dvals = dbTool_D.query_all();
	std::vector<addressInfo> hvals = dbTool_H.query_all();

	int num_d = dvals.size();
	for (int i  = 0; i < num_d; i++)
	{
		D_insert(dvals.at(i).key, dvals.at(i).value);
	}

	int num_h = hvals.size();
	for (int i = 0; i < num_h; i++)
	{
		H_insert(hvals.at(i).key, hvals.at(i).value);
	}

	set_default_Frame(frame_G54);
}

//void BufferSetting::D_clear_all_db()
//{
//	std::vector<addressInfo> all_infos = dbTool_D.query_all();
//
//	int num_info = all_infos.size();
//	for (int i = 0; i < num_info; i++)
//	{
//		dbTool_D.delete_one(all_infos.at(i).key);
//	}
//	
//}
//
//void BufferSetting::D_clear_db(int _key)
//{
//	if (dbTool_D.isDataExists(_key))
//	{
//		dbTool_D.delete_one(_key);
//	}
//	else
//	{
//		QMessageBox::information(NULL, "Warnning", "没有对应key的数据！");
//	}
//}
//
//void BufferSetting::D_insert_db(int _key, double _val)
//{
//	if (dbTool_D.isDataExists(_key))
//	{
//		dbTool_D.insert_one(_key, _val);
//	}
//	else
//	{
//		QMessageBox::information(NULL, "Warnning", "出现重复数据，先删除再插入！");
//	}
//}

std::vector<addressInfo> BufferSetting::D_get_all_db()
{
	std::vector<addressInfo> all_infos = dbTool_D.query_all();
	return all_infos;
}

void BufferSetting::D_clear_all()
{
	D_address.clear_all();
}

void BufferSetting::D_update_all(std::vector<addressInfo> _infos)
{
	D_address.clear_all();

	int num = _infos.size();
	for (int i = 0; i < num; i++)
	{
		D_insert(_infos.at(i).key, _infos.at(i).value);
	}
}

void BufferSetting::H_clear_all()
{
	H_address.clear_all();
}

void BufferSetting::H_update_all(std::vector<addressInfo> _infos)
{
	H_address.clear_all();

	int num = _infos.size();
	for (int i = 0; i < num; i++)
	{
		H_insert(_infos.at(i).key, _infos.at(i).value);
	}
}

void BufferSetting::G_set_all()
{
	std::vector<GCoord> g_vals = dbTool_G.query_all();

	for (int i = 0; i < g_vals.size(); i++)
	{
		if (g_vals.at(i).G_code_ == "G54")
		{
			Pos_G54.p[0] = g_vals.at(i).coord_.x_;
			Pos_G54.p[1] = g_vals.at(i).coord_.y_;
			Pos_G54.p[2] = g_vals.at(i).coord_.z_;

			/*Pos_G54.p[0] = 0;
			Pos_G54.p[1] = 0;
			Pos_G54.p[2] = 0;*/

			frame_G54_in_M.SetRobotMatrixPos(Pos_G54.p[0], Pos_G54.p[1], Pos_G54.p[2]);
		}
		else if (g_vals.at(i).G_code_ == "G55")
		{
			Pos_G55.p[0] = g_vals.at(i).coord_.x_;
			Pos_G55.p[1] = g_vals.at(i).coord_.y_;
			Pos_G55.p[2] = g_vals.at(i).coord_.z_;
			frame_G55_in_M.SetRobotMatrixPos(Pos_G55.p[0], Pos_G55.p[1], Pos_G55.p[2]);
		}
		else if (g_vals.at(i).G_code_ == "G56")
		{
			Pos_G56.p[0] = g_vals.at(i).coord_.x_;
			Pos_G56.p[1] = g_vals.at(i).coord_.y_;
			Pos_G56.p[2] = g_vals.at(i).coord_.z_;
			frame_G56_in_M.SetRobotMatrixPos(Pos_G56.p[0], Pos_G56.p[1], Pos_G56.p[2]);
		}
		else if (g_vals.at(i).G_code_ == "G57")
		{
			Pos_G57.p[0] = g_vals.at(i).coord_.x_;
			Pos_G57.p[1] = g_vals.at(i).coord_.y_;
			Pos_G57.p[2] = g_vals.at(i).coord_.z_;
			frame_G57_in_M.SetRobotMatrixPos(Pos_G57.p[0], Pos_G57.p[1], Pos_G57.p[2]);
		}
		else if (g_vals.at(i).G_code_ == "G58")
		{
			Pos_G58.p[0] = g_vals.at(i).coord_.x_;
			Pos_G58.p[1] = g_vals.at(i).coord_.y_;
			Pos_G58.p[2] = g_vals.at(i).coord_.z_;
			frame_G58_in_M.SetRobotMatrixPos(Pos_G58.p[0], Pos_G58.p[1], Pos_G58.p[2]);
		}
		else if (g_vals.at(i).G_code_ == "G59")
		{
			Pos_G59.p[0] = g_vals.at(i).coord_.x_;
			Pos_G59.p[1] = g_vals.at(i).coord_.y_;
			Pos_G59.p[2] = g_vals.at(i).coord_.z_;
			frame_G59_in_M.SetRobotMatrixPos(Pos_G59.p[0], Pos_G59.p[1], Pos_G59.p[2]);
		}
		else if (g_vals.at(i).G_code_ == "Ref")
		{
			Pos_Ref.p[0] = g_vals.at(i).coord_.x_;
			Pos_Ref.p[1] = g_vals.at(i).coord_.y_;
			Pos_Ref.p[2] = g_vals.at(i).coord_.z_;
			point_Ref_in_M.SetCoord(Pos_Ref.p[0], Pos_Ref.p[1], Pos_Ref.p[2]);
			frame_Ref_in_M.SetRobotMatrixPos(Pos_Ref.p[0], Pos_Ref.p[1], Pos_Ref.p[2]);
			Pos_Ref.G_frame_id = 0;
		}
	}

	
}

CGPos6 BufferSetting::get_G54()
{
	return Pos_G54;
}

CGPos6 BufferSetting::get_G55()
{
	return Pos_G55;
}

CGPos6 BufferSetting::get_G56()
{
	return Pos_G56;
}

CGPos6 BufferSetting::get_G57()
{
	return Pos_G57;
}

CGPos6 BufferSetting::get_G58()
{
	return Pos_G58;
}

CGPos6 BufferSetting::get_G59()
{
	return Pos_G59;
}

CGPos6 BufferSetting::get_Ref()
{
	return Pos_Ref;
}

CRobotMatrix BufferSetting::get_frame_by_id(int _id_frame)
{
	CRobotMatrix res_m;

	switch (_id_frame)
	{
	case 1:
		res_m = frame_G54_in_M;
		break;
	case 2:
		res_m = frame_G55_in_M;
		break;
	case 3:
		res_m = frame_G56_in_M;
		break;
	case 4:
		res_m = frame_G57_in_M;
		break;
	case 5:
		res_m = frame_G58_in_M;
		break;
	case 6:
		res_m = frame_G59_in_M;
		break;
	default:
		break;
	}

	return res_m;
}

CRobotMatrix BufferSetting::get_G54_Frame()
{
	return frame_G54_in_M;
}

CRobotMatrix BufferSetting::get_G55_Frame()
{
	return frame_G55_in_M;
}

CRobotMatrix BufferSetting::get_G56_Frame()
{
	return frame_G56_in_M;
}

CRobotMatrix BufferSetting::get_G57_Frame()
{
	return frame_G57_in_M;
}

CRobotMatrix BufferSetting::get_G58_Frame()
{
	return frame_G58_in_M;
}

CRobotMatrix BufferSetting::get_G59_Frame()
{
	return frame_G59_in_M;
}

CRobotMatrix BufferSetting::get_Ref_Frame()
{
	return frame_Ref_in_M;
}

CGeoPoint3D BufferSetting::get_Ref_Point()
{
	return point_Ref_in_M;
}

void BufferSetting::set_frame_fixture_in_default(CRobotParaEuler _para)
{
	frame_fixture_in_default.SetRobotMatrix(_para);
}

CRobotMatrix BufferSetting::get_frame_fixture_in_default()
{
	return frame_fixture_in_default;
}

void BufferSetting::set_default_Frame(GFrameID _ID)
{
	frame_id_def = _ID;

	switch (frame_id_def)
	{
	case frame_G54:
		Pos_def = Pos_G54;
		break;
	case frame_G55:
		Pos_def = Pos_G55;
		break;
	case frame_G56:
		Pos_def = Pos_G56;
		break;
	case frame_G57:
		Pos_def = Pos_G57;
		break;
	case frame_G58:
		Pos_def = Pos_G58;
		break;
	case frame_G59:
		Pos_def = Pos_G59;
		break;
	default:
		Pos_def = Pos_G54;
		break;
	}
}

CRobotMatrix BufferSetting::get_default_Frame()
{
	CRobotMatrix res_m;
	res_m.SetRobotMatrixPos(Pos_def.p[0], Pos_def.p[1], Pos_def.p[2]);
	return res_m;
}

void BufferSetting::D_clear(int _key)
{
	D_address.clear(_key);
}

void BufferSetting::D_insert(int _key, double _val)
{
	D_address.insert(_key, _val);
}

int BufferSetting::D_number()
{
	return D_address.number();
}

bool BufferSetting::D_if_have(int _key)
{
	return D_address.if_have(_key);
}

double BufferSetting::D_get(int _key)
{
	return D_address.get(_key);
}

std::vector<addressInfo> BufferSetting::D_get_all()
{
	std::vector<addressInfo> res = D_address.get_all();
	return res;
}

void BufferSetting::H_clear(int _key)
{
	H_address.clear(_key);
}

void BufferSetting::H_insert(int _key, double _val)
{
	H_address.insert(_key, _val);
}

int BufferSetting::H_number()
{
	return H_address.number();
}

bool BufferSetting::H_if_have(int _key)
{
	return H_address.if_have(_key);
}

double BufferSetting::H_get(int _key)
{
	return H_address.get(_key);
}

std::vector<addressInfo> BufferSetting::H_get_all()
{
	std::vector<addressInfo> res = H_address.get_all();
	return res;
}

std::vector<InfoOrdersCp> BufferSetting::get_standard_orders()
{
	std::vector<InfoOrdersCp> res_orders;
	std::vector<InfoOrdersCp> _orders = dbTool_F.query_all();
	for (int i = 0; i < _orders.size(); i++)
	{
		if (!_orders.at(i).order_unstd.isEmpty())
		{
			res_orders.push_back(_orders.at(i));
		}
	}
	return res_orders;
}

///////////////////////////////////////////////////////////////////////////////
void BufferSetting::setActivePointer_triDexelWorkpiece(std::shared_ptr<CTriDexel> _active_w)
{
	activeTriDexel_workpiece = _active_w;
}

void BufferSetting::setActivePointer_triDexelTool(std::shared_ptr<CTriDexel> _active_t)
{
	activeTriDexel_tool = _active_t;
}

void BufferSetting::setActivePointer_meshTool(std::shared_ptr<CFCLObject> _active_t)
{
	activeMesh_tool = _active_t;
}

std::shared_ptr<CTriDexel> BufferSetting::getActivePointer_triDexelWorkpiece()
{
	return activeTriDexel_workpiece;
}

std::shared_ptr<CTriDexel> BufferSetting::getActivePointer_triDexelTool()
{
	return activeTriDexel_tool;
}

std::shared_ptr<CFCLObject> BufferSetting::getActivePointer_meshTool()
{
	return activeMesh_tool;
}



