#include "stdafx.h"
#include "CNCCompressPath.h"
#include "InfoSetting.h"
#include "repository_tools.h"

InfoPosMachineToolBlock_Tool CNCCompressPath::compressToolPath(InfoPosMachineToolBlock_Tool _oneToolPath)
{
	InfoPosMachineToolBlock_Tool res_tool_path;
	res_tool_path.tool_id = _oneToolPath.tool_id;

	InfoPosMachineToolBlock thisNewBlock;

	if (_oneToolPath.number() != 0)
	{
		InfoSetting tool_info = singleton<repository_tools>::get_instance()->get_tool_info(_oneToolPath.tool_id);

		int num_block = _oneToolPath.number();
		for (int i = 0; i < num_block; i++)
		{
			if (i == 0)
			{
				thisNewBlock = _oneToolPath.one_tool_trace.at(0);
			} 
			else
			{
				if (ifCutOff(_oneToolPath, thisNewBlock, i, tool_info.tool_radius))
				{
					res_tool_path.one_tool_trace.push_back(thisNewBlock);

					thisNewBlock.one_block.clear();
					thisNewBlock = _oneToolPath.one_tool_trace.at(i);

					if (i == num_block-1)
					{
						res_tool_path.one_tool_trace.push_back(thisNewBlock);
					}
				}
				else
				{
					thisNewBlock.push_pos(_oneToolPath.one_tool_trace.at(i));
				}
			}
		}
	}

	return res_tool_path;
}

bool CNCCompressPath::ifCutOff(InfoPosMachineToolBlock_Tool _entireToolPath, InfoPosMachineToolBlock _thisBlock, int _id, double _radiusTool)
{
	bool res_if_cutoff = false;

	// 如果是最后一个元素认定为存储，返回true
	if (_id == _entireToolPath.number() - 1)
	{
		return true;
	}

	// 如果下一段是圆弧或者快进，直接认定不压缩存储，返回true
	int nextType = _entireToolPath.one_tool_trace.at(_id).Gcode_type;
	if (nextType != 1 || _thisBlock.Gcode_type != nextType) //如果下一个不是线段你就别和人家连接了，如果你俩不是一样的类型比如同为加工线段Gcode_type = 1，你也别和人家连接了
	{
		return true;
	}
	else // 如果是直线
	{
		// 如果当前_thisBlock中只有一个线段，那么这个线段是无条件初始化放进去的，这条线段如果是下刀抬刀，如果是长线段，都不需要压缩下一个线段
		if (_thisBlock.number() == 2)
		{
			double len = _thisBlock.one_block.at(0).length(_thisBlock.one_block.at(1));
			if (len < 1e-2 || len > _radiusTool)
			{
				return true;
			}
			else
			{
				// 直线中加工方向与刀具矢量在同一直线上，为抬到或下刀，截断不压缩新的线段
				InfoPosMachineTool fir_order = _thisBlock.one_block.at(0);
				InfoPosMachineTool sec_order = _thisBlock.one_block.at(1);
				CGeoVector3D  dirT(fir_order.info[3], fir_order.info[4], fir_order.info[5]); // 刀具矢量
				CGeoPoint3D p_first(fir_order.info[0], fir_order.info[1], fir_order.info[2]);
				CGeoPoint3D p_second(sec_order.info[0], sec_order.info[1], sec_order.info[2]);
				CGeoVector3D dir1 = p_second - p_first;
				dir1.Normalize();
				double ang_t_m = dirT.Angle(dir1);// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
				if (abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2)
				{
					return true;
				}
				else
				{
					// 直线中，短直线，不是第一个点，测曲率，曲率小于半径倒数，不压缩
					if (_thisBlock.number() > 0)
					{
						double val_cur = curvature(_thisBlock.one_block.at(_thisBlock.number() - 2), _entireToolPath.one_tool_trace.at(_id));
						if (val_cur > 1 / _radiusTool)
						{
							return true;
						}
						else
						{
							// 直线中，短直线，曲率也小，但是当前刀具线段与之前的刀具线段存在干涉
							//return true;
						}
					}
					// 直线中，短直线，但是是第一个点，连着一条短直线
					// return false;
				}
			}
		}
		else
		{
			// 下一个直线段，如果长直线段不压缩
			InfoPosMachineToolBlock init_block = _entireToolPath.one_tool_trace.at(_id);
			double len = init_block.one_block.at(0).length(init_block.one_block.at(1));
			if (len > _radiusTool)
			{
				return true;
			}
			else
			{
				// 直线中加工方向与刀具矢量在同一直线上，为抬到或下刀，截断不压缩新的线段
				InfoPosMachineTool fir_order = _entireToolPath.one_tool_trace.at(_id).one_block.at(0);
				InfoPosMachineTool sec_order = _entireToolPath.one_tool_trace.at(_id).one_block.at(1);
				CGeoVector3D  dirT(fir_order.info[3], fir_order.info[4], fir_order.info[5]); // 刀具矢量
				CGeoPoint3D p_first(fir_order.info[0], fir_order.info[1], fir_order.info[2]);
				CGeoPoint3D p_second(sec_order.info[0], sec_order.info[1], sec_order.info[2]);
				CGeoVector3D dir1 = p_second - p_first;
				dir1.Normalize();
				double ang_t_m = dirT.Angle(dir1);// 如果刀具矢量和加工方向一致，就是抬到或者下刀的动作
				if (abs(ang_t_m) < 1e-2 || abs(ang_t_m - 3.1415926) < 1e-2)
				{
					return true;
				}
				else
				{
					// 直线中，短直线，不是第一个点，测曲率，曲率小于半径倒数，不压缩
					if (_thisBlock.number() > 0)
					{
						double val_cur = curvature(_thisBlock.one_block.at(_thisBlock.number() - 2), _entireToolPath.one_tool_trace.at(_id));
						if (val_cur > 1 / _radiusTool)
						{
							return true;
						}
						else
						{
							// 直线中，短直线，曲率也小，但是当前刀具线段与之前的刀具线段存在干涉
							//return true;
						}
					}
					// 直线中，短直线，但是是第一个点，连着一条短直线
					// return false;
				}
			}

		}
	}

	return res_if_cutoff;
}

double CNCCompressPath::curvature(InfoPosMachineTool _firstPoint, InfoPosMachineToolBlock _nextSegment)
{
	InfoPosMachineTool p0 = _nextSegment.one_block.at(0);
	InfoPosMachineTool p1 = _nextSegment.one_block.at(1);

	CGeoVector3D v1(_firstPoint.info[0] - p0.info[0], _firstPoint.info[1] - p0.info[1], _firstPoint.info[2] - p0.info[2]);//中间点到前一点的向量
	CGeoVector3D v2(p1.info[0] - p0.info[0], p1.info[1] - p0.info[1], p1.info[2] - p0.info[2]);//中间点到后一点的向量
	CGeoVector3D vN(p0.info[3], p0.info[4], p0.info[5]);//中间点的法矢

	//将v1、v2两个矢量分别投影到与vN垂直的平面上
	CGeoVector3D vy1 = vN.Cross(v1);
	CGeoVector3D vx1 = vy1.Cross(vN);
	vx1 = -1 * vx1;

	CGeoVector3D vy2 = vN.Cross(v2);
	CGeoVector3D vx2 = vy2.Cross(vN);

	CGeoVector3D vx3 = vx2 + vx1;

	double res_curvature = 2*(vx1.Cross(vx2)).Length()/(vx1.Length()* vx2.Length() * vx3.Length());

	return res_curvature;
}