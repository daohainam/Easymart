/*
 * Cart.cpp
 *
 *  Created on: Sep 21, 2010
 *      Author: Dao Hai Nam
 */

#include "Cart.h"

Cart::Cart() {
	// TODO Auto-generated constructor stub

}

Cart::~Cart() {
	// TODO Auto-generated destructor stub
}

result Cart::Construct()
{
	_lock.Create();
	return this->_items.Construct();
}

void Cart::Add(Product *pProduct, int count)
{
	//Product* p;
	CartItem *pCartItem;
	bool exists = false;

	AppAssert(pProduct);
	AppAssert(count >= 0);

	String* pKey = new String(pProduct->getObjectId());

	_lock.Acquire();

	this->_items.ContainsKey(*pKey, exists);

	if (exists)
	{
		pCartItem = static_cast<CartItem *>(_items.GetValue(pProduct->getObjectId()));

		pCartItem->setCount(pCartItem->getCount() + count);
	}
	else
	{
		pCartItem = new CartItem();
		//p = new Product();

		//*p = *pProduct;

		pCartItem->setProduct(pProduct);
		pCartItem->setCount(pCartItem->getCount() + count);

		_items.Add(*pKey, *pCartItem);
	}

	_lock.Release();
    //AppLog("%i of %S added to cart", count, pProduct->getDisplayName().GetPointer());
}

void Cart::Remove(String productId)
{
	//CartItem *pCartItem;
	bool exists;

	_lock.Acquire();

	this->_items.ContainsKey(productId, exists);

	if (exists)
	{
		_items.Remove(productId, true);
	}
	_lock.Release();
}

IList * Cart::getCartItemsN()
{
	return _items.GetValuesN();
}


double Cart::GetTotalPrice()
{
	_lock.Acquire();

	IMapEnumerator* p = _items.GetMapEnumeratorN();
	double total = 0;
	while (p->MoveNext() == E_SUCCESS)
	{
		CartItem *pCartItem = static_cast<CartItem *>(p->GetValue());

		total += pCartItem->getTotalPrice();
	}
	delete p;

	_lock.Release();
	return total;
}

void Cart::Clear()
{
	_lock.Acquire();
	_items.RemoveAll(false);
	_lock.Release();
}

CartItem* Cart::getCartItem(const String &productId)
{
	CartItem* pCartItem = null;

	_lock.Acquire();

	bool exists;
	_items.ContainsKey(productId, exists);
	if (exists)
	{
		pCartItem = static_cast<CartItem *>(_items.GetValue(productId));
	}
	_lock.Release();

	return pCartItem;
}
