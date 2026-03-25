#pragma once
#include "repository.h"
#include "defines_typedef.h"
#include "repository_path_simuThread.h"
#include "repository_machineTool_simuThread.h"
#include "CNCCompressPath.h"
#include "repository_boolean_simu.h"
#include "repository_meshDexel_simu.h"

class CAMTOOLSQILIB_EXPORT repository_path : public repository
{
	Q_OBJECT

public:
	repository_path();
	virtual ~repository_path();

public:
	void							  import_file(QString _filePath);

	void							  interpolate_path();
	void							  set_actived_name();
	void							  reset_name();

	void                              inactive_simu_path();
	void							  active_simu_path();
	void							  start_simu_path();
	void							  stop_simu_path();

public slots:
	void                              single_simu_path(int _lineID);

signals:
	void                              signal_simu_line(int _lineID);

public:
	std::vector<InfoPosMachineToolBlock_Tool> get_path_after_interpolate();

protected:
	//保存读进来的原始G代码
	std::vector<InfoGCodes>					  GCodeFile;

	// InfoPosMachineToolBlock_Tool是按照刀具划分的单个刀具轨迹，path_after_interpolate是多个刀具轨迹的集合
	std::vector<InfoPosMachineToolBlock_Tool> path_after_interpolate;

	PTR_repository_path_simu				  simu_path_ptr;
	PTR_repository_meshDexel_simu             simu_dexel_ptr;
	PTR_repository_boolean_simu               simu_boolean_ptr;

	CNCCompressPath                           compress_tool;

};

typedef std::shared_ptr<repository_path> PTR_repository_path;

