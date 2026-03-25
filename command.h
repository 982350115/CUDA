#pragma once

#include "camtoolsqilib_global.h"

class CAMTOOLSQILIB_EXPORT command
{
public:
	command();
	~command();

	virtual void		execute_context_menu() {}
	virtual void		execute_mouse_press() {}
	virtual void		execute_double_click() {}

	void* menu_ = nullptr;
	robot_component* parent_ = nullptr;
};

