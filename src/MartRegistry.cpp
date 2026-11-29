/*
 * MartRegistry.cpp
 *
 *  Created on: Jul 22, 2010
 *      Author: Dao Hai Nam
 */

#include "MartRegistry.h"

MartRegistry::MartRegistry() {
}

MartRegistry::~MartRegistry() {
	if (_instance != null)
	{
		delete _instance;
		_instance = null;
	}
}

MartRegistry* MartRegistry::GetInstance() {
	if (_instance == null)
	{
		_instance = new MartRegistry();
		_instance->Construct();
	}

	return _instance;
}

void MartRegistry::Construct() {
	_martList.Construct();
}

Mart* MartRegistry::FindMartById(int martId) {
	int i =	_martList.GetCount();
	Mart* m = new Mart();
	while (i > 0)
	{
		_martList.GetAt(--i, *m);

		if (m->GetId() == martId)
			return m;
	}

	delete m;
	return null;
}

IListT<String>* MartRegistry::GetCategoriesN()
{
	IListT<String>* pList = new LinkedListT<String>();
	Mart m;
	int i =	_martList.GetCount();
	while (i > 0)
	{
		_martList.GetAt(--i, m);

		if (!pList->Contains(m.GetCategory()))
		{
			pList->Add(m.GetCategory());
		}
	}

	return pList;
}

MartRegistry* MartRegistry::_instance;

