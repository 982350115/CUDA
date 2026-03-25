#pragma once
#include "defines_typedef.h"
#include "repository.h"
#include "CRobotMatrix.h"
#include "defines_vtk.h"
#include "VTK_Coord.h"
#include "repository_machineNode.h"

class CFormFrameSet;
typedef std::shared_ptr<CFormFrameSet> PTR_FormFrameSet;

class CAMTOOLSQILIB_EXPORT repository_frame : public repository_machineNode//repository 
{
public:
	repository_frame();
	virtual ~repository_frame();

	virtual std::string	 type_name() const { return type_name_; }
	virtual void         destroy();
	void                 showFrame();
	void                 hideFrame();

	virtual void		 on_transform_update();
	virtual void         showDemonstrator();
	virtual void         showDemonstrator(std::shared_ptr<CFormInterfaceBase> _dlg_ptr);

	void                 set_frame_matrix(transform_matrix_ptr _m);

private:
	std::shared_ptr<QWidget>        interDlg_ptr;

	PTR_vtkCoord					frame_simu_ptr;
	CRobotMatrix                    m_frame_current_matrix;
};

typedef std::shared_ptr<repository_frame> PTR_repository_frame;

