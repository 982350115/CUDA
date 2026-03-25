#include "stdafx.h"
#include "CGeoMesh.h"


faceIndex::faceIndex(int _a, int _b, int _c)
{
	index[0] = _a;
	index[1] = _b;
	index[2] = _c;
}

CGeoMesh::CGeoMesh()
{
	m_vertices.clear();
	m_indices.clear();
}

//CGeoMesh::CGeoMesh(GVec* _vertices, int num_pt, cuda::GTri* _indices, int num_tri)
//{
//	//遍历顶点,只存位置
//	for (unsigned int i = 0; i < num_pt; i++) {
//
//		CGeoPoint3D onePt(_vertices[i].x, _vertices[i].y, _vertices[i].z);
//		m_vertices.push_back(onePt);
//
//		AABB_min_pt.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
//		AABB_max_pt.SetCoord(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE);
//
//		if (onePt.xCoord() > AABB_max_pt.xCoord())
//		{
//			AABB_max_pt.SetX(onePt.xCoord());
//		}
//		if (onePt.yCoord() > AABB_max_pt.yCoord())
//		{
//			AABB_max_pt.SetY(onePt.yCoord());
//		}
//		if (onePt.zCoord() > AABB_max_pt.zCoord())
//		{
//			AABB_max_pt.SetZ(onePt.zCoord());
//		}
//		if (onePt.xCoord() < AABB_min_pt.xCoord())
//		{
//			AABB_min_pt.SetX(onePt.xCoord());
//		}
//		if (onePt.yCoord() < AABB_min_pt.yCoord())
//		{
//			AABB_min_pt.SetY(onePt.yCoord());
//		}
//		if (onePt.zCoord() < AABB_min_pt.zCoord())
//		{
//			AABB_min_pt.SetZ(onePt.zCoord());
//		}
//	}
//
//	//遍历三角形索引
//	for (int i = 0; i < num_tri; i++)
//	{
//		faceIndex oneIndex(_indices[i].p1, _indices[i].p2, _indices[i].p3);
//
//		m_indices.push_back(oneIndex);
//	}
//}

CGeoMesh::CGeoMesh(std::vector<fcl::Vector3d>& _vertices, std::vector<fcl::Triangle>& _indices)
{
	m_vertices.clear();
	m_indices.clear();

	//遍历顶点,只存位置
	int num_pts = _vertices.size();
	for (unsigned int i = 0; i < num_pts; i++) {

		CGeoPoint3D onePt(_vertices.at(i).x(), _vertices.at(i).y(), _vertices.at(i).z());
		m_vertices.push_back(onePt);

		AABB_min_pt.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
		AABB_max_pt.SetCoord(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE);

		if (onePt.xCoord() > AABB_max_pt.xCoord())
		{
			AABB_max_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() > AABB_max_pt.yCoord())
		{
			AABB_max_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() > AABB_max_pt.zCoord())
		{
			AABB_max_pt.SetZ(onePt.zCoord());
		}
		if (onePt.xCoord() < AABB_min_pt.xCoord())
		{
			AABB_min_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() < AABB_min_pt.yCoord())
		{
			AABB_min_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() < AABB_min_pt.zCoord())
		{
			AABB_min_pt.SetZ(onePt.zCoord());
		}
	}

	//遍历三角形索引
	int num_fac = _indices.size();
	for (int i = 0; i < num_fac; i++)
	{
		fcl::Triangle one_fs = _indices.at(i);

		faceIndex oneIndex(one_fs[0], one_fs[1], one_fs[2]);

		m_indices.push_back(oneIndex);
	}
}

CGeoMesh::CGeoMesh(std::vector<K::Point_3>& _vertices, std::vector<Facet>& _indices)
{
	m_vertices.clear();
	m_indices.clear();

	int num_vtx = _vertices.size();
	for (int i = 0; i < num_vtx; i++)
	{
		CGeoPoint3D onePt(_vertices.at(i).x(), _vertices.at(i).y(), _vertices.at(i).z());
		m_vertices.push_back(onePt);

		AABB_min_pt.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
		AABB_max_pt.SetCoord(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE);

		if (onePt.xCoord() > AABB_max_pt.xCoord())
		{
			AABB_max_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() > AABB_max_pt.yCoord())
		{
			AABB_max_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() > AABB_max_pt.zCoord())
		{
			AABB_max_pt.SetZ(onePt.zCoord());
		}
		if (onePt.xCoord() < AABB_min_pt.xCoord())
		{
			AABB_min_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() < AABB_min_pt.yCoord())
		{
			AABB_min_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() < AABB_min_pt.zCoord())
		{
			AABB_min_pt.SetZ(onePt.zCoord());
		}
	}

	int num_fac = _indices.size();
	for (int i = 0; i < num_fac; i++)
	{
		Facet one_fs = _indices.at(i);
	
		faceIndex oneIndex(one_fs[0], one_fs[1], one_fs[2]);

		m_indices.push_back(oneIndex);
	}
}

CGeoMesh::CGeoMesh(CGAL::Surface_mesh<Point>& _cgal_mesh)
{
	AABB_min_pt.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
	AABB_max_pt.SetCoord(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE);

	for (vertex_descriptor vd : _cgal_mesh.vertices()) {
		K::Point_3 point = _cgal_mesh.point(vd);
		
		CGeoPoint3D onePt(point.x(), point.y(), point.z());
		m_vertices.push_back(onePt);

		if (onePt.xCoord() > AABB_max_pt.xCoord())
		{
			AABB_max_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() > AABB_max_pt.yCoord())
		{
			AABB_max_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() > AABB_max_pt.zCoord())
		{
			AABB_max_pt.SetZ(onePt.zCoord());
		}
		if (onePt.xCoord() < AABB_min_pt.xCoord())
		{
			AABB_min_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() < AABB_min_pt.yCoord())
		{
			AABB_min_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() < AABB_min_pt.zCoord())
		{
			AABB_min_pt.SetZ(onePt.zCoord());
		}
	}

	for (face_descriptor fd : _cgal_mesh.faces())
	{
		faceIndex f_index; int i = 0;
		for (vertex_descriptor vd : vertices_around_face(_cgal_mesh.halfedge(fd), _cgal_mesh)) {
			if (i < 3)
			{
				f_index.index[i] = vd.idx();
				i++;
			}
		}
		m_indices.push_back(f_index);
	}
}


void CGeoMesh::push_back(std::vector<fcl::Vector3d>& _vertices, std::vector<fcl::Triangle>& _indices)
{
	//遍历顶点,只存位置
	int num_pts = _vertices.size();
	AABB_min_pt.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
	AABB_max_pt.SetCoord(-MAX_DOUBLE, -MAX_DOUBLE, -MAX_DOUBLE);

	for (unsigned int i = 0; i < num_pts; i++) {

		CGeoPoint3D onePt(_vertices.at(i).x(), _vertices.at(i).y(), _vertices.at(i).z());
		m_vertices.push_back(onePt);

		if (onePt.xCoord() > AABB_max_pt.xCoord())
		{
			AABB_max_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() > AABB_max_pt.yCoord())
		{
			AABB_max_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() > AABB_max_pt.zCoord())
		{
			AABB_max_pt.SetZ(onePt.zCoord());
		}
		if (onePt.xCoord() < AABB_min_pt.xCoord())
		{
			AABB_min_pt.SetX(onePt.xCoord());
		}
		if (onePt.yCoord() < AABB_min_pt.yCoord())
		{
			AABB_min_pt.SetY(onePt.yCoord());
		}
		if (onePt.zCoord() < AABB_min_pt.zCoord())
		{
			AABB_min_pt.SetZ(onePt.zCoord());
		}
	}

	int num_fac = _indices.size();
	for (int i = 0; i < num_fac; i++)
	{
		fcl::Triangle one_fs = _indices.at(i);

		faceIndex oneIndex(one_fs[0], one_fs[1], one_fs[2]);

		m_indices.push_back(oneIndex);
	}
}

bool CGeoMesh::cmpx(const faceIndex& t1, const faceIndex& t2)
{
	CGeoPoint3D p1 = get_triangle_center(t1);
	CGeoPoint3D p2 = get_triangle_center(t2);

	return p1.xCoord() < p2.xCoord();
}

bool CGeoMesh::cmpy(const faceIndex& t1, const faceIndex& t2)
{
	CGeoPoint3D p1 = get_triangle_center(t1);
	CGeoPoint3D p2 = get_triangle_center(t2);

	return p1.yCoord() < p2.yCoord();
}

bool CGeoMesh::cmpz(const faceIndex& t1, const faceIndex& t2)
{
	CGeoPoint3D p1 = get_triangle_center(t1);
	CGeoPoint3D p2 = get_triangle_center(t2);

	return p1.zCoord() < p2.zCoord();
}

std::shared_ptr<CBVHNode> CGeoMesh::buildBVH(int _left_index, int _right_index, int max_num)
{
	if (_left_index > _right_index)
		return nullptr;

	std::shared_ptr<CBVHNode> res_root = std::make_shared<CBVHNode>();

	res_root->box_min.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
	res_root->box_max.SetCoord(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE);

	// 计算 AABB
	for (int i = _left_index; i <= _right_index; i++) {
		// 最小点 AA
		faceIndex fi = m_indices[i];
		double minx = std::min(m_vertices.at(fi.index[0]).xCoord(), std::min(m_vertices.at(fi.index[1]).xCoord(), m_vertices.at(fi.index[2]).xCoord()));
		double miny = std::min(m_vertices.at(fi.index[0]).yCoord(), std::min(m_vertices.at(fi.index[1]).yCoord(), m_vertices.at(fi.index[2]).yCoord()));
		double minz = std::min(m_vertices.at(fi.index[0]).zCoord(), std::min(m_vertices.at(fi.index[1]).zCoord(), m_vertices.at(fi.index[2]).zCoord()));
		res_root->box_min.SetX(min(res_root->box_min.xCoord(), minx));
		res_root->box_min.SetY(min(res_root->box_min.yCoord(), miny));
		res_root->box_min.SetZ(min(res_root->box_min.zCoord(), minz));
		// 最大点 BB
		double maxx = std::max(m_vertices.at(fi.index[0]).xCoord(), std::max(m_vertices.at(fi.index[1]).xCoord(), m_vertices.at(fi.index[2]).xCoord()));
		double maxy = std::max(m_vertices.at(fi.index[0]).yCoord(), std::max(m_vertices.at(fi.index[1]).yCoord(), m_vertices.at(fi.index[2]).yCoord()));
		double maxz = std::max(m_vertices.at(fi.index[0]).zCoord(), std::max(m_vertices.at(fi.index[1]).zCoord(), m_vertices.at(fi.index[2]).zCoord()));
		res_root->box_max.SetX(max(res_root->box_max.xCoord(), maxx));
		res_root->box_max.SetY(max(res_root->box_max.yCoord(), maxy));
		res_root->box_max.SetZ(max(res_root->box_max.zCoord(), maxz));
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((_right_index - _left_index + 1) <= max_num) {
		res_root->number_nodes = _right_index - _left_index + 1;
		res_root->index_node   = _left_index;
		return res_root;
	}

	// 否则递归建树
	float lenx = res_root->box_max.xCoord() - res_root->box_min.xCoord();
	float leny = res_root->box_max.yCoord() - res_root->box_min.yCoord();
	float lenz = res_root->box_max.zCoord() - res_root->box_min.zCoord();
	// 按 x 划分
	if (lenx >= leny && lenx >= lenz){
		auto bound_compareX = [this](const faceIndex& a, const faceIndex& b) {return this->cmpx(a, b);};
		std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareX);
	}
	// 按 y 划分
	if (leny >= lenx && leny >= lenz){
		auto bound_compareY = [this](const faceIndex& a, const faceIndex& b) {return this->cmpy(a, b); };
		std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareY);
	}
	// 按 z 划分
	if (lenz >= lenx && lenz >= leny){
		auto bound_compareZ = [this](const faceIndex& a, const faceIndex& b) {return this->cmpz(a, b); };
		std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareZ);
	}
	// 递归
	int mid = (_left_index + _right_index) / 2;
	res_root->m_left  = buildBVH(_left_index, mid, max_num);
	res_root->m_right = buildBVH(mid + 1, _right_index, max_num);

	return res_root;
}

std::shared_ptr<CBVHNode> CGeoMesh::buildBVH_SAH(int _left_index, int _right_index, int max_num)
{
	if (_left_index > _right_index)
		return nullptr;

	std::shared_ptr<CBVHNode> res_root = std::make_shared<CBVHNode>();

	res_root->box_min.SetCoord(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE);
	res_root->box_max.SetCoord(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE);

	// 计算 AABB
	for (int i = _left_index; i <= _right_index; i++) {
		// 最小点 AA
		faceIndex fi = m_indices[i];
		double minx = std::min(m_vertices.at(fi.index[0]).xCoord(), std::min(m_vertices.at(fi.index[1]).xCoord(), m_vertices.at(fi.index[2]).xCoord()));
		double miny = std::min(m_vertices.at(fi.index[0]).yCoord(), std::min(m_vertices.at(fi.index[1]).yCoord(), m_vertices.at(fi.index[2]).yCoord()));
		double minz = std::min(m_vertices.at(fi.index[0]).zCoord(), std::min(m_vertices.at(fi.index[1]).zCoord(), m_vertices.at(fi.index[2]).zCoord()));
		res_root->box_min.SetX(min(res_root->box_min.xCoord(), minx));
		res_root->box_min.SetY(min(res_root->box_min.yCoord(), miny));
		res_root->box_min.SetZ(min(res_root->box_min.zCoord(), minz));
		// 最大点 BB
		double maxx = std::max(m_vertices.at(fi.index[0]).xCoord(), std::max(m_vertices.at(fi.index[1]).xCoord(), m_vertices.at(fi.index[2]).xCoord()));
		double maxy = std::max(m_vertices.at(fi.index[0]).yCoord(), std::max(m_vertices.at(fi.index[1]).yCoord(), m_vertices.at(fi.index[2]).yCoord()));
		double maxz = std::max(m_vertices.at(fi.index[0]).zCoord(), std::max(m_vertices.at(fi.index[1]).zCoord(), m_vertices.at(fi.index[2]).zCoord()));
		res_root->box_max.SetX(max(res_root->box_max.xCoord(), maxx));
		res_root->box_max.SetY(max(res_root->box_max.yCoord(), maxy));
		res_root->box_max.SetZ(max(res_root->box_max.zCoord(), maxz));
	}

	// 不多于 n 个三角形 返回叶子节点
	if ((_right_index - _left_index + 1) <= max_num) {
		res_root->number_nodes = _right_index - _left_index + 1;
		res_root->index_node = _left_index;
		return res_root;
	}

	// 否则递归建树
	double Cost = MAX_DOUBLE;
	int Axis = 0;
	int Split = (_left_index + _right_index) / 2;
	for (int axis = 0; axis < 3; axis++) {
		// 分别按 x，y，z 轴排序
		if (axis == 0){
			auto bound_compareX = [this](const faceIndex& a, const faceIndex& b) {return this->cmpx(a, b); };
			std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareX);
		}
		if (axis == 1){
			auto bound_compareY = [this](const faceIndex& a, const faceIndex& b) {return this->cmpy(a, b); };
			std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareY);
		}
		if (axis == 2) {
			auto bound_compareZ = [this](const faceIndex& a, const faceIndex& b) {return this->cmpz(a, b); };
			std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareZ);
		}

		// leftMax[i]: [l, i] 中最大的 xyz 值
		// leftMin[i]: [l, i] 中最小的 xyz 值
		std::vector<CGeoPoint3D> leftMax(_right_index - _left_index + 1, CGeoPoint3D(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE));
		std::vector<CGeoPoint3D> leftMin(_right_index - _left_index + 1, CGeoPoint3D(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE));
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = _left_index; i <= _right_index; i++) {
			faceIndex t = m_indices[i];
			int bias = (i == _left_index) ? 0 : 1;  // 第一个元素特殊处理

			leftMax[i - _left_index].SetX(max(leftMax[i - _left_index - bias].xCoord(), max(m_vertices.at(t.index[0]).xCoord(), max(m_vertices.at(t.index[1]).xCoord(), m_vertices.at(t.index[2]).xCoord()))));
			leftMax[i - _left_index].SetY(max(leftMax[i - _left_index - bias].yCoord(), max(m_vertices.at(t.index[0]).yCoord(), max(m_vertices.at(t.index[1]).yCoord(), m_vertices.at(t.index[2]).yCoord()))));
			leftMax[i - _left_index].SetZ(max(leftMax[i - _left_index - bias].zCoord(), max(m_vertices.at(t.index[0]).zCoord(), max(m_vertices.at(t.index[1]).zCoord(), m_vertices.at(t.index[2]).zCoord()))));

			leftMin[i - _left_index].SetX(min(leftMin[i - _left_index - bias].xCoord(), min(m_vertices.at(t.index[0]).xCoord(), min(m_vertices.at(t.index[1]).xCoord(), m_vertices.at(t.index[2]).xCoord()))));
			leftMin[i - _left_index].SetY(min(leftMin[i - _left_index - bias].yCoord(), min(m_vertices.at(t.index[0]).yCoord(), min(m_vertices.at(t.index[1]).yCoord(), m_vertices.at(t.index[2]).yCoord()))));
			leftMin[i - _left_index].SetZ(min(leftMin[i - _left_index - bias].zCoord(), min(m_vertices.at(t.index[0]).zCoord(), min(m_vertices.at(t.index[1]).zCoord(), m_vertices.at(t.index[2]).zCoord()))));
		}

		std::vector<CGeoPoint3D> rightMax(_right_index - _left_index + 1, CGeoPoint3D(MIN_DOUBLE, MIN_DOUBLE, MIN_DOUBLE));
		std::vector<CGeoPoint3D> rightMin(_right_index - _left_index + 1, CGeoPoint3D(MAX_DOUBLE, MAX_DOUBLE, MAX_DOUBLE));
		// 计算前缀 注意 i-l 以对齐到下标 0
		for (int i = _right_index; i >= _left_index; i--) {
			faceIndex t = m_indices[i];
			int bias = (i == _right_index) ? 0 : 1;  // 第一个元素特殊处理

			rightMax[i - _left_index].SetX(max(rightMax[i - _left_index + bias].xCoord(), max(m_vertices.at(t.index[0]).xCoord(), max(m_vertices.at(t.index[1]).xCoord(), m_vertices.at(t.index[2]).xCoord()))));
			rightMax[i - _left_index].SetY(max(rightMax[i - _left_index + bias].yCoord(), max(m_vertices.at(t.index[0]).yCoord(), max(m_vertices.at(t.index[1]).yCoord(), m_vertices.at(t.index[2]).yCoord()))));
			rightMax[i - _left_index].SetZ(max(rightMax[i - _left_index + bias].zCoord(), max(m_vertices.at(t.index[0]).zCoord(), max(m_vertices.at(t.index[1]).zCoord(), m_vertices.at(t.index[2]).zCoord()))));

			rightMin[i - _left_index].SetX(min(rightMin[i - _left_index + bias].xCoord(), min(m_vertices.at(t.index[0]).xCoord(), min(m_vertices.at(t.index[1]).xCoord(), m_vertices.at(t.index[2]).xCoord()))));
			rightMin[i - _left_index].SetY(min(rightMin[i - _left_index + bias].yCoord(), min(m_vertices.at(t.index[0]).yCoord(), min(m_vertices.at(t.index[1]).yCoord(), m_vertices.at(t.index[2]).yCoord()))));
			rightMin[i - _left_index].SetZ(min(rightMin[i - _left_index + bias].zCoord(), min(m_vertices.at(t.index[0]).zCoord(), min(m_vertices.at(t.index[1]).zCoord(), m_vertices.at(t.index[2]).zCoord()))));
		}

		// 遍历寻找分割
		double cost = MAX_DOUBLE;
		int split = _left_index;
		for (int i = _left_index; i <= _right_index - 1; i++) {
			double lenx, leny, lenz;
			// 左侧 [l, i]
			CGeoPoint3D leftAA = leftMin[i - _left_index];
			CGeoPoint3D leftBB = leftMax[i - _left_index];
			lenx = leftBB.xCoord() - leftAA.xCoord();
			leny = leftBB.yCoord() - leftAA.yCoord();
			lenz = leftBB.zCoord() - leftAA.zCoord();
			double leftS = 2.0 * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
			double leftCost = leftS * (i - _left_index + 1);

			// 右侧 [i+1, r]
			CGeoPoint3D rightAA = rightMin[i + 1 - _left_index];
			CGeoPoint3D rightBB = rightMax[i + 1 - _left_index];
			lenx = rightBB.xCoord() - rightAA.xCoord();
			leny = rightBB.yCoord() - rightAA.yCoord();
			lenz = rightBB.zCoord() - rightAA.zCoord();
			float rightS = 2.0 * ((lenx * leny) + (lenx * lenz) + (leny * lenz));
			float rightCost = rightS * (_right_index - i);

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
	if (Axis == 0) {
		auto bound_compareX = [this](const faceIndex& a, const faceIndex& b) {return this->cmpx(a, b); };
		std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareX);
	}
	if (Axis == 1) {
		auto bound_compareY = [this](const faceIndex& a, const faceIndex& b) {return this->cmpy(a, b); };
		std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareY);
	}
	if (Axis == 2) {
		auto bound_compareZ = [this](const faceIndex& a, const faceIndex& b) {return this->cmpz(a, b); };
		std::sort(m_indices.begin() + _left_index, m_indices.begin() + _right_index + 1, bound_compareZ);
	}

	// 递归
	res_root->m_left  = buildBVH_SAH(_left_index, Split, max_num);
	res_root->m_right = buildBVH_SAH(Split + 1, _right_index, max_num);

	return res_root;
}

CGeoTriangle CGeoMesh::get_triangle(faceIndex _face_index)
{
	CGeoTriangle res_t(m_vertices.at(_face_index.index[0]), m_vertices.at(_face_index.index[1]), m_vertices.at(_face_index.index[2]));
	return res_t;
}

CGeoPoint3D  CGeoMesh::get_triangle_center(faceIndex _face_index)
{
	CGeoTriangle one_t(m_vertices.at(_face_index.index[0]), m_vertices.at(_face_index.index[1]), m_vertices.at(_face_index.index[2]));
	CGeoPoint3D one_c = one_t.getCenter();
	return one_c;
}

vtkSmartPointer<vtkActor> CGeoMesh::render(vtkRBG _rgb)
{
	m_actor_Mesh = vtkActor::New();

	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  stl_cell = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colors->SetNumberOfComponents(3);

	//// step1:先把所有的放入点的集合中
	int num_vert = m_vertices.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_vert);
	for (int i = 0; i < num_vert; i++)
	{
		all_points->SetPoint(i, m_vertices[i].xCoord(), m_vertices[i].yCoord(), m_vertices[i].zCoord()); // 将坐标存储进点类中
	}

	stl_cell->SetNumberOfCells(m_indices.size());
	for (int i = 0; i < m_indices.size(); i++)
	{
		int id1 = m_indices[i].index[0];
		int id2 = m_indices[i].index[1];
		int id3 = m_indices[i].index[2];
		vtkSmartPointer<vtkTriangleStrip> triangleStrip = vtkSmartPointer<vtkTriangleStrip>::New();
		triangleStrip->GetPointIds()->SetNumberOfIds(3);
		triangleStrip->GetPointIds()->SetId(0, id1);
		triangleStrip->GetPointIds()->SetId(1, id2);
		triangleStrip->GetPointIds()->SetId(2, id3);
		stl_cell->InsertNextCell(triangleStrip);
	}

	//创建vtkPolyData
	m_polydata = vtkSmartPointer<vtkPolyData>::New();
	m_polydata->SetPoints(all_points);//指定数据集的几何结构
	m_polydata->SetStrips(stl_cell);

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(m_polydata);

	m_actor_Mesh->GetProperty()->SetColor(_rgb.R, _rgb.G, _rgb.B);
	m_actor_Mesh->GetProperty()->SetPointSize(5);
	m_actor_Mesh->SetMapper(mapper);

	return m_actor_Mesh;
}

vtkSmartPointer<vtkActor> CGeoMesh::render(std::vector<vtkRBG>& _rgbSets)
{
	m_actor_Mesh = vtkActor::New();

	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  stl_cell = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colorsArray = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colorsArray->SetNumberOfComponents(3);

	//// 点
	int num_vert = m_vertices.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_vert);
	for (int i = 0; i < num_vert; i++)
	{
		all_points->SetPoint(i, m_vertices[i].xCoord(), m_vertices[i].yCoord(), m_vertices[i].zCoord()); // 将坐标存储进点类中
	}

	//// 面cell
	stl_cell->SetNumberOfCells(m_indices.size());
	for (int i = 0; i < m_indices.size(); i++)
	{
		int id1 = m_indices[i].index[0];
		int id2 = m_indices[i].index[1];
		int id3 = m_indices[i].index[2];
		vtkSmartPointer<vtkTriangleStrip> triangleStrip = vtkSmartPointer<vtkTriangleStrip>::New();
		triangleStrip->GetPointIds()->SetNumberOfIds(3);
		triangleStrip->GetPointIds()->SetId(0, id1);
		triangleStrip->GetPointIds()->SetId(1, id2);
		triangleStrip->GetPointIds()->SetId(2, id3);
		stl_cell->InsertNextCell(triangleStrip);
	}

	//创建vtkPolyData
	m_polydata = vtkSmartPointer<vtkPolyData>::New();
	m_polydata->SetPoints(all_points);//指定数据集的几何结构
	m_polydata->SetStrips(stl_cell);

	int num_color = _rgbSets.size();
	for (int i = 0; i < num_color; i++)
	{
		vtkRBG thisColor = _rgbSets.at(i);
		unsigned char color[3] = { (unsigned char)(thisColor.R * 255), (unsigned char)(thisColor.G * 255), (unsigned char)(thisColor.B * 255) };
		colorsArray->InsertTypedTuple(i, color);
		colorsArray->InsertNextTypedTuple(color);
	}

	m_polydata->GetPointData()->SetScalars(colorsArray);

	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputData(m_polydata);
	mapper->SetScalarModeToUsePointData();

	m_actor_Mesh->GetProperty()->SetPointSize(5);
	m_actor_Mesh->SetMapper(mapper);

	return m_actor_Mesh;
}

void CGeoMesh::update_byPolydate()
{
	m_polydata->DeleteCells();

	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray>		  stl_cell = vtkSmartPointer<vtkCellArray>::New();
	vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colors->SetNumberOfComponents(3);

	int num_vert = m_vertices.size();
	//   必须先设置集合大小
	all_points->SetNumberOfPoints(num_vert);
	for (int i = 0; i < num_vert; i++)
	{
		all_points->SetPoint(i, m_vertices[i].xCoord(), m_vertices[i].yCoord(), m_vertices[i].zCoord()); // 将坐标存储进点类中
	}

	stl_cell->SetNumberOfCells(m_indices.size());
	for (int i = 0; i < m_indices.size(); i++)
	{
		int id1 = m_indices[i].index[0];
		int id2 = m_indices[i].index[1];
		int id3 = m_indices[i].index[2];
		vtkSmartPointer<vtkTriangleStrip> triangleStrip = vtkSmartPointer<vtkTriangleStrip>::New();
		triangleStrip->GetPointIds()->SetNumberOfIds(3);
		triangleStrip->GetPointIds()->SetId(0, id1);
		triangleStrip->GetPointIds()->SetId(1, id2);
		triangleStrip->GetPointIds()->SetId(2, id3);
		stl_cell->InsertNextCell(triangleStrip);
	}

	//创建vtkPolyData
	m_polydata = vtkSmartPointer<vtkPolyData>::New();
	m_polydata->SetPoints(all_points);//指定数据集的几何结构
	m_polydata->SetStrips(stl_cell);
	m_polydata->Modified();

}

void CGeoMesh::output_stl_file()
{
	QFile p("car.stl");
	if (p.open(QFile::WriteOnly | QIODevice::Text)) {
		QTextStream s(&p);

		int num_vertex = m_vertices.size();
		int num_indes = m_indices.size();

		QString line = "OFF";
		s << line << "\n";

		line = QString::number(num_vertex) + " " + QString::number(num_indes) + " " + "0";
		s << line << "\n";

		for (int i = 0; i < num_vertex; i++) {
			line = QString::number(m_vertices.at(i).xCoord(), 'f', 3) + " " + QString::number(m_vertices.at(i).yCoord(), 'f', 3) + " " + QString::number(m_vertices.at(i).zCoord(), 'f', 3);
			s << line << "\n";
		}

		for (int i = 0; i < num_indes; i++) {
			line = QString::number(3) + " " + QString::number(m_indices.at(i).index[0]) + " " + QString::number(m_indices.at(i).index[1]) + " " + QString::number(m_indices.at(i).index[2]);
			s << line << "\n";
		}
	}
}