#pragma once
#include "repository.h"

class CAMToolsDispatcher : public repository
{
public:
	using base_class = repository;
	CAMToolsDispatcher();
	~CAMToolsDispatcher();

	//////////////////////////////////////////////////////////////////////////
	// 虚函数
	//////////////////////////////////////////////////////////////////////////
	virtual void		init() override;
	virtual void		handler_to_message(const std::wstring& _msg) const override;
	virtual void		handler_to_status_bar_value(int _status_bar_value) const override;

	QStatusBar* statusBar_ = nullptr;
	QProgressBar* progressBar_ = nullptr;
};

