/*
 * CategoryForm.cpp
 *
 *  Created on: Jul 18, 2010
 *      Author: Dao Hai Nam
 */

#include "CategoryForm.h"

CategoryForm::CategoryForm() {
	// TODO Auto-generated constructor stub
	this->_pCurrentParent = null;
	this->_pNoImageThumb = null;
}

CategoryForm::~CategoryForm() {
	if (_pNoImageThumb)
		delete this->_pNoImageThumb;
}

result CategoryForm::OnInitializing(void)
{
	AppLog("Init CategoryForm");

	result r = EasyMartBaseForm::OnInitializing();

    //this->AddOrientationEventListener(*this);

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_VIEW_CART);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	_pCategoryFormat = new CustomListItemFormat;
	_pCategoryFormat->Construct();
	//_pCategoryFormat->AddElement(ID_FORMAT_CATEGORY_IMAGE, Osp::Graphics::Rectangle(0, 0, 32, 32));
	_pCategoryFormat->AddElement(ID_FORMAT_CATEGORY_NAME, Osp::Graphics::Rectangle(30, 25, 420, 65), 34, Color::COLOR_WHITE, Color::COLOR_WHITE);

	_pProductFormat = new CustomListItemFormat;
	_pProductFormat->Construct();
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_IMAGE, Osp::Graphics::Rectangle(5, 5, 100, 100));
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_NAME, Osp::Graphics::Rectangle(120, 15, 360, 75), 26, Color::COLOR_WHITE, Color::COLOR_WHITE);
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_PRICE, Osp::Graphics::Rectangle(300, 80, 175, 30), 26, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_RATE, Osp::Graphics::Rectangle(120, 80, 100, 20), 24, Color::COLOR_YELLOW, Color::COLOR_YELLOW);

	_pDownloadingDataPopup = new Popup();
    _pDownloadingDataPopup->Construct("IDP_UPDATING_MART_POPUP");

    _pAnimation = AnimationUtils::CreateWaitingAnimationN();
    _pAnimation->SetPosition(30, ((_pDownloadingDataPopup->GetHeight() - _pAnimation->GetHeight()) / 2) - 12);

    // Add an Animation to the Form
    _pDownloadingDataPopup->AddControl(*_pAnimation);

    _pNoImageThumb = AnimationUtils::GetBitmapN(L"/Res/no_image.png", 100, 100);

    SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
	pCategoryList->AddCustomItemEventListener(*this);
	pCategoryList->AddSlidableListEventListener(*this);

	this->AddOrientationEventListener(*this);

//    _pTimer = new Timer();
//    _pTimer->Construct(*this);
//    _pTimer->Start(500);

    return r;
}

void CategoryForm::SynchronizeUi()
{
	SlidableList* pList;
	String name;
	Mart* pMart = ServiceManager::getInstance()->getMart();

	AppAssert(pMart);

	//this->SetTitleText(pMart->GetDisplayName());

	pList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
	pList->RemoveAllItems();

	if (_pCurrentParent)
	{
		this->SetTitleText(_pCurrentParent->getDisplayName());
		SetSoftkeyEnabled(SOFTKEY_1, true);
	}
	else
	{
		this->SetTitleText(pMart->GetDisplayName());
		SetSoftkeyEnabled(SOFTKEY_1, false);
	}

    SetSoftkeyEnabled(SOFTKEY_0, !ServiceManager::getInstance()->getCart()->IsEmpty());

//	if (_pCurrentParent)
//	{
//		en = _pCurrentParent->getSubObjects()->GetEnumeratorN();
//	}
//	else
//	{
//		en = ServiceManager::getInstance()->getCategories()->GetEnumeratorN();
//	}
//	while (en->MoveNext() == E_SUCCESS)
//	{
//		pMartObject = static_cast <MartObject *>(en->GetCurrent());
//
//		if (pMartObject->getType() == MART_OBJECT_CATEGORY)
//			AddCategoryItem(*pList, *static_cast<Category*>(pMartObject));
//		else
//			AddProductItem(*pList, *static_cast<Product*>(pMartObject));
//	}

	Draw();
	Show();
}

void CategoryForm::OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, Osp::Ui::ItemStatus status)
{
	if (status == ITEM_SELECTED)
	{
		ArrayList* pSearchList;
		if (_pCurrentParent)
		{
			pSearchList = _pCurrentParent->getSubObjects();
		}
		else
		{
			pSearchList = ServiceManager::getInstance()->getCategories();
		}

		AppAssert(pSearchList);

		Object* obj = pSearchList->GetAt(index);
		MartObject* pMartObject = static_cast<MartObject *>(obj);
		//Category* pCategory = static_cast <Category*>(obj);
		if (pMartObject)
		{
			if (pMartObject->getType() == MART_OBJECT_CATEGORY)
			{
				_pCurrentParent = static_cast<Category*>(pMartObject);

				if (!_pCurrentParent->getProductsLoaded())
				{
					ShowDownloadingDataPopup();
					sendProductListRequest(_pCurrentParent->getObjectId());
					_pCurrentParent->setProductsLoaded(true);
				}

				SynchronizeUi();
				Draw();
				Show();
			}
			else if (pMartObject->getType() == MART_OBJECT_PRODUCT)
			{
				Product* pProduct = static_cast<Product*>(pMartObject);
				ServiceManager::getInstance()->setSelectedProduct(pProduct);

				ShowForm(SHOW_PRODUCT_DETAILS_FORM);
			}
		}
	}
}


void CategoryForm::OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, int  elementId, Osp::Ui::ItemStatus status)
{

}

void CategoryForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_GO_BACK)
	{
		if (_pCurrentParent)
		{
			_pCurrentParent = static_cast<Category*>(_pCurrentParent->getParent());
			SynchronizeUi();
			Draw();
			Show();
		}
	}
	else if (actionId == ID_VIEW_CART)
	{
		ShowForm(SHOW_CART_CONTENT_FORM);
	}
}

void CategoryForm::OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response)
{
	AppAssert(ServiceManager::getInstance()->getCategories());

	if (response.getResponseType() == MSR_PRODUCT_LISTING)
	{
		HideDownloadingDataPopup();

		Category* pCategory = null;
		ArrayList* products = static_cast<ArrayList*> (response.getResponseData());
		bool listChanged = false;

		AppAssert(products);

		for (int i = 0; i < products->GetCount(); i++)
		{
			Product* pProduct = static_cast<Product*> (products->GetAt(i));
			String categoryId = pProduct->getCategoryId();

			//normally, all products in the returned list are in the same category
			//if the category was found by a previous search, reuse it
			if (pCategory == null || pCategory->getObjectId() != categoryId)
			{
				MartObject* pMartObject = ServiceManager::getInstance()->findMartObjectById(categoryId, null, true);
				if (pMartObject && pMartObject->getType() == MART_OBJECT_CATEGORY)
					pCategory = static_cast<Category*>(pMartObject);
			}

			if (pCategory)
			{
				ArrayList* productsInCategory = pCategory->getSubObjects();
				bool exists = false;

				for (int j = 0; !exists && j < productsInCategory->GetCount(); j++)
				{
					MartObject* pMartObject = static_cast<MartObject*>(productsInCategory->GetAt(j));
					if (pMartObject->getType() == MART_OBJECT_PRODUCT && pMartObject->getObjectId() == pProduct->getObjectId())
						exists = true;
				}

				if (!exists)
				{
					productsInCategory->Add(*pProduct);
					listChanged = true;

					//sendProductThumbRequest(pProduct->getThumbId());
				}
			}
			else
			{
				AppLog("An abnormal case was found: a product must have a valid category id");
			}
		}

		if (listChanged)
		{
			SynchronizeUi();
			Draw();
			Show();
		}
	}
	else if (response.getResponseType() == MSR_PRODUCT_THUMB)
	{
		ProductThumb* pThumb = static_cast<ProductThumb*>(response.getResponseData());
		AppAssert(pThumb);

		//AppLog("Thumb downloaded: %S", pThumb->getImageId().GetPointer());
		Bitmap* pBitmap = pThumb->getThumb();
		//pBitmap->Construct(pThumb->getThumb(), pThumb->getThumb()->)
		ApplyProductImage(pThumb->getImageId(), pBitmap, null);

		SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
//		for (int i = pCategoryList->GetTopDrawnItemIndex(); i <= pCategoryList->GetBottomDrawnItemIndex(); i++)
//		{
//			MartObjectCustomListItem* pItem = static_cast<MartObjectCustomListItem*>(pCategoryList->GetLoadedItemAt(i));
//
//		}

		pCategoryList->UnloadAllItems();
		pCategoryList->Draw();
		pCategoryList->Show();
	}

	delete &response;

	//HideDownloadingDataPopup();
}

void CategoryForm::OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r)
{
	//HideDownloadingDataPopup();
}

CustomListItem* CategoryForm::CreateCategoryItemN(Category &category)
{
	String name = category.getDisplayName();

	//uncoment the following code to enable showing product count in every categories
	//name.Append("(");
	//name.Append(pTemp->getProductCount());
	//name.Append(")");

	MartObjectCustomListItem* pItem = new MartObjectCustomListItem();
	pItem->Construct(90);
    pItem->SetItemFormat(*_pCategoryFormat);
    pItem->SetElement(ID_FORMAT_CATEGORY_NAME, name);
    pItem->setMartObject(&category);

    //pItem->SetElement(ID_FORMAT_CATEGORY_IMAGE, null, null);
    //pItem->SetElement(ID_FORMAT_CUSTOM, *(static_cast<ICustomListElement *>(__pListElement)));

	return pItem;
}

CustomListItem* CategoryForm::CreateProductItemN(Product &product)
{
	Mart* pMart = ServiceManager::getInstance()->getMart();
	String sprice;

	AppAssert(pMart);

	sprice.Format(20, pMart->getPriceFormat().GetPointer(), product.getPrice());

	MartObjectCustomListItem* pItem = new MartObjectCustomListItem();
	pItem->Construct(110);
    pItem->SetItemFormat(*_pProductFormat);

    Bitmap* pThumb = new Bitmap();
	if (product.getThumb() != null)
    {
		pThumb->Construct(*(product.getThumb()), Rectangle(0, 0, product.getThumb()->GetWidth(), product.getThumb()->GetHeight()));
    }
    else
    {
		pThumb->Construct(*(_pNoImageThumb), Rectangle(0, 0, _pNoImageThumb->GetWidth(), _pNoImageThumb->GetHeight()));
    }

	// product.getReviewScore() is based on 100
	int rate = Osp::Base::Utility::Math::Round(product.getReviewScore());

	Canvas* pRateCanvas = new Canvas();
	pRateCanvas->Construct(Rectangle(0, 0, 100, 24));

	Color background(0xFF, 0xFF, 0xFF, 0x30);

	pRateCanvas->FillRoundRectangle(background, pRateCanvas->GetBounds(), Dimension(5, 5));
	RatingPainter::Paint(*pRateCanvas, rate, 10);

	Bitmap* pRateBitmap = new Bitmap();
	pRateBitmap->Construct(*pRateCanvas, pRateCanvas->GetBounds());

	pItem->SetElement(ID_FORMAT_PRODUCT_IMAGE, *pThumb, pThumb);
	pItem->SetElement(ID_FORMAT_PRODUCT_NAME, product.getDisplayName());
    pItem->SetElement(ID_FORMAT_PRODUCT_PRICE, sprice);
    pItem->SetElement(ID_FORMAT_PRODUCT_RATE, *pRateBitmap, null);
    pItem->setMartObject(&product);

    //AppLog("new product item created");
    return pItem;
}

void CategoryForm::ShowDownloadingDataPopup()
{
	_pAnimation->Play();
	_pDownloadingDataPopup->SetShowState(true);
	_pDownloadingDataPopup->Show();
}

void CategoryForm::HideDownloadingDataPopup()
{
	if (_pDownloadingDataPopup->IsVisible())
	{
		_pDownloadingDataPopup->SetShowState(false);
		Draw();
		Show();
	}
}

void CategoryForm:: ApplyProductImage(String imageId, Bitmap* pThumb, ArrayList* pList)
{
	if (pList == null)
	{
		pList = ServiceManager::getInstance()->getCategories();
	}
	AppAssert(pList);
	int count = pList->GetCount();

	for (int i = 0; i < count; i++)
	{
		MartObject* pMartObject = static_cast<MartObject*>(pList->GetAt(i));
		if (pMartObject->getType() == MART_OBJECT_CATEGORY)
		{
			Category* pCategory = static_cast<Category*>(pMartObject);
			ApplyProductImage(imageId, pThumb, pCategory->getSubObjects());
		}
		else if (pMartObject->getType() == MART_OBJECT_PRODUCT)
		{
			Product* pProduct = static_cast<Product*>(pMartObject);
			if (pProduct->getThumb() == null && pProduct->getThumbId() == imageId)
			{
				Bitmap* pNewThumb = new Bitmap;
				pNewThumb->Construct(*pThumb, Rectangle(0, 0, pThumb->GetWidth(), pThumb->GetHeight()));
				pProduct->setThumb(pNewThumb);
			}
		}
	}
}

void CategoryForm::OnListPropertyRequested (const Control &source)
{
	SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
	int count;

	if (_pCurrentParent)
	{
		count = _pCurrentParent->getSubObjects()->GetCount();
	}
	else
	{
		count = ServiceManager::getInstance()->getCategories()->GetCount();
	}

	pCategoryList->SetItemCountAndHeight(count, count * 110);
}

void CategoryForm::OnLoadToBottomRequested (const Control &source, int index, int numItems)
{
	SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
	ArrayList* pItemList;
	CustomListItem* pItem;

	if (_pCurrentParent)
		pItemList = _pCurrentParent->getSubObjects();
	else
		pItemList = ServiceManager::getInstance()->getCategories();

	for(int i = index; i < index + numItems; i++)
	{
		MartObject* pMartObject = static_cast<MartObject*>(pItemList->GetAt(i));

		AppAssert(pMartObject);

		if (pMartObject->getType() == MART_OBJECT_PRODUCT)
		{
			Product* pProduct = static_cast<Product*>(pMartObject);

			if (!pProduct->getThumbRequested())
			{
				sendProductThumbRequest(pProduct->getThumbId());
				pProduct->setThumbRequested(true);
			}

			pItem = CreateProductItemN(*pProduct);
		}
		else if (pMartObject->getType() == MART_OBJECT_CATEGORY)
		{
			Category* pCategory = static_cast<Category*>(pMartObject);

			pItem = CreateCategoryItemN(*pCategory);
		}

		pCategoryList->LoadItemToBottom(*pItem, 100);
	}
}

void CategoryForm::OnLoadToTopRequested (const Control &source, int index, int numItems)
{
	SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
	ArrayList* pItemList;
	CustomListItem* pItem;
	if (_pCurrentParent)
		pItemList = _pCurrentParent->getSubObjects();
	else
		pItemList = ServiceManager::getInstance()->getCategories();

	for(int i = index; i > index - numItems; i--)
	{
		MartObject* pMartObject = static_cast<MartObject*>(pItemList->GetAt(i));

		if (pMartObject->getType() == MART_OBJECT_PRODUCT)
		{
			Product* pProduct = static_cast<Product*>(pMartObject);

			if (!pProduct->getThumbRequested())
			{
				sendProductThumbRequest(pProduct->getThumbId());
				pProduct->setThumbRequested(true);
			}

			pItem = CreateProductItemN(*pProduct);
		}
		else if (pMartObject->getType() == MART_OBJECT_CATEGORY)
		{
			Category* pCategory = static_cast<Category*>(pMartObject);

			pItem = CreateCategoryItemN(*pCategory);
		}

		pCategoryList->LoadItemToTop(*pItem, 100);
	}
}

void CategoryForm::OnUnloadItemRequested (const Control &source, int index)
{
	/*
	SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
//	AppLog("pItemList->Count: %i", pItemList->GetCount());
//	AppLog("index: %i", index);

	const MartObjectCustomListItem* pItem  = static_cast<const MartObjectCustomListItem*>(pCategoryList->GetLoadedItemAt(index));

	if (pItem && pItem->getMartObject()->getType() == MART_OBJECT_PRODUCT)
	{
		Product* pProduct = static_cast<Product*>(pItem->getMartObject());
		Bitmap* pThumb = pProduct->getThumb();
		if (pThumb != null)
		{
			pProduct->setThumb(null);
			pProduct->setThumbRequested(false);

			delete pThumb;
			AppLog("Thumb released: %S", pProduct->getThumbId().GetPointer());
		}
	}
	*/
}

void CategoryForm::OnOrientationChanged(const Control& source, OrientationStatus orientationStatus)
{
	//AppLog("orientation changed");

	delete _pCategoryFormat;
	delete _pProductFormat;

	if (orientationStatus == ORIENTATION_STATUS_PORTRAIT || orientationStatus == ORIENTATION_STATUS_PORTRAIT_REVERSE)
	{
		_pCategoryFormat = new CustomListItemFormat;
		_pCategoryFormat->Construct();
		_pCategoryFormat->AddElement(ID_FORMAT_CATEGORY_NAME, Osp::Graphics::Rectangle(30, 25, 420, 65), 34, Color::COLOR_WHITE, Color::COLOR_WHITE);

		_pProductFormat = new CustomListItemFormat;
		_pProductFormat->Construct();
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_IMAGE, Osp::Graphics::Rectangle(5, 5, 100, 100));
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_NAME, Osp::Graphics::Rectangle(120, 15, 360, 75), 26, Color::COLOR_WHITE, Color::COLOR_WHITE);
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_PRICE, Osp::Graphics::Rectangle(300, 80, 175, 30), 26, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_RATE, Osp::Graphics::Rectangle(120, 80, 100, 20), 24, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
	}
	else if (orientationStatus == ORIENTATION_STATUS_LANDSCAPE || orientationStatus == ORIENTATION_STATUS_LANDSCAPE_REVERSE)
	{
		_pCategoryFormat = new CustomListItemFormat;
		_pCategoryFormat->Construct();
		_pCategoryFormat->AddElement(ID_FORMAT_CATEGORY_NAME, Osp::Graphics::Rectangle(30, 25, 740, 65), 34, Color::COLOR_WHITE, Color::COLOR_WHITE);

		_pProductFormat = new CustomListItemFormat;
		_pProductFormat->Construct();
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_IMAGE, Osp::Graphics::Rectangle(5, 5, 100, 100));
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_NAME, Osp::Graphics::Rectangle(120, 15, 670, 75), 26, Color::COLOR_WHITE, Color::COLOR_WHITE);
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_PRICE, Osp::Graphics::Rectangle(620, 80, 175, 30), 26, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
		_pProductFormat->AddElement(ID_FORMAT_PRODUCT_RATE, Osp::Graphics::Rectangle(120, 80, 100, 20), 24, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
	}

	SynchronizeUi();
}
