#pragma once

struct addressInfo
{
	int    key   = 0;
	double value = 0;
};

class CMachineToolAddress
{
public:
	CMachineToolAddress() {};
	~CMachineToolAddress() {};

public:
	void					 clear_all();
	void					 clear(int _key);
	void					 insert(int _key, double _val);
	int						 number();
	bool					 if_have(int _key);
	double					 get(int _key);
	std::vector<addressInfo> get_all();

private:
	std::map<int, double> _address;
};

