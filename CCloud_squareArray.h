#pragma once
#include "CGeoPoint3D.h"
#include "CDelaunayMesh.h"

//typedef std::vector<CGeoPoint3D> VecLine;

class CCloud_squareArray
{
public:
	CCloud_squareArray() {}
	~CCloud_squareArray() {}

	void			  clear();
	void			  pushBack(std::vector<CGeoPoint3D>& _line);

	// ×ª»»³ÉMesh
	CDelaunayMesh     output_mesh(bool if_z_dir = true);

	std::vector<CGeoPoint3D> get_firstArray();
	std::vector<CGeoPoint3D> get_lastArray();

private:
	std::vector<std::vector<CGeoPoint3D>> squareArray;
};

