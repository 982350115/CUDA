#pragma once
#include "repository.h"
#include "robot_module.h"

class CAMTOOLSQILIB_EXPORT repository_circum  : public repository
{
	Q_OBJECT

public:
	//repository_circum(QObject *parent);
	repository_circum();
	virtual ~repository_circum();

	virtual std::string				type_name() const { return type_name_; }
	virtual void					destroy();
	void							showFrame();
	void							hideFrame();

	virtual void					on_transform_update();
	virtual void					showDemonstrator();
	virtual void					showDemonstrator(std::shared_ptr<CFormInterfaceBase> _dlg_ptr);

	void							set_frame_matrix(transform_matrix_ptr _m);
	void                            import_stl_model(QString _path);

private:
	std::shared_ptr<QWidget>        interDlg_ptr;

	PTR_vtkCoord					frame_simu_ptr;
	CRobotMatrix                    m_frame_current_matrix;
	std::vector<robot_module_ptr>   circumstances_static;
};

typedef std::shared_ptr<repository_circum> PTR_repository_circum;