#include "stdafx.h"
#include "CBVHTree.h"
#include <algorithm>

cuda::GBVHNode* CBVHTree::createBVH(GVec* _vertexes, cuda::GTri*& _triangles_, int l, int r, int n)
{
	Mesh_pts = _vertexes;
	cuda::GBVHNode* res_node = buildBVH_SAH(_vertexes, _triangles_, l, r, n);
	return res_node;
}


cuda::GBVHNode* CBVHTree::buildBVH_SAH(GVec* vertexes, cuda::GTri*& triangles, int l, int r, int n) {
	if (l > r) return nullptr;

	cuda::GBVHNode* node = new cuda::GBVHNode();
	node->box_min.set(1145141919.0f, 1145141919.0f, 1145141919.0f);
	node->box_max.set(-1145141919.0f, -1145141919.0f, -1145141919.0f);

	// 计算 AABB
	for (int i = l; i <= r; i++) {
		// 最小点 AA
		float minx = std::min(vertexes[triangles[i].p1].x, std::min(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float miny = std::min(vertexes[triangles[i].p1].y, std::min(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float minz = std::min(vertexes[triangles[i].p1].z, std::min(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_min.x = std::min(node->box_min.x, minx);
		node->box_min.y = std::min(node->box_min.y, miny);
		node->box_min.z = std::min(node->box_min.z, minz);
		// 最大点 BB
		float maxx = std::max(vertexes[triangles[i].p1].x, std::max(vertexes[triangles[i].p2].x, vertexes[triangles[i].p3].x));
		float maxy = std::max(vertexes[triangles[i].p1].y, std::max(vertexes[triangles[i].p2].y, vertexes[triangles[i].p3].y));
		float maxz = std::max(vertexes[triangles[i].p1].z, std::max(vertexes[triangles[i].p2].z, vertexes[triangles[i].p3].z));
		node->box_max.x = std::max(node->box_max.x, maxx);
		node->box_max.y = std::max(node->box_max.y, maxy);
		node->box_max.z = std::max(node->box_max.z, maxz);
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((r - l + 1) <= n) {
		node->number_nodes = r - l + 1;
		node->index_node = l;
		return node;
	}

	// 否则递归建树
	float Cost = 1145141919.0f;
	int Axis = 0;
	int Split = (l + r) / 2;
	for (int axis = 0; axis < 3; axis++) {
		// 分别按 x，y，z 轴排序
		if (axis == 0) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
		if (axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
		if (axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

		// leftMax[i]: [l, i] 中最大的 xyz 值
		// leftMin[i]: [l, i] 中最小的 xyz 值
		GVec* leftMax = new GVec[r - l + 1];
		GVec* leftMin = new GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			leftMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			leftMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = l; i <= r; i++) {
			cuda::GTri& t = triangles[i];
			int bias = (i == l) ? 0 : 1;  // 第一个元素特殊处理

			GVec p1 = vertexes[t.p1];
			GVec p2 = vertexes[t.p2];
			GVec p3 = vertexes[t.p3];

			leftMax[i - l].x = std::max(leftMax[i - l - bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			leftMax[i - l].y = std::max(leftMax[i - l - bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
			leftMax[i - l].z = std::max(leftMax[i - l - bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			leftMin[i - l].x = std::min(leftMin[i - l - bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			leftMin[i - l].y = std::min(leftMin[i - l - bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
			leftMin[i - l].z = std::min(leftMin[i - l - bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// rightMax[i]: [i, r] 中最大的 xyz 值
		// rightMin[i]: [i, r] 中最小的 xyz 值
		GVec* rightMax = new GVec[r - l + 1];
		GVec* rightMin = new GVec[r - l + 1];
		for (int i = 0; i < r - l + 1; i++)
		{
			rightMax[i].set(-1145141919.0f, -1145141919.0f, -1145141919.0f);
			rightMin[i].set(1145141919.0f, 1145141919.0f, 1145141919.0f);
		}
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = r; i >= l; i--) {
			cuda::GTri& t = triangles[i];
			int bias = (i == r) ? 0 : 1;  // 第一个元素特殊处理

			GVec p1 = vertexes[t.p1];
			GVec p2 = vertexes[t.p2];
			GVec p3 = vertexes[t.p3];

			rightMax[i - l].x = std::max(rightMax[i - l + bias].x, std::max(p1.x, std::max(p2.x, p3.x)));
			rightMax[i - l].y = std::max(rightMax[i - l + bias].y, std::max(p1.y, std::max(p2.y, p3.y)));
			rightMax[i - l].z = std::max(rightMax[i - l + bias].z, std::max(p1.z, std::max(p2.z, p3.z)));

			rightMin[i - l].x = std::min(rightMin[i - l + bias].x, std::min(p1.x, std::min(p2.x, p3.x)));
			rightMin[i - l].y = std::min(rightMin[i - l + bias].y, std::min(p1.y, std::min(p2.y, p3.y)));
			rightMin[i - l].z = std::min(rightMin[i - l + bias].z, std::min(p1.z, std::min(p2.z, p3.z)));
		}

		// 遍历寻找分割
		float cost = 1145141919.0f;
		int split = l;
		for (int i = l; i <= r - 1; i++) {
			float lenx, leny, lenz;
			// 左侧 [l, i]
			GVec leftAA = leftMin[i - l];
			GVec leftBB = leftMax[i - l];
			lenx = leftBB.x - leftAA.x;
			leny = leftBB.y - leftAA.y;
			lenz = leftBB.z - leftAA.z;
			float leftS = 2.0f * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
			float leftCost = leftS * (i - l + 1);

			// 右侧 [i+1, r]
			GVec rightAA = rightMin[i + 1 - l];
			GVec rightBB = rightMax[i + 1 - l];
			lenx = rightBB.x - rightAA.x;
			leny = rightBB.y - rightAA.y;
			lenz = rightBB.z - rightAA.z;
			float rightS = 2.0f * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
			float rightCost = rightS * (r - i);

			// 记录每个分割的最小答案
			float totalCost = leftCost + rightCost;
			if (totalCost < cost) {
				cost = totalCost;
				split = i;
			}
		}
		// 记录每个轴的最佳答案
		if (cost < Cost) {
			Cost = cost;
			Axis = axis;
			Split = split;
		}
	}

	// 按最佳轴分割
	if (Axis == 0) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpx);
	if (Axis == 1) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpy);
	if (Axis == 2) std::sort(&triangles[0] + l, &triangles[0] + r + 1, cmpz);

	// 递归
	node->left_  = buildBVH_SAH(vertexes, triangles, l, Split, n);
	node->right_ = buildBVH_SAH(vertexes, triangles, Split + 1, r, n);

	return node;
}

// 按照三角形中心排序 -- 比较函数
bool CBVHTree::cmpx(cuda::GTri t1, cuda::GTri t2) {
	cuda::GTriangle one_t1(Mesh_pts[t1.p1], Mesh_pts[t1.p2], Mesh_pts[t1.p3]);
	GVec one_c1 = one_t1.center;
	cuda::GTriangle one_t2(Mesh_pts[t2.p1], Mesh_pts[t2.p2], Mesh_pts[t2.p3]);
	GVec one_c2 = one_t2.center;
	return one_c1.x < one_c2.x;
}
bool CBVHTree::cmpy(cuda::GTri t1, cuda::GTri t2) {
	cuda::GTriangle one_t1(Mesh_pts[t1.p1], Mesh_pts[t1.p2], Mesh_pts[t1.p3]);
	GVec one_c1 = one_t1.center;
	cuda::GTriangle one_t2(Mesh_pts[t2.p1], Mesh_pts[t2.p2], Mesh_pts[t2.p3]);
	GVec one_c2 = one_t2.center;
	return one_c1.y < one_c2.y;
}
bool CBVHTree::cmpz(cuda::GTri t1, cuda::GTri t2) {
	cuda::GTriangle one_t1(Mesh_pts[t1.p1], Mesh_pts[t1.p2], Mesh_pts[t1.p3]);
	GVec one_c1 = one_t1.center;
	cuda::GTriangle one_t2(Mesh_pts[t2.p1], Mesh_pts[t2.p2], Mesh_pts[t2.p3]);
	GVec one_c2 = one_t2.center;
	return one_c1.z < one_c2.z;
}