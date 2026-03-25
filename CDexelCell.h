#pragma once
#include "CDexel_BoundingBox.h"

class CDexelCell
{
public:
	CDexelCell(){}
	~CDexelCell(){}

	CDexel_BoundingBox box;
	std::array<bool, 8> occupancies;
	std::array<std::vector<Segment>, 12> edges;

	vec3 realPoint(unsigned int _id);
	bool isEmpty();
};

