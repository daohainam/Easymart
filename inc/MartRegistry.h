/*
 * MartRegistry.h
 *
 *  Created on: Jul 22, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTREGISTRY_H_
#define MARTREGISTRY_H_

#include <FBase.h>
#include "Mart.h"

using namespace Osp::Base::Collection;

class MartRegistry {
	ArrayListT<Mart> _martList;
	static MartRegistry* _instance;

public:
	MartRegistry();
	virtual ~MartRegistry();

	void Construct();
	static MartRegistry* GetInstance();

	IEnumeratorT<Mart>* GetEnumerator() {
		return _martList.GetEnumeratorN();
	}

	result Register(const Mart &mart) {
		return _martList.Add(mart);
	}

	result Unregister(const Mart &mart) {
		return _martList.Remove(mart);
	}

	void UnregisterAll() {
		_martList.RemoveAll();
	}

	Mart* FindMartById(int martId);

	IListT<String>* GetCategoriesN();
};

#endif /* MARTREGISTRY_H_ */
