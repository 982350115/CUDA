#pragma once

#include "camtoolsqilib_global.h"


class CAMTOOLSQILIB_EXPORT rc_iterator
{
public:
	rc_iterator();
	~rc_iterator();

	virtual bool				has_next() const = 0;
	virtual robot_component_ptr	next() const = 0;
};


class CAMTOOLSQILIB_EXPORT rc_vector_iterator : public rc_iterator
{
public:
	rc_vector_iterator(std::vector<robot_component_ptr>& _compoments);
	~rc_vector_iterator();

	virtual bool				has_next() const override;
	virtual robot_component_ptr	next() const override;

	mutable int							position_ = 0;
	std::vector<robot_component_ptr>& components_;
};

class CAMTOOLSQILIB_EXPORT rc_composite_iterator : public rc_iterator
{
public:
	rc_composite_iterator(rc_iterator_ptr _iter);
	~rc_composite_iterator() {}

	virtual bool				has_next() const override;
	virtual robot_component_ptr	next() const override;

	mutable std::stack<rc_iterator_ptr>		iterators_;
};

