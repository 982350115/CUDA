#pragma once

typedef std::vector<std::vector<std::string>> table_string;

class CCsvTranslator
{
public:
	CCsvTranslator() {}
	~CCsvTranslator() {}

public:
	table_string readFile(std::string _filePath);

};



