/*
 * MartServiceManager.h
 *
 *  Created on: Jul 26, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTSERVICEMANAGER_H_
#define MARTSERVICEMANAGER_H_

#include "Mart.h"
#include "Category.h"
#include "Product.h"
#include "Cart.h"
#include "CartItem.h"
#include "CheckoutData.h"
#include "ConfirmationData.h"
#include "HttpServiceChannel.h"

using namespace Osp::Net::Http;
using namespace Osp::Base::Collection;

class ServiceManager {
	HttpSession* _pHttpSession;
	Mart* _pMart;
	Cache* _pCache;
	ArrayList* _pCategories;
	Product* _pSelectedProduct;
	Cart *_pCart;
	CheckoutData *_pCheckoutData;
	ConfirmationData *_pConfirmationData;
	CartItem* _updatingCartItem;

	static ServiceManager* _pInstance;

	void duplicateCategoryTree(Category* cat1Parent, ArrayList* cat1, const ArrayList* cat2);
public:
	ServiceManager();
	virtual ~ServiceManager();

	result Initialize(const Mart &mart);

	HttpSession* getHttpSession() {
		return _pHttpSession;
	}

	static ServiceManager* getInstance();

	ServiceManager* setMart(const Mart &mart);

	Mart* getMart() {
		return _pMart;
	}

	Cart* getCart()
	{
		return _pCart;
	}

	Cache* getServiceCache() {
		return _pCache;
	}

	CheckoutData* getCheckoutData()
	{
		return _pCheckoutData;
	}

	ConfirmationData* getConfirmationData()
	{
		return _pConfirmationData;
	}

	ServiceManager* setCategoryList(const ArrayList* pCategories);

	ArrayList* getCategories() {
		return _pCategories;
	}

	MartObject* findMartObjectById(const String &objectId, ArrayList* pParent, bool findInSubCategory);

	CartItem* getUpdatingCartItem() const
    {
        return _updatingCartItem;
    }

    void setUpdatingCartItem(CartItem* updatingCartItem)
    {
        this->_updatingCartItem = updatingCartItem;
    }

    Product *getSelectedProduct() const
    {
        return _pSelectedProduct;
    }

    void setSelectedProduct(Product *selectedProduct)
    {
        this->_pSelectedProduct = selectedProduct;
    }

};

#endif /* MARTSERVICEMANAGER_H_ */
