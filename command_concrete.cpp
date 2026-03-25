#include "stdafx.h"

#include <QCoreApplication>
#include <QSignalMapper>
#include "singleton.h"
//#include "model_repository_workpiece.h"
//#include "model_repository_tool.h"
//#include "tool_path_generator_repository.h"
#include "repository_robot.h"
//#include "tool_path_doc.h"
#include "rc_iterator.h"
#include "robot_component.h"
//#include "robot_target_base.h"
//#include "part_frame.h"
//#include "robot_move_base.h"
//#include "robot.h"
#include "camtools_utility.h"
#include "CAMToolsQiPlugin.h"
#include "defines_icon.h"

#include "command_concrete.h"
#include "CFormDemonstrator.h"
#include "CFormDemonMachineTool.h"
#include "CFormFrameSet.h"
#include "CFormNewRobot.h"
#include "CFormRename.h"
#include "CFormSetHandle.h"
#include "CFormSetTool.h"
#include "CFormSetFix.h"
#include "CFormMobileController.h"
#include "CFormSetMachineNode.h"
#include "CFormGCoord.h"
#include "repository_machineTool.h"
#include "repository_fixture.h"
#include "repository_paths.h"
#include "CFormData.h"


void command_common::command_rename()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction(QString::fromUtf8("重命名"));
			actionRename->setIcon(*(new QIcon(path + "/" + QString::fromUtf8(LAYOUT_EDIT_16_ICON))));

			connect(actionRename,
				&QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);
		}
	}
}

void command_common::command_delete()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionDelete = p->addAction(QString::fromStdWString(L"删除"));
			actionDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));

			connect(actionDelete,
				&QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);
		}
	}
}

void command_common::command_info()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionInfo = p->addAction(QString::fromStdWString(L"属性"));
			actionInfo->setIcon(*(new QIcon(path + "/" + QString::fromStdString(SHOW_DETAIL_32_ICON))));

			connect(actionInfo,
				&QAction::triggered,
				CAMToolsPluginACIS::camtools_plugin_ptr_,
				&CAMToolsPluginACIS::slotDebug);
		}
	}*/
}

void command_common::command_translate()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionTranslate = p->addAction(QString::fromStdWString(L"移动"));
			actionTranslate->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_EDIT_16_ICON))));

			connect(actionTranslate,
				&QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotTranslate);
		}
	}
}

void command_common::add_render_hide(QMenu* p)
{
	//p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actionRender);
	//p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actionHider);
}

void command_common::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction("重命名");
			actionRename->setIcon(*(new QIcon(path + "/" + QString::fromUtf8(UCS_EDIT_ICON))));
			connect(actionDebug, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);
		}
	}
}

void command_common::execute_double_click()
{
	if (parent_)
	{
		PTR_FormDemonstrator demon_tool_ptr = std::make_shared<CFormDemonstrator>(nullptr, parent_);

		parent_->setDemonstrator(demon_tool_ptr);
		parent_->showDemonstrator();
	}
}

void command_station::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			//actionRename = p->addAction("重命名");
			//actionRename->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			//connect(actionRename, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotRename);

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewFrame);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewMobile);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewRobot);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewWorkpiece);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewTool);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actToolPath3DCurve);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewCircum);
		}
	}
}

void command_machine::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction("重命名");
			actionRename->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionRename, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);

			actionStartMachining = p->addAction("执行激活G代码");
			actionStartMachining->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionStartMachining, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDoMachineGCode);

			actionPauseMachining = p->addAction("暂停仿真");
			actionPauseMachining->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionPauseMachining, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotPauseMachineGCode);

			actionStopMachining = p->addAction("终止仿真");
			actionStopMachining->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionStopMachining, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotStopMachineGCode);
			
			QAction* sep = new QAction(this);
			sep->setSeparator(true);
			p->addAction(sep);

			actionOutputProject = p->addAction("输出工程文件");
			actionOutputProject->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionOutputProject, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotOutputProject);

			actionInputProject = p->addAction("导入工程文件");
			actionInputProject->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionInputProject, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotInputProject);

			QAction* sep1 = new QAction(this);
			sep1->setSeparator(true);
			p->addAction(sep1);

			actionSetCoordRelation = p->addAction("设置机床坐标系");
			actionSetCoordRelation->setIcon(*(new QIcon(path + "/" + QString::fromStdString(FRAME_16_ICON))));
			connect(actionSetCoordRelation, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotSetCoordRelation);
		}
	}
}

void command_machine::execute_double_click()
{
	if (parent_)
	{
		PTR_FormDemonMachineTool demon_tool_ptr = std::make_shared<CFormDemonMachineTool>(nullptr, parent_);

		parent_->setDemonstrator(demon_tool_ptr);
		parent_->showDemonstrator();
	}
}

void command_machine_node::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			//actionRename = p->addAction("重命名");
			//actionRename->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			//connect(actionRename, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotRename);


			if (!singleton<repository_machineTool>::get_instance()->hasEntity("X"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_X);
			}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("Y"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_Y);
			}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("Z"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_Z);
			}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("A"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_A);
			}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("B"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_B);
			}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("C"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_C);
			}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("S"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_S);
			}

			//if (!singleton<repository_machineTool>::get_instance()->hasEntity("夹具"))
			//{
			//	p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_Fixture);
			//}

			if (!singleton<repository_machineTool>::get_instance()->hasEntity("W"))
			{
				p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_WorkpieceRaw);
			}

			QAction* sep = new QAction(this);
			sep->setSeparator(true);
			p->addAction(sep);

			actionMachinePartImport = p->addAction("导入零件模型");
			actionMachinePartImport->setIcon(QIcon(path + "/" + QString::fromUtf8(TRANSFORM_16_ICON)));
			connect(actionMachinePartImport, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotImportPart);

			actionMachinePartDelete = p->addAction("删除");
			actionMachinePartDelete->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionMachinePartDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);

		}
	}
}

void command_machine_node::execute_double_click()
{
	if (parent_)
	{
		PTR_FormSetMachineNode demon_set_ptr = std::make_shared<CFormSetMachineNode>(nullptr, parent_);

		parent_->setDemonstrator(demon_set_ptr);
		parent_->showDemonstrator();
	}
}


void command_handles::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_Handle);
		}
	}
}

void command_handle::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionActivatePart = p->addAction("激活&加载");
			actionActivatePart->setIcon(QIcon(path + "/" + QString::fromUtf8(TRANSFORM_16_ICON)));
			connect(actionActivatePart, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotActivateTool);

			QAction* sep = new QAction(this);
			sep->setSeparator(true);
			p->addAction(sep);

			actionMachinePartDelete = p->addAction("删除");
			actionMachinePartDelete->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionMachinePartDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);
		}
	}
}


void command_handle::execute_double_click()
{
	if (parent_)
	{
		PTR_FormSetHandle demon_set_ptr = std::make_shared<CFormSetHandle>(nullptr, parent_);

		parent_->setDemonstrator(demon_set_ptr);
		parent_->showDemonstrator();
	}
}


void command_handles_extension::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_Handle_e);
		}
	}
}

void command_handle_extension::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionActivatePart = p->addAction("激活&加载");
			actionActivatePart->setIcon(QIcon(path + "/" + QString::fromUtf8(TRANSFORM_16_ICON)));
			connect(actionActivatePart, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotActivateTool);

			QAction* sep = new QAction(this);
			sep->setSeparator(true);
			p->addAction(sep);

			actionMachinePartDelete = p->addAction("删除");
			actionMachinePartDelete->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionMachinePartDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);
		}
	}
}

void command_handle_extension::execute_double_click()
{
	if (parent_)
	{
		PTR_FormSetHandle demon_set_ptr = std::make_shared<CFormSetHandle>(nullptr, parent_);

		parent_->setDemonstrator(demon_set_ptr);
		parent_->showDemonstrator();
	}
}

void command_tools::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			//actionRename = p->addAction("重命名");
			//actionRename->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			//connect(actionRename, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotRename);

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewTool);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewTools);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actDeleteAll);
		}
	}
}

void command_tool::execute_context_menu()
{
	//command_rename();

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionActivatePart = p->addAction("激活&加载");
			actionActivatePart->setIcon(QIcon(path + "/" + QString::fromUtf8(TRANSFORM_16_ICON)));
			connect(actionActivatePart, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotActivateTool);

			QAction* sep1 = new QAction(this);
			sep1->setSeparator(true);
			p->addAction(sep1);

			actionToolImport = p->addAction("导入");
			//actionToolImport->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_ADD_ICON)));
			//connect(actionToolImport, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotDelete);

			actionToolCreate = p->addAction("创建");
			actionToolCreate->setIcon(QIcon(path + "/" + QString::fromUtf8(TOOL_ADD_ICON)));
			connect(actionToolCreate, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotCreateTool);

			QAction* sep2 = new QAction(this);
			sep2->setSeparator(true);
			p->addAction(sep2);

			actionToolDelete = p->addAction("删除");
			actionToolDelete->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionToolDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);

			//actionToolTransform = p->addAction(QString::fromStdWString(L"变换"));
			//actionToolTransform->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TRANSFORM_16_ICON))));
			//connect(actionToolTransform, &QAction::triggered,
			//	singleton<model_repository_tool>::get_instance().get(),
			//	&model_repository_tool::slotPartModelTransform);


			//p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actionRender);
			//p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actionHider);


			//actionToolDelete = p->addAction(QString::fromStdWString(L"删除"));
			//actionToolDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));
			//connect(actionToolDelete, &QAction::triggered,
			//	CAMToolsPluginACIS::camtools_plugin_ptr_,
			//	&CAMToolsPluginACIS::slotDelete);

			//actionToolFrameCreate = p->addAction(QString::fromStdWString(L"新建用户坐标系"));
			//actionToolFrameCreate->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_ADD_ICON))));
			//connect(actionToolFrameCreate, &QAction::triggered,
			//	singleton<model_repository_tool>::get_instance().get(),
			//	&model_repository_tool::slotFrameCreate);

		}

	}

	//command_info();

}

void command_tool::execute_double_click()
{
	if (parent_)
	{
		PTR_FormSetTool demon_set_ptr = std::make_shared<CFormSetTool>(nullptr, parent_);

		parent_->setDemonstrator(demon_set_ptr);
		parent_->showDemonstrator();
	}
}

void command_paths::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionGCodeImport = p->addAction("导入G代码文件");
			actionGCodeImport->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionGCodeImport, &QAction::triggered,
				&(*singleton<repository_paths>::get_instance()),
				&repository_paths::import_Path);

			//actionGCodeDelete = p->addAction("删除");
			//actionGCodeDelete->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			//connect(actionGCodeDelete, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotDelete);

		}
	}
}

void command_path::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionGCodeActive = p->addAction("激活");
			actionGCodeActive->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_EDIT_ICON)));
			connect(actionGCodeActive, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotActivePath);

			actionGCodeInactive = p->addAction("取消激活");
			actionGCodeInactive->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_EDIT_ICON)));
			connect(actionGCodeInactive, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotInactivePath);

			actionGCodeStart = p->addAction("开始(轨迹仿真)");
			actionGCodeStart->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_EDIT_ICON)));
			connect(actionGCodeStart, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotStartPath);

			actionGCodeStart2 = p->addAction("开始(主线程并行计算)");
			actionGCodeStart2->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_EDIT_ICON)));
			connect(actionGCodeStart2, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::OnFileOpen);

			actionGCodeStop = p->addAction("暂停(轨迹仿真)");
			actionGCodeStop->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionGCodeStop, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotStopPath);

			QAction* sep1 = new QAction(this);
			sep1->setSeparator(true);
			p->addAction(sep1);

			actionImportWorkpiece = p->addAction("导入工件");
			actionImportWorkpiece->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionImportWorkpiece, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotImportPathWorkpiece);

			actionImportWorkblank = p->addAction("导入毛坯");
			actionImportWorkblank->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionImportWorkblank, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotImportPathWorkblank);


			QAction* sep2 = new QAction(this);
			sep2->setSeparator(true);
			p->addAction(sep2);
			
			actionGCodeDelete = p->addAction("删除");
			actionGCodeDelete->setIcon(QIcon(path + "/" + QString::fromUtf8(UCS_DELETE_ICON)));
			connect(actionGCodeDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);

		}
	}
}

void command_path_tool::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionShow = p->addAction("显示轨迹");
			actionShow->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionShow, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotPathShow3D_total);


		}
	}
}

void command_frame::execute_context_menu()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewFrame);
	//		p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewMobile);
	//		p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewRobot);
	//		p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewWorkpiece);
	//		p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewTool);
	//		p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actToolPath3DCurve);
	//	}
	//}

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction("重命名");
			actionRename->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionRename, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewFrame);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewMobile);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewRobot);

			//actionFrameActivate = p->addAction(QString::fromStdWString(L"激活"));
			//actionFrameActivate->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_ACTIVATE_ICON)));
			//connect(actionFrameActivate, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsPluginACIS::slotActivate);

			//actionFrameEdit = p->addAction(QString::fromStdWString(L"编辑"));
			//actionFrameEdit->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			//connect(actionFrameEdit, &QAction::triggered,
			//	singleton<model_repository_workpiece>::get_instance().get(),
			//	&model_repository_workpiece::slotFrameEdit);

			actionFrameDelete = p->addAction("删除");
			actionFrameDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			connect(actionFrameDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);

			//// 只能工件才可以加入目标点
			//if (parent_ && (parent_->get_part_model_workpiece() || parent_->get_robot_robroot_composite()) )
			//{
			//	actiontTargetCreate = p->addAction(QString::fromStdWString(L"加入目标点"));
			//	actiontTargetCreate->setIcon(QIcon(path + "/" + QString::fromStdString(INSERT_LINEAR_POS_16_ICON)));
			//	connect(actiontTargetCreate, &QAction::triggered,
			//		singleton<model_repository_workpiece>::get_instance().get(),
			//		&model_repository_workpiece::slotRobotTargetCreate);
			//}
		}
	}

	//command_info();

}

void command_fixtures::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewPart_Fixture);

			//actionRename = p->addAction("重命名");
			//actionRename->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			//connect(actionRename, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotRename);

			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewFrame);
			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewMobile);
			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewRobot);

			//actionFrameDelete = p->addAction("删除");
			//actionFrameDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			//connect(actionFrameDelete, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotDelete);
		}
	}
}

void command_fixture::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			//actionRename = p->addAction("重命名");
			//actionRename->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			//connect(actionRename, &QAction::triggered,
			//	CAMToolsQiPlugin::camtools_plugin_ptr_,
			//	&CAMToolsQiPlugin::slotRename);

			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewFrame);
			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewMobile);
			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewRobot);

			actionActivatePart = p->addAction("激活&加载");
			actionActivatePart->setIcon(QIcon(path + "/" + QString::fromUtf8(TRANSFORM_16_ICON)));
			connect(actionActivatePart, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotActivateTool);

			QAction* sep = new QAction(this);
			sep->setSeparator(true);
			p->addAction(sep);

			actionFixtureCreate = p->addAction("创建");
			actionFixtureCreate->setIcon(QIcon(path + "/" + QString::fromUtf8(TOOL_ADD_ICON)));
			connect(actionFixtureCreate, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotCreateFixture);

			QAction* sep1 = new QAction(this);
			sep1->setSeparator(true);
			p->addAction(sep1);
			
			actionFixtureDelete = p->addAction("删除");
			actionFixtureDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			connect(actionFixtureDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);
		}
	}
}

void command_fixture::execute_double_click()
{
	if (parent_)
	{
		PTR_FormSetFix demon_set_ptr = std::make_shared<CFormSetFix>(nullptr, parent_);

		parent_->setDemonstrator(demon_set_ptr);
		parent_->showDemonstrator();
	}
}

void command_point_cloud_repository::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionCloudNew = p->addAction(QString::fromUtf8("新建点云"));
			actionCloudNew->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionCloudNew, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotNewPointCloud);
		}
	}
}

void command_point_cloud::execute_context_menu()
{
	command_rename();
	command_delete();
	command_translate();

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionResultCompare = p->addAction(QString::fromUtf8("对比Mesh验证精度"));
			actionResultCompare->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionResultCompare, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotComparePointcloudAndMesh);

			actionPointCloudDelaunay = p->addAction(QString::fromUtf8("生成三角网格面"));
			actionPointCloudDelaunay->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON))));
			connect(actionPointCloudDelaunay, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotPointCloudDelaunay);
		}
	}
}

void command_stlPart::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionSetPartColor = p->addAction("修改颜色");
			actionSetPartColor->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionSetPartColor, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotSetColor);

			actionSTLPartDelete = p->addAction("删除");
			actionSTLPartDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			connect(actionSTLPartDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);
		}
	}
}

void command_robot::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction("重命名");
			actionRename->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionRename, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewFrameForFather);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewTool);
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewWorkpiece);

			actionRobotDelete = p->addAction("删除");
			actionRobotDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			connect(actionRobotDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDeleteFromFather);

			actionRobotHaptic = p->addAction("遥操作");
			actionRobotHaptic->setIcon(QIcon(path + "/" + QString::fromStdString(TRANSFORM_16_ICON)));
			connect(actionRobotHaptic, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotInputHaptic);

			actionRobotCollision = p->addAction("避障设置");
			actionRobotCollision->setIcon(QIcon(path + "/" + QString::fromStdString(TRANSFORM_16_ICON)));
			connect(actionRobotCollision, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotCollisionDetection);

		}
	}
}

void command_robot::execute_double_click()
{
	if (parent_)
	{
		PTR_FormDemonstrator demon_tool_ptr = std::make_shared<CFormDemonstrator>(nullptr, parent_);

		parent_->setDemonstrator(demon_tool_ptr);
		parent_->showDemonstrator();
	}
}

void command_mobile::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction("重命名");
			actionRename->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionRename, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);

			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewRobot);

			actionMobileDelete = p->addAction("删除");
			actionMobileDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			connect(actionMobileDelete, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotDelete);

		}
	}
}

void command_mobile::execute_double_click()
{
	if (parent_)
	{
		PTR_FormMobileController demon_tool_ptr = std::make_shared<CFormMobileController>(nullptr, parent_);

		parent_->setDemonstrator(demon_tool_ptr);
		parent_->showDemonstrator();
	}
}

void command_environment::execute_context_menu()
{
	//command_rename();

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionRename = p->addAction("重命名");
			actionRename->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionRename, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotRename);

			actionImportCircum = p->addAction("导入");
			actionImportCircum->setIcon(QIcon(path + "/" + QString::fromStdString(TRANSFORM_16_ICON)));
			connect(actionImportCircum, &QAction::triggered,
				CAMToolsQiPlugin::camtools_plugin_ptr_,
				&CAMToolsQiPlugin::slotImportCircum);
	
	//		actionToolTransform = p->addAction(QString::fromStdWString(L"变换"));
	//		actionToolTransform->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TRANSFORM_16_ICON))));
	//		connect(actionToolTransform, &QAction::triggered,
	//			singleton<model_repository_tool>::get_instance().get(),
	//			&model_repository_tool::slotPartModelTransform);


	//		p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actionRender);
	//		p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actionHider);


	//		actionToolDelete = p->addAction(QString::fromStdWString(L"删除"));
	//		actionToolDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));
	//		connect(actionToolDelete, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotDelete);

	//		actionToolFrameCreate = p->addAction(QString::fromStdWString(L"新建用户坐标系"));
	//		actionToolFrameCreate->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_ADD_ICON))));
	//		connect(actionToolFrameCreate, &QAction::triggered,
	//			singleton<model_repository_tool>::get_instance().get(),
	//			&model_repository_tool::slotFrameCreate);

		}

	}

	//command_info();
}

void command_model_repository_workpiece::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actNewWorkpiece);
		}
	}
}


void command_workpiece::execute_context_menu()
{
	command_rename();

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionImportMesh = p->addAction(QString::fromUtf8("导入"));
			actionImportMesh->setIcon(QIcon(path + "/" + QString::fromUtf8(TRANSFORM_16_ICON)));
			connect(actionImportMesh, &QAction::triggered, CAMToolsQiPlugin::camtools_plugin_ptr_,	&CAMToolsQiPlugin::slotNewWorkpiece);


			//actionWorkpieceTransform = p->addAction(QString::fromStdWString(L"变换"));
			//actionWorkpieceTransform->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TRANSFORM_16_ICON))));
			//connect(actionWorkpieceTransform, &QAction::triggered,
			//	singleton<model_repository_workpiece>::get_instance().get(),
			//	&model_repository_workpiece::slotPartModelTransform);

			//add_render_hide(p);

			//actionWorkpieceDelete = p->addAction(QString::fromUtf8("删除"));
			//actionWorkpieceDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));
			//connect(actionWorkpieceDelete, &QAction::triggered, CAMToolsQiPlugin::camtools_plugin_ptr_, &CAMToolsQiPlugin::slotDelete);

			actionWorkpieceSave = p->addAction(QString::fromUtf8("保存"));
			actionWorkpieceSave->setIcon(QIcon(path + "/" + QString::fromUtf8(MODEL_16_ICON)));
			//connect(actionWorkpieceSave, &QAction::triggered, singleton<model_repository_workpiece>::get_instance().get(), &model_repository_workpiece::slotPartModelSave);

			//actionFrameCreate = p->addAction(QString::fromStdWString(L"新建用户坐标系"));
			//actionFrameCreate->setIcon(*(new QIcon(path + "/" + QString::fromStdString(UCS_ADD_ICON))));
			//connect(actionFrameCreate, &QAction::triggered,
			//	singleton<model_repository_workpiece>::get_instance().get(),
			//	&model_repository_workpiece::slotFrameCreate);
		}
	}

	//command_info();
}

void command_memory::execute_context_menu()
{
	command_rename();

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();


		}
	}
}

void command_memory_D::execute_double_click()
{
	if (parent_)
	{
		//PTR_FormDataController demon_tool_ptr = std::make_shared<CFormData>(nullptr, parent_);

		demon_tool_ptr = std::make_shared<CFormData>(nullptr, parent_);

		demon_tool_ptr->show();
		//parent_->setDemonstrator(demon_tool_ptr);
		//parent_->showDemonstrator();
	}
}

void command_memory_H::execute_double_click()
{
	if (parent_)
	{
		//PTR_FormDataController demon_tool_ptr = std::make_shared<CFormData>(nullptr, parent_);

		demon_tool_ptr = std::make_shared<CFormData>(nullptr, parent_);

		demon_tool_ptr->show();
		//parent_->setDemonstrator(demon_tool_ptr);
		//parent_->showDemonstrator();

	}
}

void command_memory_G::execute_double_click()
{
	if (parent_)
	{
		demon_tool_ptr = std::make_shared<CFormGCoord>(nullptr, parent_);

		demon_tool_ptr->show();
	}
}

//void command_frame::execute_double_click()
//{
//	if (parent_)
//	{
//		parent_->showDemonstrator();
//	}
//}

void command_robot_target::execute_context_menu()
{

}

void command_robot_target::execute_mouse_press()
{
	if (parent_)
	{
		parent_->handler_robot_update();
	}
}

void command_model_repository_tool::execute_context_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			if (CAMToolsPluginACIS::camtools_plugin_ptr_->actImportTool)
			{
				p->addAction(CAMToolsPluginACIS::camtools_plugin_ptr_->actImportTool);
			}
		}
	}*/
}

void command_tool_path_repository::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			//QString path = QCoreApplication::applicationDirPath();

			//actionInsertProgram = p->addAction(QString::fromUtf8("插入加工程序"));
			//actionInsertProgram->setIcon(*(new QIcon(path + "/" + camtools_utility::ToQString(PATH_PROGRAM_ICON))));
			//connect(actionInsertProgram, &QAction::triggered,
			//	singleton<tool_path_generator_repository>::get_instance().get(),
			//	&tool_path_generator_repository::slotInsertProgram);

		}
	}
}

void command_robot_move::execute_context_menu()
{

	//	robot_move_lin* c = (robot_move_lin*)(parent_);
	//	if (c &&c->get_target())
	//	{
	//		edit_target_menu();
	//	}
	//	else
	//	{
	//		add_target_menu();
	//	}
	//
	//	add_tool_frame_menu();
	//
	//	// 加入删除菜单
	//	if (menu_)
	//	{
	//		QString path = QCoreApplication::applicationDirPath();
	//		QMenu* p = (QMenu*)menu_;
	//		if (p)
	//		{
	//			actionRobotMoveDelete = p->addAction(QString::fromStdWString(L"删除"));
	//			actionRobotMoveDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));
	//			connect(actionRobotMoveDelete, &QAction::triggered,
	//				CAMToolsPluginACIS::camtools_plugin_ptr_,
	//				&CAMToolsPluginACIS::slotDelete);
	//
	//			actionMoveUp = p->addAction(QString::fromStdWString(L"向上移动"));
	//			actionMoveUp->setIcon(QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON)));
	//			connect(actionMoveUp, &QAction::triggered,
	//				CAMToolsPluginACIS::camtools_plugin_ptr_,
	//				&CAMToolsPluginACIS::slotMoveUp);
	//
	//
	//			actionMoveDown = p->addAction(QString::fromStdWString(L"向下移动"));
	//			actionMoveDown->setIcon(QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON)));
	//			connect(actionMoveDown, &QAction::triggered,
	//				CAMToolsPluginACIS::camtools_plugin_ptr_,
	//				&CAMToolsPluginACIS::slotMoveDown);
	//		}
	//	}
	//}
	//
	//void command_robot::execute_context_menu()
	//{
	//	if (menu_)
	//	{
	//		QMenu* p = (QMenu*)menu_;
	//		if (p)
	//		{
	//			QString path = QCoreApplication::applicationDirPath();
	//
	//			actionPendant = p->addAction(QString::fromStdWString(L"示教器"));
	//			actionPendant->setIcon(*(new QIcon(path + "/" + QString::fromStdString(ROBOT_ICON))));
	//			connect(actionPendant, &QAction::triggered,
	//				singleton<robot_repository>::get_instance().get(),
	//				&robot_repository::slotPendant);
	//
	//			add_render_hide(p);
	//
	//			actionRobotDelete = p->addAction(QString::fromStdWString(L"删除"));
	//			actionRobotDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));
	//			connect(actionRobotDelete, &QAction::triggered,
	//				CAMToolsPluginACIS::camtools_plugin_ptr_,
	//				&CAMToolsPluginACIS::slotDelete);
	//		}
	//	}
}



//void command_robot::execute_double_click()
//{
//	//singleton<robot_repository>::get_instance().get()->slotPendant();
//	if (parent_)
//	{
//		//static_cast<repository_robot*>(parent_)->showDemonstrator();
//		parent_->showDemonstrator();
//	}
//}

void command_robot_target_joint_composite::execute_context_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionInsertRobotTargetJoint = p->addAction(QString::fromStdWString(L"插入目标点"));
			actionInsertRobotTargetJoint->setIcon(*(new QIcon(path + "/" + QString::fromStdString(INSERT_JOINT_POS_16_ICON))));

			connect(actionInsertRobotTargetJoint,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertTargetJoint);
		}*/
		//}
}

void command_robot_frange_composite::execute_context_menu()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		QString path = QCoreApplication::applicationDirPath();

	//		//actionInsertFrame = p->addAction(QString::fromStdWString(L"插入参考系"));
	//		//actionInsertFrame->setIcon(*(new QIcon(path + "/" + QString::fromStdString(ROBOT_ICON))));
	//		//connect(actionInsertFrame,
	//		//	&QAction::triggered,
	//		//	singleton<robot_repository>::get_instance().get(),
	//		//	&robot_repository::slotInsertFrangeUserFrame);

	//		actionInsertTool = p->addAction(QString::fromStdWString(L"插入工具"));
	//		actionInsertTool->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_16_ICON))));
	//		connect(actionInsertTool,
	//			&QAction::triggered,
	//			singleton<robot_repository>::get_instance().get(),
	//			&robot_repository::slotInsertFrangeTool);

	//		actionInsertWorkpiece = p->addAction(QString::fromStdWString(L"插入工件"));
	//		actionInsertWorkpiece->setIcon(*(new QIcon(path + "/" + QString::fromStdString(MODEL_16_ICON))));
	//		connect(actionInsertWorkpiece,
	//			&QAction::triggered,
	//			singleton<robot_repository>::get_instance().get(),
	//			&robot_repository::slotInsertFrangeWorkpiece);
	//	}
	//}

	//command_info();

}

void command_robot_robroot_composite::execute_context_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			connect(actionInsertFrame,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertWorkpieceUserFrame);

			actionInsertTool = p->addAction(QString::fromStdWString(L"插入工具"));
			actionInsertTool->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_16_ICON))));
			connect(actionInsertTool,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertRobrootTool);

			actionInsertWorkpiece = p->addAction(QString::fromStdWString(L"插入工件"));
			actionInsertWorkpiece->setIcon(*(new QIcon(path + "/" + QString::fromStdString(MODEL_16_ICON))));
			connect(actionInsertWorkpiece,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertRobrootWorkpiece);

		}
	}

	command_info();*/
}

void command_robot_target_tcp::execute_context_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actiontTargetEdit = p->addAction(QString::fromStdWString(L"编辑"));
			actiontTargetEdit->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actiontTargetEdit, &QAction::triggered,
				singleton<model_repository_workpiece>::get_instance().get(),
				&model_repository_workpiece::slotRobotTargetTCPEdit);

			actionTargetDelete = p->addAction(QString::fromStdWString(L"删除"));
			actionTargetDelete->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_DELETE_ICON)));
			connect(actionTargetDelete, &QAction::triggered,
				CAMToolsPluginACIS::camtools_plugin_ptr_,
				&CAMToolsPluginACIS::slotDelete);

		}

	}*/
}

void command_robot_target_tcp::execute_mouse_press()
{
	if (parent_)
	{
		parent_->handler_robot_update();
	}
}

void command_robot_target_joint::execute_context_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actiontTargetEdit = p->addAction(QString::fromStdWString(L"编辑"));
			actiontTargetEdit->setIcon(QIcon(path + "/" + QString::fromStdString(LAYOUT_EDIT_16_ICON)));
			connect(actiontTargetEdit, &QAction::triggered,
				singleton<model_repository_workpiece>::get_instance().get(),
				&model_repository_workpiece::slotRobotTargetJointEdit);

			actionTargetDelete = p->addAction(QString::fromStdWString(L"删除"));
			actionTargetDelete->setIcon(QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON)));
			connect(actionTargetDelete, &QAction::triggered,
				CAMToolsPluginACIS::camtools_plugin_ptr_,
				&CAMToolsPluginACIS::slotDelete);


		}

	}*/
}

void command_robot_target_joint::execute_mouse_press()
{
	if (parent_)
	{
		parent_->handler_robot_update();
	}
}

void command_robot_move_joint::add_target_menu()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		rc_iterator_ptr it = singleton<robot_repository>::get_instance()->create_composite_iterator();

	//		QMenu* menuTarget = new QMenu(QString::fromStdWString(L"指定目标点"), p);
	//		while (it->has_next())
	//		{
	//			robot_component_ptr rc = it->next();
	//			if (robot_target_joint_ptr p = std::dynamic_pointer_cast<robot_target_joint>(rc))
	//			{
	//				QAction* actionTarget = new QAction(QString::fromStdString(p->name_));
	//				menuTarget->addAction(actionTarget);

	//				// 用lambda连接信号与槽
	//				connect(actionTarget,
	//					&QAction::triggered,
	//					singleton<tool_path_generator_repository>::get_instance().get(),
	//					[=]() { singleton<tool_path_generator_repository>::get_instance()->slotAssignRobotTarget(p); }
	//				);
	//			}
	//		}
	//		p->addMenu(menuTarget);
	//	}
	//}
}

void command_robot_move_joint::edit_target_menu()
{

}

void command_robot_move_joint::execute_context_menu()
{
	base_class::execute_context_menu();
}

void command_robot_move_line::edit_target_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			actionTargetEdit = p->addAction(QString::fromStdWString(L"编辑目标点"));
			actionTargetEdit->setIcon(QIcon(path + "/" + QString::fromStdString(UCS_EDIT_ICON)));
			connect(actionTargetEdit, &QAction::triggered,
				singleton<model_repository_workpiece>::get_instance().get(),
				&model_repository_workpiece::slotRobotTargetTCPEdit);
		}
	}*/
}

void command_robot_move_line::add_target_menu()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		rc_iterator_ptr it = singleton<robot_repository>::get_instance()->create_composite_iterator();

	//		QMenu* menuTarget = new QMenu(QString::fromStdWString(L"指定目标点"), p);
	//		while (it->has_next())
	//		{
	//			robot_component_ptr rc = it->next();
	//			if (robot_target_tcp_ptr p = std::dynamic_pointer_cast<robot_target_tcp>(rc))
	//			{
	//				QAction* actionTarget = new QAction(QString::fromStdString(p->name_));
	//				menuTarget->addAction(actionTarget);

	//				// 用lambda连接信号与槽
	//				connect(actionTarget,
	//					&QAction::triggered,
	//					singleton<tool_path_generator_repository>::get_instance().get(),
	//					[=]() { singleton<tool_path_generator_repository>::get_instance()->slotAssignRobotTarget(p); }
	//				);
	//			}
	//		}
	//		p->addMenu(menuTarget);
	//	}
	//}
}

void command_robot_move_line::add_tool_frame_menu()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		QString path = QCoreApplication::applicationDirPath();

	//		if (parent_)
	//		{
	//			robot_move_lin* m = dynamic_cast<robot_move_lin*>(parent_);
	//			if (m && m->get_target())
	//			{
	//				robot* robot = m->get_target()->get_robot();
	//				if (robot)
	//				{
	//					rc_iterator_ptr it_tool = robot->get_frange_composite()->create_composite_iterator();

	//					QMenu* menuToolFrame = new QMenu(QString::fromStdWString(L"指定工具参考系"), p);
	//					while (it_tool->has_next())
	//					{
	//						robot_component_ptr rc = it_tool->next();
	//						if (part_frame_ptr p = std::dynamic_pointer_cast<part_frame>(rc))
	//						{
	//							QAction* actionToolFrame = new QAction(QString::fromStdString(p->name_));
	//							menuToolFrame->addAction(actionToolFrame);

	//							// 用lambda连接信号与槽
	//							connect(actionToolFrame,
	//								&QAction::triggered,
	//								singleton<tool_path_generator_repository>::get_instance().get(),
	//								[=]()
	//							{
	//								singleton<tool_path_generator_repository>::get_instance()->slotAssignRobotFrangeFrame(p);
	//							}
	//							);
	//						}
	//					}
	//					p->addMenu(menuToolFrame);
	//				}
	//			}
	//		}
	//	}
	//}
}

void command_robot_move_line::execute_context_menu()
{
	base_class::execute_context_menu();

}

void command_tool_path_program::execute_context_menu()
{
	command_rename();
	command_delete();

	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			/*actionRun = p->addAction(QString::fromStdWString(L"运行"));
			actionRun->setIcon(*(new QIcon(path + "/" + QString::fromStdString(CONTROL_PLAY_ICON))));
			connect(actionRun, &QAction::triggered,
				CAMToolsPlugin::camtools_plugin_ptr_,
				&CAMToolsPlugin::slotToolPathControlPlay);

			actionInsertMoveJoint = p->addAction(QString::fromStdWString(L"插入关节运动"));
			actionInsertMoveJoint->setIcon(*(new QIcon(path + "/" + QString::fromStdString(INSERT_JOINT_POS_16_ICON))));
			connect(actionInsertMoveJoint, &QAction::triggered,
				singleton<tool_path_generator_repository>::get_instance().get(),
				&tool_path_generator_repository::slotInsertMoveJoint);

			actionInsertMoveLine = p->addAction(QString::fromStdWString(L"插入直线运动"));
			actionInsertMoveLine->setIcon(*(new QIcon(path + "/" + QString::fromStdString(INSERT_LINEAR_POS_16_ICON))));
			connect(actionInsertMoveLine, &QAction::triggered,
				singleton<tool_path_generator_repository>::get_instance().get(),
				&tool_path_generator_repository::slotInsertMoveLine);*/

				//////////////////////////////////////////////////////////////////////////

			QMenu* menuToolFrame = new QMenu(QString::fromUtf8("插入加工路径"), p);
			{

				auto v = CAMToolsQiPlugin::camtools_plugin_ptr_->actionsToolPath;
				for (auto a : v)
				{
					menuToolFrame->addAction(a);
				}

			}
			p->addMenu(menuToolFrame);

			//////////////////////////////////////////////////////////////////////////

			//actionSelectPostProcessor = p->addAction(QString::fromStdWString(L"选择后置处理器"));
			//actionSelectPostProcessor->setIcon(*(new QIcon(path + "/" + QString::fromStdString(PATH_PROGRAM_ICON))));
			//connect(actionSelectPostProcessor, &QAction::triggered,
			//	singleton<tool_path_generator_repository>::get_instance().get(),
			//	&tool_path_generator_repository::slotSelectPostProcessor);

			//actionEditPostProcessor = p->addAction(QString::fromStdWString(L"编辑后置处理器参数"));
			//actionEditPostProcessor->setIcon(*(new QIcon(path + "/" + QString::fromStdString(PATH_PROGRAM_ICON))));
			//connect(actionEditPostProcessor, &QAction::triggered,
			//	singleton<tool_path_generator_repository>::get_instance().get(),
			//	&tool_path_generator_repository::slotEditPostProcessor);

			//actionGenerateCode = p->addAction(QString::fromStdWString(L"生成代码"));
			//actionGenerateCode->setIcon(*(new QIcon(path + "/" + QString::fromStdString(PATH_PROGRAM_ICON))));
			//connect(actionGenerateCode, &QAction::triggered,
			//	singleton<tool_path_generator_repository>::get_instance().get(),
			//	&tool_path_generator_repository::slotGenerateCode);


		}
	}
}

void command_tool_path_generator::execute_context_menu()
{
	//command_rename();
	//
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		QString path = QCoreApplication::applicationDirPath();

	//		actionEditToolPathGenerator = p->addAction(QString::fromStdWString(L"编辑"));
	//		actionEditToolPathGenerator->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_EDIT_16_ICON))));
	//		connect(actionEditToolPathGenerator, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotToolPathEdit);

	//		actionEditToolPathMove = p->addAction(QString::fromStdWString(L"调整"));
	//		actionEditToolPathMove->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_EDIT_16_ICON))));
	//		connect(actionEditToolPathMove, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotToolPathMove);

	//		actionEditToolPathRender = p->addAction(QString::fromStdWString(L"显示"));
	//		actionEditToolPathRender->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_ADD_32_ICON))));
	//		connect(actionEditToolPathRender, 
	//			&QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotRender);

	//		actionEditToolPathGenerator = p->addAction(QString::fromStdWString(L"隐藏"));
	//		actionEditToolPathGenerator->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_32_ICON))));
	//		connect(actionEditToolPathGenerator,
	//			&QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotHide);

	//		actionEditToolPathDelete = p->addAction(QString::fromStdWString(L"删除"));
	//		actionEditToolPathDelete->setIcon(*(new QIcon(path + "/" + QString::fromStdString(LAYOUT_DELETE_32_ICON))));
	//		connect(actionEditToolPathDelete, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotDelete);

	//		actionSetToolTypeTrue = p->addAction(QString::fromStdWString(L"设为工具型"));
	//		actionSetToolTypeTrue->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_32_ICON))));
	//		connect(actionSetToolTypeTrue, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotSetToolTypeTrue);

	//		actionSetToolTypeFalse = p->addAction(QString::fromStdWString(L"设为工件型"));
	//		actionSetToolTypeFalse->setIcon(*(new QIcon(path + "/" + QString::fromStdString(MODEL_32_ICON))));
	//		connect(actionSetToolTypeFalse, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotSetToolTypeFalse);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 指定工具参考系
	//		rc_iterator_ptr it_tool = singleton<tool_path_doc>::get_instance()->create_composite_iterator();
	//		QMenu* menuToolFrame = new QMenu(QString::fromStdWString(L"指定工具参考系"), p);
	//		while (it_tool->has_next())
	//		{
	//			robot_component_ptr rc = it_tool->next();
	//			if (part_frame_ptr p = std::dynamic_pointer_cast<part_frame>(rc))
	//			{
	//				auto p1 = p->get_part_model_tool();
	//				if (p1)
	//				{
	//					QAction* actionToolFrame = new QAction(QString::fromStdString(p->name_));
	//					menuToolFrame->addAction(actionToolFrame);

	//					// 用lambda连接信号与槽
	//					connect(actionToolFrame,
	//						&QAction::triggered,
	//						singleton<tool_path_generator_repository>::get_instance().get(),
	//						[=]()
	//					{
	//						singleton<tool_path_generator_repository>::get_instance()->slotAssignToolFrame(p);
	//					}
	//					);
	//				}
	//			}
	//		}
	//		p->addMenu(menuToolFrame);


	//		//////////////////////////////////////////////////////////////////////////
	//		// 指定工件参考系
	//		rc_iterator_ptr it_workpiece = singleton<tool_path_doc>::get_instance()->create_composite_iterator();
	//		QMenu* menuWorkpieceFrame = new QMenu(QString::fromStdWString(L"指定工件参考系"), p);
	//		while (it_workpiece->has_next())
	//		{
	//			robot_component_ptr rc = it_workpiece->next();
	//			if (part_frame_ptr p = std::dynamic_pointer_cast<part_frame>(rc))
	//			{
	//				auto p1 = p->get_part_model_workpiece();
	//				if (p1)
	//				{
	//					QAction* actionWorkpieceFrame = new QAction(QString::fromStdString(p->name_));
	//					menuWorkpieceFrame->addAction(actionWorkpieceFrame);

	//					// 用lambda连接信号与槽
	//					connect(actionWorkpieceFrame,
	//						&QAction::triggered,
	//						singleton<tool_path_generator_repository>::get_instance().get(),
	//						[=]()
	//					{
	//						singleton<tool_path_generator_repository>::get_instance()->slotAssignWorkpieceFrame(p);
	//					}
	//					);
	//				}
	//			}
	//		}
	//		p->addMenu(menuWorkpieceFrame);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 指定法兰盘参考系
	//		rc_iterator_ptr it_frange = singleton<tool_path_doc>::get_instance()->create_composite_iterator();
	//		QMenu* menuFrangeFrame = new QMenu(QString::fromStdWString(L"指定机器人法兰盘参考系"), p);
	//		while (it_frange->has_next())
	//		{
	//			robot_component_ptr rc = it_frange->next();
	//			if (part_frame_ptr p = std::dynamic_pointer_cast<part_frame>(rc))
	//			{
	//				auto p1 = p->get_robot_frange_composite();
	//				if (p1)
	//				{
	//					QAction* actionToolFrame = new QAction(QString::fromStdString(p->name_));
	//					menuFrangeFrame->addAction(actionToolFrame);

	//					// 用lambda连接信号与槽
	//					connect(actionToolFrame,
	//						&QAction::triggered,
	//						singleton<tool_path_generator_repository>::get_instance().get(),
	//						[=]()
	//					{
	//						singleton<tool_path_generator_repository>::get_instance()->slotAssignRobotFrangeFrame(p);
	//					}
	//					);
	//				}
	//			}
	//		}
	//		p->addMenu(menuFrangeFrame);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 指定底座参考系
	//		rc_iterator_ptr it_robroot = singleton<tool_path_doc>::get_instance()->create_composite_iterator();
	//		QMenu* menuRobrootFrame = new QMenu(QString::fromStdWString(L"指定机器人底座参考系"), p);
	//		while (it_robroot->has_next())
	//		{
	//			robot_component_ptr rc = it_robroot->next();
	//			if (part_frame_ptr p = std::dynamic_pointer_cast<part_frame>(rc))
	//			{
	//				auto p1 = p->get_robot_robroot_composite();
	//				if (p1)
	//				{
	//					QAction* actionRobrootFrame = new QAction(QString::fromStdString(p->name_));
	//					menuRobrootFrame->addAction(actionRobrootFrame);

	//					// 用lambda连接信号与槽
	//					connect(actionRobrootFrame,
	//						&QAction::triggered,
	//						singleton<tool_path_generator_repository>::get_instance().get(),
	//						[=]()
	//					{
	//						singleton<tool_path_generator_repository>::get_instance()->slotAssignRobotRobrootFrame(p);
	//					}
	//					);
	//				}
	//			}
	//		}
	//		p->addMenu(menuRobrootFrame);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 展开
	//		actionExpand = p->addAction(QString::fromStdWString(L"展开"));
	//		actionExpand->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_16_ICON))));
	//		connect(actionExpand, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotToolPathExpand);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 收起
	//		actionCollapse = p->addAction(QString::fromStdWString(L"收起"));
	//		actionCollapse->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_16_ICON))));
	//		connect(actionCollapse, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotToolPathCollapse);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 是否显示偏置
	//		actionSwitchRenderOffset = p->addAction(QString::fromStdWString(L"切换偏置显示"));
	//		actionSwitchRenderOffset->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_16_ICON))));
	//		connect(actionSwitchRenderOffset, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotToolPathSwitchRenderOffset);

	//		//////////////////////////////////////////////////////////////////////////
	//		// 收起
	//		actionExport = p->addAction(QString::fromStdWString(L"导出轨迹文件"));
	//		actionExport->setIcon(*(new QIcon(path + "/" + QString::fromStdString(TOOL_16_ICON))));
	//		connect(actionExport, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotToolPathExport);

	//	}
	//}
}

void command_robot_repository::execute_context_menu()
{
	insert_robot();
	insert_robot_linear_rail();
}

command_triangle_mesh::command_triangle_mesh()
{

}

command_triangle_mesh::~command_triangle_mesh()
{

}

void command_triangle_mesh::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actSettingMeshNormal);
		}
	}

}

command_triangle_mesh_repository::command_triangle_mesh_repository()
{

}

command_triangle_mesh_repository::~command_triangle_mesh_repository()
{

}

void command_triangle_mesh_repository::execute_context_menu()
{
	if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			//p->addAction(CAMToolsQiPlugin::camtools_plugin_ptr_->actImportTriangleMesh);
		}
	}
}

void command_robot_linear_rail::execute_context_menu()
{
	command_rename();
	command_delete();
	command_info();
}

void command_robot_base::insert_robot()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		QString path = QCoreApplication::applicationDirPath();
	//		QDir dir(path);
	//		dir.cd(QString::fromStdWString(L"../robots"));

	//		actionInsertRobot = p->addAction(QString::fromStdWString(L"导入机器人"));
	//		actionInsertRobot->setIcon(*(new QIcon(path + "/" + QString::fromStdString(ROBOT_ICON))));
	//		connect(actionInsertRobot, &QAction::triggered,
	//			CAMToolsPluginACIS::camtools_plugin_ptr_,
	//			&CAMToolsPluginACIS::slotImportRobot);

	//		QString str = dir.absolutePath();
	//		boost::filesystem::directory_iterator itr(str.toStdWString());
	//		
	//		QSignalMapper *signalMapper = new QSignalMapper(singleton<robot_repository>::get_instance().get());

	//		while (itr != boost::filesystem::directory_iterator())
	//		{
	//			// 如果是目录
	//			if (boost::filesystem::is_directory(itr->path()))
	//			{
	//				// 全局目录名
	//				std::wstring str1 = itr->path().wstring();
	//				// 目录名
	//				std::wstring str2 = itr->path().filename().wstring();

	//				QString robotBrand = QString::fromStdWString(L"导入");
	//				robotBrand += QString::fromStdWString(str2);
	//				robotBrand += QString::fromStdWString(L"机器人");
	//				QMenu* menuABB = new QMenu(robotBrand, p);
	//				p->addMenu(menuABB);

	//				int i = 0;
	//				boost::filesystem::directory_iterator itr_sub(str1);
	//				while (itr_sub != boost::filesystem::directory_iterator())
	//				{
	//					// 如果是目录
	//					if (boost::filesystem::is_directory(itr_sub->path()))
	//					{
	//						std::wstring str1_sub = itr->path().wstring();
	//						std::wstring str2 = itr_sub->path().filename().wstring();
	//						
	//						robotAction = new QAction(QString::fromStdWString(str2));
	//						robotAction->setIcon(*(new QIcon(path + "/" + QString::fromStdString(ROBOT_ICON))));
	//						// 通过tooltip传递参数
	//						robotAction->setToolTip(QString::fromStdWString(str1_sub + L"/" + str2 + L"/"));

	//						connect(robotAction, &QAction::triggered,
	//							singleton<robot_repository>::get_instance().get(),
	//							&robot_repository::OnLoadRobot);
	//						menuABB->addAction(robotAction);
	//					}
	//					itr_sub++;
	//				}
	//			}
	//			itr++;

	//		}
	//		
	//	}
	//}
}

void command_robot_base::insert_robot_linear_rail()
{
	//if (menu_)
	//{
	//	QMenu* p = (QMenu*)menu_;
	//	if (p)
	//	{
	//		QString path = QCoreApplication::applicationDirPath();

	//		// 线性导轨
	//		QMenu* menuLinearRail = new QMenu(QString::fromStdWString(L"导入线性导轨"), p);
	//		p->addMenu(menuLinearRail);

	//		actionInsertRobotKUKA_KL4000 = new QAction(QString::fromStdWString(L"KUKA KL 4000"));
	//		actionInsertRobotKUKA_KL4000->setIcon(*(new QIcon(path + "/" + QString::fromStdString(ROBOT_ICON))));
	//		connect(actionInsertRobotKUKA_KL4000, &QAction::triggered,
	//			singleton<robot_repository>::get_instance().get(),
	//			&robot_repository::OnLoad_KUKA_KL_4000);
	//		menuLinearRail->addAction(actionInsertRobotKUKA_KL4000);

	//		actionInsertRobot_GUDEL_FP_6 = new QAction(QString::fromStdWString(L"GUDEL FP-6"));
	//		actionInsertRobot_GUDEL_FP_6->setIcon(*(new QIcon(path + "/" + QString::fromStdString(ROBOT_ICON))));
	//		connect(actionInsertRobot_GUDEL_FP_6, &QAction::triggered,
	//			singleton<robot_repository>::get_instance().get(),
	//			&robot_repository::OnLoad_GUDEL_FP_6);
	//		menuLinearRail->addAction(actionInsertRobot_GUDEL_FP_6);

	//	}
	//}
}

void command_robot_base::execute_context_menu()
{

}

void command_robot_robroot_composite_linear_rail::execute_context_menu()
{
	/*if (menu_)
	{
		QMenu* p = (QMenu*)menu_;
		if (p)
		{
			QString path = QCoreApplication::applicationDirPath();

			connect(actionInsertFrame,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertWorkpieceUserFrame);

			actionInsertWorkpiece = p->addAction(QString::fromStdWString(L"插入工件"));
			actionInsertWorkpiece->setIcon(*(new QIcon(path + "/" + QString::fromStdString(MODEL_16_ICON))));
			connect(actionInsertWorkpiece,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertRobotExtWorkpiece);

			actionInsertPointCloud = p->addAction(QString::fromStdWString(L"插入点云"));
			actionInsertPointCloud->setIcon(*(new QIcon(path + "/" + QString::fromStdString(MODEL_16_ICON))));
			connect(actionInsertPointCloud,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertPointCloudExt);

			actionInsertTriangleMesh = p->addAction(QString::fromStdWString(L"插入三角网格"));
			actionInsertTriangleMesh->setIcon(*(new QIcon(path + "/" + QString::fromStdString(MODEL_16_ICON))));
			connect(actionInsertTriangleMesh,
				&QAction::triggered,
				singleton<robot_repository>::get_instance().get(),
				&robot_repository::slotInsertTriangleMeshExt);
		}
	}

	command_info();*/
}

void command_robot_frange_composite_linear_rail::execute_context_menu()
{
	insert_robot();

}
