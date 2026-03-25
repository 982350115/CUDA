#pragma once

#include "..\CAMToolsCuda\CAMToolsCuda.h"

GVec* Mesh_pts = NULL;

class CBVHTree
{
public:
	CBVHTree() {}
	~CBVHTree() {}

public:
	cuda::GBVHNode* createBVH(GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n);

protected:
	cuda::GBVHNode* buildBVH_SAH(GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n);
	// 按照三角形中心排序 -- 比较函数
	static bool cmpx(cuda::GTri t1, cuda::GTri t2);
	static bool cmpy(cuda::GTri t1, cuda::GTri t2);
	static bool cmpz(cuda::GTri t1, cuda::GTri t2);
};

typedef std::shared_ptr<CBVHTree> PTR_BVHTree;
