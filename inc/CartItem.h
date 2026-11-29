/*
 * CartItem.h
 *
 *  Created on: Sep 21, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CARTITEM_H_
#define CARTITEM_H_

#include "Product.h"

class CartItem: public Object {
	Product* _pProduct;
	int _count;
public:
	CartItem();
	virtual ~CartItem();

    int getCount() const
    {
        return _count;
    }

    Product *getProduct() const
    {
        return _pProduct;
    }

    void setCount(int count)
    {
    	if (count >= 0)
    	{
    		this->_count = count;
    	}
    	else
    	{
    		this->_count = 0;
    	}
    }

    void setProduct(Product *pProduct)
    {
        this->_pProduct = pProduct;
    }

    double getTotalPrice()
    {
    	if (_pProduct)
    	{
			return _pProduct->getPrice() * this->_count;
    	}
    	else
    	{
    		return 0;
    	}
    }
};

#endif /* CARTITEM_H_ */
