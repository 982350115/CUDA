#pragma once
#include <list>

class Observer;

class SubjectRaw
{
public:
	SubjectRaw(void);
	~SubjectRaw(void);

public:
	void RegisterObserver(Observer* observer);
	void NotifyObservers();
	void RemoveAllObserver();
	void RemoveObserver(Observer* observer);

private:
	std::list<Observer *> _observers;
};
