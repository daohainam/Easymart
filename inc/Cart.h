/*
 * Cart.h
 *
 *  Created on: Sep 21, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CART_H_
#define CART_H_

#include <FBase.h>
#include "Product.h"
#include "CartItem.h"

using namespace Osp::Base;
using namespace Osp::Base::Collection;
using namespace Osp::Base::Runtime;

class Cart {
	HashMap _items;
	Mutex _lock;

public:
	Cart();
	virtual ~Cart();
	result Construct();

	bool IsEmpty()
	{
		return _items.GetCount() == 0;
	}
	double GetTotalPrice();
	void Clear();

	void Add(Product *pProduct, int count);
	void Remove(String productId);
	IList *getCartItemsN();
	CartItem* getCartItem(const String &productId);
};

#endif /* CART_H_ */
