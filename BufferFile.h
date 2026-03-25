#pragma once
#include "Subject.h"

class BufferFile : public SubjectRaw
{
public:
	BufferFile() {}
	~BufferFile() {}

	static std::shared_ptr<BufferFile> get_instance();
	static std::shared_ptr<BufferFile> uniqueInstance;

	void setGCodes(std::vector<InfoGCodes>& _file);
	std::vector<InfoGCodes>& getGCodes();
	void clearAll();

private:
	//保存读进来的原始G代码
	std::vector<InfoGCodes> GCodeFile;
};

