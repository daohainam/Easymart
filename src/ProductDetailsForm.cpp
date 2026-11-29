/*
 * ProductDetailsForm.cpp
 *
 *  Created on: Aug 7, 2010
 *      Author: Dao Hai Nam
 */

#include "ProductDetailsForm.h"

ProductDetailsForm::ProductDetailsForm() {
	_pPreparedDrawString = null;
}

ProductDetailsForm::~ProductDetailsForm() {
}

void ProductDetailsForm::SynchronizeUi()
{
	Mart* pMart = ServiceManager::getInstance()->getMart();
	Product* pProduct = ServiceManager::getInstance()->getSelectedProduct();
	AppAssert(pProduct);

	AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
	String sComments;
	resources->GetString("IDS_COMMENT_COUNT", sComments);

	ScrollPanel* pPanel = static_cast<ScrollPanel*>(GetControl("IDC_PRODUCT_DETAIL_PANEL"));

	Label* pProductImage = static_cast<Label*>(pPanel->GetControl("IDPC_PRODUCT_IMAGE"));
	pProductImage->SetBackgroundBitmap(*(pProduct->getThumb()));

	Label* pProductNameLabel = static_cast<Label*>(pPanel->GetControl("IDPC_PRODUCT_NAME_LABEL"));
	pProductNameLabel->SetText(pProduct->getDisplayName());

	String sprice;
	sprice.Format(20, pMart->getPriceFormat().GetPointer(), pProduct->getPrice());
	Label* pProductPriceLabel = static_cast<Label*>(pPanel->GetControl("IDPC_PRICE_LABEL"));
	pProductPriceLabel->SetText(sprice);

	String parsedDesc = HtmlUtils::html2PlainText(pProduct->getDescription());
    _pDescription->SetText(parsedDesc);

    String commentCount;
    commentCount.Append(pProduct->getReviewCount());
    commentCount.Append(sComments);
	Label* pCommentCountLabel = static_cast<Label*>(pPanel->GetControl("IDPC_COMMENT_COUNT_LABEL"));
    pCommentCountLabel->SetText(commentCount);

    //AppLog("HEIGHT: %i", _pDescription->GetPosition().y + _pDescription->GetHeight() + 10);
    //_pAddCart->SetPosition((pPanel->GetWidth() - _pAddCart->GetWidth()) / 2, _pDescription->GetPosition().y + _pDescription->GetHeight() + 10);

    //_pDescription->SetSize(_pDescription->getExtent());

    SetSoftkeyEnabled(SOFTKEY_0, !ServiceManager::getInstance()->getCart()->IsEmpty());

    pPanel->ScrollToTop();
    //pPanel->D
    DrawChildControls();
	Draw();
	Show();
}

//result ProductDetailsForm::OnDraw()
//{
//
//	return E_SUCCESS;
//}

result ProductDetailsForm::OnInitializing(void)
{
	AppLog("Init ProductDetailsForm");

	result r = EasyMartBaseForm::OnInitializing();

	Color background(0xFF, 0xFF, 0xFF, 0x30);

	ScrollPanel* pPanel = static_cast<ScrollPanel*>(GetControl("IDC_PRODUCT_DETAIL_PANEL"));

//	_pProductImage = new Label;
//	_pProductImage->Construct(Osp::Graphics::Rectangle(20, 20, 100, 100), L"");
//	_pProductImage->AddTouchEventListener(*this);
//	pPanel->AddControl(*_pProductImage);

	//_pProductImage = static_cast<Label*>(pPanel->GetControl("IDPC_PRODUCT_IMAGE"));

//	_pProductNameLabel = new Label;
//	_pProductNameLabel->Construct(Osp::Graphics::Rectangle(140, 20, 320, 140), L"");
//	_pProductNameLabel->SetTextConfig(30, LABEL_TEXT_STYLE_BOLD);
//	_pProductNameLabel->SetTextVerticalAlignment(ALIGNMENT_TOP);
//	_pProductNameLabel->SetTextHorizontalAlignment(ALIGNMENT_LEFT);
//	pPanel->AddControl(*_pProductNameLabel);

	//_pProductNameLabel = static_cast<Label*>(pPanel->GetControl("IDPC_PRODUCT_NAME_LABEL"));

	//_pCommentCountLabel = static_cast<Label*>(pPanel->GetControl("IDPC_COMMENT_COUNT_LABEL"));

	_pRating = new Rating;
	_pRating->Construct(Osp::Graphics::Rectangle(20, 130, 100, 30), GROUP_STYLE_NONE);
	_pRating->setMaxScore(10);
	_pRating->SetBackgroundColor(background);
	pPanel->AddControl(*_pRating);

	_pAddCart = static_cast<Button*>(pPanel->GetControl("IDPC_ADD_TO_CART_BUTTON"));
	_pAddCart->SetActionId(ID_ADD_TO_CART);
	_pAddCart->AddActionEventListener(*this);
	//pPanel->AddControl(*_pAddCart);

	_pDescription = new HtmlPanel;

	Font* pFont = new Font;
	pFont->Construct(FONT_STYLE_PLAIN, 28);
	_pDescription->Construct(Rectangle(5, 300, 470, 300), GROUP_STYLE_NONE, pFont);
	_pDescription->SetBackgroundColor(Color(0, 0, 0, 0));
	pPanel->AddControl(*_pDescription);

    SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_VIEW_CART);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	AddOrientationEventListener(*this);

	return r;
}

void ProductDetailsForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_GO_BACK)
	{
		ShowForm(SHOW_CATEGORY_FORM_WITHOUT_SYNC);
	}
	else if (actionId == ID_VIEW_CART)
	{
		ShowForm(SHOW_CART_CONTENT_FORM);
	}
	else if (actionId == ID_ADD_TO_CART)
	{
		Product* pProduct = ServiceManager::getInstance()->getSelectedProduct();
		AppAssert(pProduct);

		AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
		String sProductAdded;

		resources->GetString("IDS_PRODUCT_ADDED", sProductAdded);

		ServiceManager* sm = ServiceManager::getInstance();
		Cart *pCart = sm->getCart();
		pCart->Add(pProduct, 1);

	    SetSoftkeyEnabled(SOFTKEY_0, !ServiceManager::getInstance()->getCart()->IsEmpty());

	    ShowMessagePopup(sProductAdded);
//	    MessageBox messageBox;
//	    messageBox.Construct(L"Shopping cart", L"Product added", MSGBOX_STYLE_NONE, 1000);
//
//	    // Call ShowAndWait - draw, show itself and process events
//	    int modalResult = 0;
//	    messageBox.ShowAndWait(modalResult);
	}
}

void ProductDetailsForm::OnTouchPressed (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo)
{
//	if (&source == _pProductImage)
//	{
//		AppLog("Image touched");
//	}
}

void ProductDetailsForm::OnOrientationChanged (const Osp::Ui::Control &source, Osp::Ui::OrientationStatus orientationStatus)
{
	if (orientationStatus == ORIENTATION_STATUS_LANDSCAPE || orientationStatus == ORIENTATION_STATUS_LANDSCAPE_REVERSE)
	{
		_pDescription->SetSize(790, 300);
	}
	else if (orientationStatus == ORIENTATION_STATUS_PORTRAIT || orientationStatus == ORIENTATION_STATUS_PORTRAIT_REVERSE)
	{
		_pDescription->SetSize(470, 300);
	}

	SynchronizeUi();
}
