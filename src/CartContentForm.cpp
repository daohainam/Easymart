/*
 * CartContentForm.cpp
 *
 *  Created on: Sep 21, 2010
 *      Author: Dao Hai Nam
 */

#include "CartContentForm.h"

CartContentForm::CartContentForm() {
	this->_pNoImageThumb = null;
}

CartContentForm::~CartContentForm() {
	// TODO Auto-generated destructor stub
}

result CartContentForm::OnInitializing(void)
{
	AppLog("Init CartContentForm");

	result r = EasyMartBaseForm::OnInitializing();

	_pNoImageThumb = AnimationUtils::GetBitmapN(L"/Res/no_image.png", 100, 100);

	_pProductFormat = new CustomListItemFormat;
	_pProductFormat->Construct();
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_IMAGE, Osp::Graphics::Rectangle(5, 5, 100, 100));
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_NAME, Osp::Graphics::Rectangle(120, 15, 360, 75), 30, Color::COLOR_WHITE, Color::COLOR_WHITE);
	_pProductFormat->AddElement(ID_FORMAT_PRODUCT_PRICE, Osp::Graphics::Rectangle(120, 80, 300, 30), 24, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
	_pProductFormat->AddElement(ID_FORMAT_CART_ITEM_COUNT, Osp::Graphics::Rectangle(300, 80, 60, 30), 24, Color::COLOR_YELLOW, Color::COLOR_YELLOW);

	CustomList* pList = static_cast<CustomList *>(GetControl(L"IDC_SELECTED_ITEM_LIST"));
	pList->SetTextOfEmptyList(L"Your cart is empty");
	pList->AddCustomItemEventListener(*this);

	_pUpdateQuantityPopup = new Popup;
	_pUpdateQuantityPopup->Construct(L"IDP_UPDATE_QUANTITY_POPUP");

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_CHECK_OUT);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	return r;
}

result CartContentForm::SynchronizeUi()
{
	CustomList* pList = static_cast<CustomList *>(GetControl(L"IDC_SELECTED_ITEM_LIST"));
	Cart* pCart = ServiceManager::getInstance()->getCart();

	pList->RemoveAllItems();
	IList* pItems = pCart->getCartItemsN();

	for (int i = pItems->GetCount() - 1; i >= 0; i--)
	{
		CartItem* pCartItem = static_cast<CartItem*>(pItems->GetAt(i));
		CustomListItem* pCli = CreateProductItemN(*pCartItem);

		pList->AddItem(*pCli, 100);
	}
	delete pItems;

	Panel* pTotalPanel = static_cast<Panel*>(GetControl(L"IDC_TOTAL_PANEL"));
	Label* pLabel = static_cast<Label*>(pTotalPanel->GetControl(L"IDC_TOTAL"));
	Mart* pMart = ServiceManager::getInstance()->getMart();

	double total = pCart->GetTotalPrice();
	String stotal;
	stotal.Format(20, pMart->getPriceFormat().GetPointer(), total);
	//total.Append(pCart->GetTotalPrice());
	pLabel->SetText(stotal);

	SetSoftkeyEnabled(SOFTKEY_0, total > 0);

    return E_SUCCESS;
}

CustomListItem* CartContentForm::CreateProductItemN(CartItem &cartItem)
{
	Mart* pMart = ServiceManager::getInstance()->getMart();
	String sprice, scount;
	Product product;

	AppAssert(pMart);

	sprice.Format(20, pMart->getPriceFormat().GetPointer(), cartItem.getProduct()->getPrice());

	scount.Format(5, L" x %i", cartItem.getCount());

	MartObjectCustomListItem* pItem = new MartObjectCustomListItem();
	pItem->Construct(110);
    pItem->SetItemFormat(*_pProductFormat);

    Bitmap* pThumb = new Bitmap();
	if (cartItem.getProduct()->getThumb() != null)
    {
		pThumb->Construct(*(cartItem.getProduct()->getThumb()), Rectangle(0, 0, cartItem.getProduct()->getThumb()->GetWidth(), cartItem.getProduct()->getThumb()->GetHeight()));
    }
    else
    {
		pThumb->Construct(*(_pNoImageThumb), Rectangle(0, 0, _pNoImageThumb->GetWidth(), _pNoImageThumb->GetHeight()));
    }

	pItem->SetElement(ID_FORMAT_PRODUCT_IMAGE, *pThumb, pThumb);
    pItem->SetElement(ID_FORMAT_PRODUCT_NAME, cartItem.getProduct()->getDisplayName());
    pItem->SetElement(ID_FORMAT_PRODUCT_PRICE, sprice);
    pItem->SetElement(ID_FORMAT_CART_ITEM_COUNT, scount);
    pItem->setMartObject(cartItem.getProduct());

    return pItem;
}

void CartContentForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_GO_BACK)
	{
		ShowForm(GO_BACK);
	}
	else if (actionId == ID_CHECK_OUT)
	{
		ShowForm(SHOW_CHECKOUT_FORM);
	}
}

void CartContentForm::OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, Osp::Ui::ItemStatus status)
{
	if (status == ITEM_SELECTED)
	{
		CustomList* pList = static_cast<CustomList *>(GetControl(L"IDC_SELECTED_ITEM_LIST"));
		Cart* pCart = ServiceManager::getInstance()->getCart();

		AppAssert(pCart);

		const MartObjectCustomListItem* pListItem = static_cast<const MartObjectCustomListItem*>(pList->GetItemAt(index));
		String productId = pListItem->getMartObject()->getObjectId();
		CartItem* pCartItem = pCart->getCartItem(productId);
		//Category* pCategory = static_cast <Category*>(obj);
		if (pCartItem)
		{
//			_currentQuantity = pCartItem->getCount();
//			ShowUpdateQuantityPopup(*pCartItem);

			ServiceManager::getInstance()->setUpdatingCartItem(pCartItem);
			ShowForm(SHOW_UPDATE_CART_ITEM_QUANTITY_FORM);
		}
	}
}

void CartContentForm::OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, int  elementId, Osp::Ui::ItemStatus status)
{

}

void CartContentForm::ShowUpdateQuantityPopup(CartItem cartItem)
{
	Label* pProductName = static_cast<Label*>(_pUpdateQuantityPopup->GetControl(L"IDC_PRODUCT_NAME", true));
	pProductName->SetText(cartItem.getProduct()->getDisplayName());

//	Label* pProductImage = static_cast<Label*>(_pUpdateQuantityPopup->GetControl(L"IDC_PRODUCT_IMAGE", true));
//	if (cartItem.getProduct()->getThumb() && cartItem.getProduct()->getThumbRequested())
//	{
//		Bitmap* pBitmap = cartItem.getProduct()->getThumb();
//		//pProductImage->SetBackgroundBitmap(*pBitmap);
//	}

	String count;
	count.Format(3, L"%i", cartItem.getCount());
	EditField* pQuantityEdit = static_cast<EditField*>(_pUpdateQuantityPopup->GetControl(L"IDC_QUANTITY_EDIT", true));
	//pQuantityEdit->Construct(Rectangle(143, 6, 80, 139), EDIT_FIELD_STYLE_NORMAL, INPUT_STYLE_OVERLAY, false, 2);
	pQuantityEdit->SetInputModeCategory(EDIT_INPUTMODE_ALPHA, false);
	pQuantityEdit->SetInputModeCategory(EDIT_INPUTMODE_PREDICTIVE, false);
	pQuantityEdit->SetInputModeCategory(EDIT_INPUTMODE_SYMBOL, false);
	pQuantityEdit->SetInputModeCategory(EDIT_INPUTMODE_NUMERIC, true);
	pQuantityEdit->SetText(count);

	_pUpdateQuantityPopup->SetShowState(true);
	_pUpdateQuantityPopup->Show();
}
