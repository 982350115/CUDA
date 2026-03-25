#include "stdafx.h"
#include "CMachineToolAddress.h"


void CMachineToolAddress::clear_all()
{
	_address.clear();
}

void CMachineToolAddress::clear(int _key)
{
	_address.erase(_key);
}

void CMachineToolAddress::insert(int _key, double _val)
{
	_address[_key] = _val;
}

int	CMachineToolAddress::number()
{
	return _address.size();
}

bool CMachineToolAddress::if_have(int _key)
{
	if (_address.find(_key) != _address.end()) {
		return true;
	}
	else
		return true;
}

double CMachineToolAddress::get(int _key)
{
	return _address[_key];
}

std::vector<addressInfo> CMachineToolAddress::get_all()
{
	std::vector<addressInfo> res;

	for (std::map<int, double>::iterator it = _address.begin(); it != _address.end(); ++it) {
		//std::cout << it->first << " is " << it->second << " years old." << std::endl;
		addressInfo oneInfo;
		oneInfo.key = it->first;
		oneInfo.value = it->second;

		res.push_back(oneInfo);
	}

	return res;
}