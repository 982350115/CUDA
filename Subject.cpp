#include "StdAfx.h"

#include "Subject.h"
#include "Observer.h"

SubjectRaw::SubjectRaw(void)
{
}

SubjectRaw::~SubjectRaw(void)
{
}

void SubjectRaw::RegisterObserver( Observer* observer )
{
	_observers.push_front(observer);
}

void SubjectRaw::NotifyObservers()
{
	for(std::list<Observer*>::iterator i = _observers.begin();
		i != _observers.end(); ++i)
	{
		(*i)->Update(*this);
	}
}

void SubjectRaw::RemoveAllObserver()
{
	_observers.clear();
}

void SubjectRaw::RemoveObserver( Observer* observer )
{
	_observers.remove(observer);
}
