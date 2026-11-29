/*
 * Category.h
 *
 *  Created on: Jul 24, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CATEGORY_H_
#define CATEGORY_H_

#include <FBase.h>
#include "DataObject.h"

using namespace Osp::Base::Collection;

class Category: public MartObject {
	ArrayList _subObjects;
	bool _productsLoaded;
	int _productCount;
public:
	Category();
	virtual ~Category();

    result Construct(Category* pParent) {
		this->setParent(pParent);

		return E_SUCCESS;
	}

	bool operator!=(const Category &c) const {
		return this->_objectId != c._objectId;
	}

	bool operator==(const Category &c) const {
		return this->_objectId == c._objectId;
	}

    int getProductCount() const
    {
        return _productCount;
    }

    void setProductCount(int _productCount)
    {
        this->_productCount = _productCount;
    }

    ArrayList* getSubObjects() {
		return &this->_subObjects;
	}

    bool getProductsLoaded() const
	{
    	return _productsLoaded;
	}

	void setProductsLoaded(bool _productsLoaded)
	{
		this->_productsLoaded = _productsLoaded;
	}
};

#endif /* CATEGORY_H_ */
