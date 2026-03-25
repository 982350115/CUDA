#pragma once

struct vec3 {
	double x = 0.0;
	double y = 0.0;
	double z = 0.0;
};

struct Node {
	float depth;
	vec3 normal;
};

struct Segment {
	Node start;
	Node end;
};

class CDexel_BoundingBox
{
public:
	CDexel_BoundingBox() {}
	~CDexel_BoundingBox(){}

	vec3 getMin();
	vec3 getMax();

	int    lower_scale[3] = { 0, 0, 0 };  // 用分辨率值表示的范围
	int    upper_scale[3] = { 0, 0, 0 };

	double lower[3] = { 0,0,0 }; // 对应xyz的最小值
	double upper[3] = { 0,0,0 }; // 对应xyz的最大值
};

