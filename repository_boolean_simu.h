#pragma once
#include <QThread>
#include "repository_simu.h"
#include <queue>
#include "CTriDexel.h"
#include "CDexelObjectRaw.h"


class repository_boolean_Buffer
{
public:
	repository_boolean_Buffer();
	~repository_boolean_Buffer();

	static std::shared_ptr<repository_boolean_Buffer> get_instance();
	static std::shared_ptr<repository_boolean_Buffer> uniqueInstance;

public:
	//void cut_pixels(std::shared_ptr<CTriDexel> _pixel_in);
	//void push_dexels(std::shared_ptr<CTriDexel> _dexel_in);
	//std::shared_ptr<CTriDexel> pop_dexel();
	//int  num_dexels();
	void cut_pixels(std::shared_ptr<CDexelObjectRaw> _pixel_in);
	void push_dexels(std::shared_ptr<CDexelObjectRaw> _dexel_in);
	std::shared_ptr<CDexelObjectRaw> pop_dexel();
	int  num_dexels();

public:
	//std::queue<std::shared_ptr<CTriDexel>>  result_dexels;
	std::queue<std::shared_ptr<CDexelObjectRaw>>  result_dexels;
	std::shared_ptr<CTriDexel> dexel_workpiece;
};

class repository_boolean_simu : public QThread
{
	Q_OBJECT
public:
	repository_boolean_simu(QObject* parent);
	virtual ~repository_boolean_simu();

public:
	virtual void								run();
	virtual void								update();
	virtual void								stop();

	vtkActor_ptr                                blank_actor;
	std::shared_ptr<CTriDexel>                  dexel_workpiece;

private:
	bool                                        if_run = true;
	bool                                        if_need_update = true;
	bool                                        if_last_update_done = true;
	int                                         counter = 0;

public slots:
	void                                        slot_outputResult_points();
	void                                        slotStopRenderAfterBoolean();
	void                                        slotUpdateRenderDone();

signals:
	void                                        sendAddVTKSignal(vtkActor_ptr _signal);
	void										sendUpdateSignal();
	void                                        sendInfo(QString _info);
};

typedef std::shared_ptr<repository_boolean_simu> PTR_repository_boolean_simu;

