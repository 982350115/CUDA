#include "stdafx.h"

#include "robot_component.h"
#include "rc_iterator.h"


rc_iterator::rc_iterator()
{
}

rc_iterator::~rc_iterator()
{
}

rc_composite_iterator::rc_composite_iterator(rc_iterator_ptr _iter)
{
	iterators_.push(_iter);
}

bool rc_composite_iterator::has_next() const
{
	if (iterators_.empty())
	{
		return false;
	}
	else
	{
		rc_iterator_ptr it = iterators_.top();
		if (!it->has_next())
		{
			iterators_.pop();
			return has_next();
		}
		else
		{
			return true;
		}
	}
}
robot_component_ptr rc_composite_iterator::next() const
{
	if (has_next())
	{
		rc_iterator_ptr it = iterators_.top();
		robot_component_ptr rc = it->next();
		if (auto p = dynamic_cast<robot_component_composite*>(rc.get()))
		{
			iterators_.push(rc->create_iterator());
		}
		return rc;
	}
	else
	{
		return nullptr;
	}
}

rc_vector_iterator::rc_vector_iterator(std::vector<robot_component_ptr>& _compoments)
	: components_(_compoments)
{
}

rc_vector_iterator::~rc_vector_iterator()
{
}

bool rc_vector_iterator::has_next() const
{
	if (position_ < components_.size())
	{
		return true;
	}
	else
	{
		return false;
	}
}

robot_component_ptr rc_vector_iterator::next() const
{
	robot_component_ptr r = components_[position_];
	position_++;
	return r;
}
