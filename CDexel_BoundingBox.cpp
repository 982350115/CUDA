#include "stdafx.h"
#include "CDexel_BoundingBox.h"


vec3 CDexel_BoundingBox::getMin()
{
	vec3 res;

	res.x = lower[0];
	res.y = lower[1];
	res.z = lower[2];

	return res;
}

vec3 CDexel_BoundingBox::getMax()
{
	vec3 res;

	res.x = upper[0];
	res.y = upper[1];
	res.z = upper[2];

	return res;
}