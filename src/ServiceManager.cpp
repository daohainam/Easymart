/*
 * MartServiceManager.cpp
 *
 *  Created on: Jul 26, 2010
 *      Author: Dao Hai Nam
 */

#include "ServiceManager.h"
#include "MartServiceChannel.h"

ServiceManager* ServiceManager::_pInstance = null;

ServiceManager::ServiceManager() {
	this->_pMart = null;
	this->_pCategories = null;
}

ServiceManager::~ServiceManager() {
	if (this->_pMart != null)
		delete _pMart;
}

ServiceManager* ServiceManager::getInstance() {
	if (_pInstance == null)	{
		_pInstance = new ServiceManager();
	}

	return _pInstance;
}

ServiceManager* ServiceManager::setMart(const Mart &mart) {
	Initialize(mart);

	// Create HTTP Session
	String* pProxyAddr = null;
	_pHttpSession = new HttpSession();
	_pHttpSession->Construct(NET_HTTP_SESSION_MODE_NORMAL, pProxyAddr, mart.GetHostAddress(), null);

	return this;
}

ServiceManager* ServiceManager::setCategoryList(const ArrayList* pCategories) {

	//free existing category tree
	if (this->_pCategories)
	{
		this->_pCategories->RemoveAll();
	}
	else
	{
		this->_pCategories = new ArrayList;
	}

	//duplicate assigned tree
	duplicateCategoryTree(null, this->_pCategories, pCategories);

	return this;
}

result ServiceManager::Initialize(const Mart &mart) {
	result r = E_SUCCESS;

	this->_pMart = new Mart();
	*(this->_pMart) = mart;

	_pCache = new Cache();
	_pCart = new Cart();
	_pCart->Construct();
	_pCheckoutData = new CheckoutData();
	_pConfirmationData = new ConfirmationData();

	_pCheckoutData->setPaymentMethod(PaymentMethod::getPaymentMethod(mart.getDefaultPaymentMethod()));
	_pCheckoutData->setShippingMethod(ShippingMethod::getShippingMethod(mart.getDefaultShippingMethod()));

//	_pCheckoutData->setComments(L"Please deliver in working hours. Thanks.");
//	_pCheckoutData->setPassword(L"111111");

	return r;
}

void ServiceManager::duplicateCategoryTree(Category* cat1Parent, ArrayList* cat1, const ArrayList* cat2)
{
	Category* pClonedCategory;
	Category* pTemp;

	AppAssert(cat1);

	if (cat2) {
		IEnumerator* en = cat2->GetEnumeratorN();

		while (en->MoveNext() == E_SUCCESS)
		{
			pTemp = static_cast<Category *> (en->GetCurrent());

			pClonedCategory = new Category;
			pClonedCategory->Construct(cat1Parent);

			//duplicate the object before calling Construct to not overide default parent and sub category list
			pClonedCategory->setObjectId(pTemp->getObjectId());
			pClonedCategory->setDisplayName(pTemp->getDisplayName());
			pClonedCategory->setProductCount(pTemp->getProductCount());

			duplicateCategoryTree(pClonedCategory, pClonedCategory->getSubObjects(), pTemp->getSubObjects());

			cat1->Add(*pClonedCategory);
		}

		delete en;
	}
}

MartObject* ServiceManager::findMartObjectById(const String &objectId, ArrayList* pParent, bool findInSubCategory)
{
	if (pParent == null)
	{
		pParent = this->_pCategories;
	}
	AppAssert(pParent);
	int count = pParent->GetCount();

	for (int i = 0; i < count; i++)
	{
		MartObject* pMartObject = static_cast<MartObject*>(pParent->GetAt(i));
		if (pMartObject->getType() == MART_OBJECT_CATEGORY)
		{
			Category* pCategory = static_cast<Category*>(pMartObject);
			if (pCategory->getObjectId() == objectId)
				return pCategory;
		}
	}

	if (findInSubCategory)
	{
		for (int i = 0; i < count; i++)
		{
			MartObject* pMartObject = static_cast<MartObject*>(pParent->GetAt(i));
			if (pMartObject->getType() == MART_OBJECT_CATEGORY)
			{
				Category* pCategory = static_cast<Category*>(pMartObject);
				MartObject* pCategoryFound = static_cast<MartObject*>(findMartObjectById(objectId, pCategory->getSubObjects(), findInSubCategory));

				if (pCategoryFound != null && pCategoryFound->getType() == MART_OBJECT_CATEGORY)
					return pCategoryFound;
			}
		}
	}

	return  null;
}

