#include "StdAfx.h"

#include "robot_composite_observer.h"

robot_composite_observer::robot_composite_observer(void)
{
}

robot_composite_observer::~robot_composite_observer(void)
{
}

tool_path_generator_observer_console::tool_path_generator_observer_console(void)
{

}

tool_path_generator_observer_console::~tool_path_generator_observer_console(void)
{

}

void tool_path_generator_observer_console::update(robot_component_composite& _subject, int _event_id)
{
	//std::wcout << _subject.get_status_msg() << std::endl;
}
