#pragma once

class robot_component_composite;
class robot_composite_observer
{
public:
	robot_composite_observer(void);
	~robot_composite_observer(void);

	virtual void update(robot_component_composite& _subject, int _event_id) {}
};


//////////////////////////////////////////////////////////////////////////
// 加工路径：用于控制台调试的加工路径算法输出
//////////////////////////////////////////////////////////////////////////
class tool_path_generator_observer_console : public robot_composite_observer
{
public:
	tool_path_generator_observer_console(void);
	~tool_path_generator_observer_console(void);

	virtual void update(robot_component_composite& _subject, int _event_id) override;
};

