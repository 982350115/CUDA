#include "stdafx.h"
#include "CDexelCell.h"


vec3 CDexelCell::realPoint(unsigned int _id)
{
	vec3 u = box.getMax();
	vec3 l = box.getMin();
	switch (_id) {
	case 0: return { l.x, l.y, l.z };
	case 1: return { u.x, l.y, l.z };
	case 2: return { l.x, u.y, l.z };
	case 3: return { u.x, u.y, l.z };
	case 4: return { l.x, l.y, u.z };
	case 5: return { u.x, l.y, u.z };
	case 6: return { l.x, u.y, u.z };
	case 7: return { u.x, u.y, u.z };
	default: std::terminate();
	}
}

bool CDexelCell::isEmpty()
{
	return std::all_of(begin(occupancies), end(occupancies), [](bool o) { return o == false; });
}