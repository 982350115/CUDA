#pragma once
#include "defines_vtk.h"
#include "CFCLObject.h"

class VTK_STLMesh
{
public:
	VTK_STLMesh();
	~VTK_STLMesh();

private:
	std::shared_ptr<CFCLObject>  module_obj;
};

