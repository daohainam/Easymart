/*
 * ConfirmForm.cpp
 *
 *  Created on: Sep 28, 2010
 *      Author: Dao Hai Nam
 */

#include "ConfirmForm.h"

ConfirmForm::ConfirmForm() {
	// TODO Auto-generated constructor stub

}

ConfirmForm::~ConfirmForm() {
	// TODO Auto-generated destructor stub
}

void ConfirmForm::SynchronizeUi()
{
	Mart* pMart = ServiceManager::getInstance()->getMart();
	AppAssert(pMart);
	ConfirmationData* pConfirmationData = ServiceManager::getInstance()->getConfirmationData();
	AppAssert(pConfirmationData);

	Panel* pTitlePanel = static_cast<Panel*>(GetControl(L"IDC_TITLE_PANEL"));
	Label* pSupplierLabel = static_cast<Label*>(pTitlePanel->GetControl(L"IDC_SUPPLIER_NAME_LABEL"));
	pSupplierLabel->SetText(pMart->GetDisplayName());

	Label* pCustomerNameLabel = static_cast<Label*>(GetControl(L"IDC_CUSTOMER_NAME_LABEL"));
	Label* pTaxLabel = static_cast<Label*>(GetControl(L"IDC_TAX_LABEL", true));
	Label* pTotalLabel = static_cast<Label*>(GetControl(L"IDC_TOTAL_LABEL", true));
	Label* pShipToLabel = static_cast<Label*>(GetControl(L"IDC_SHIP_TO_LABEL", true));

	pCustomerNameLabel->SetText(pConfirmationData->getCustomer());

	String t;
	t.Format(20, pMart->getPriceFormat().GetPointer(), pConfirmationData->getTax());
	pTaxLabel->SetText(t);

	t.Format(20, pMart->getPriceFormat().GetPointer(), pConfirmationData->getTotal());
	pTotalLabel->SetText(t);

	t = pConfirmationData->getDeliveryName();
	if (t.GetLength() > 0)
		t.Append(L", ");
	t.Append(pConfirmationData->getDeliveryAddress());
	if (t.GetLength() > 0 && pConfirmationData->getDeliveryAddress().GetLength() > 0)
		t.Append(L", ");
	t.Append(pConfirmationData->getDeliveryCity());
	pShipToLabel->SetText(t);
}

result ConfirmForm::OnInitializing(void)
{
	AppLog("Init ConfirmForm");

	result r = EasyMartBaseForm::OnInitializing();

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_ACCEPT);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	_pSubmitPopup = new Popup();
	_pSubmitPopup->Construct("IDP_SUBMIT_ORDER_POPUP");

	_pOrderCreatedPopup = new Popup();
	_pOrderCreatedPopup->Construct(L"IDP_ORDER_CREATED_POPUP");
	Button* pContinueShopping = static_cast<Button*>(_pOrderCreatedPopup->GetControl(L"IDC_CONTINUE_SHOPPING_BUTTON"));
	pContinueShopping->SetActionId(ID_CONTINUE_SHOPPING);
	pContinueShopping->AddActionEventListener(*this);

    _pAnimation = AnimationUtils::CreateWaitingAnimationN();
    _pAnimation->SetPosition(30, ((_pSubmitPopup->GetHeight() - _pAnimation->GetHeight()) / 2) - 12);

    // Add an Animation to the Form
    _pSubmitPopup->AddControl(*_pAnimation);

    return r;
}

void ConfirmForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_GO_BACK)
	{
		ShowForm(GO_BACK);
	}
	else if (actionId == ID_ACCEPT)
	{
		_pAnimation->Play();
		_pSubmitPopup->SetShowState(true);
		_pSubmitPopup->Show();

		//ShowForm(SHOW_CATEGORY_FORM);

		sendCreateOrderRequest();
	}
	else if (actionId == ID_CONTINUE_SHOPPING)
	{
		_pOrderCreatedPopup->SetShowState(false);
	    ShowForm(SHOW_CATEGORY_FORM);
	}
}

void ConfirmForm::OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response)
{
	_pAnimation->Stop();
	_pSubmitPopup->SetShowState(false);

	if (response.getResponseType() == MSR_CREATE_ORDER_RESULT)
	{
		CheckDataResult* pCheckDataResult = static_cast<CheckDataResult*>(response.getResponseData());

	    if (pCheckDataResult->getResult() == CHECK_DATA_NO_ERROR)
		{
	    	ServiceManager* pServiceManager = ServiceManager::getInstance();
	    	pServiceManager->getCart()->Clear();

	    	ClearHistory();

			_pOrderCreatedPopup->SetShowState(true);
			_pOrderCreatedPopup->Show();

//		    MessageBox messageBox;
//		    messageBox.Construct(L"", L"Order created", MSGBOX_STYLE_NONE, 2000);

		    // Call ShowAndWait - draw, show itself and process events
//		    int modalResult = 0;
//		    messageBox.ShowAndWait(modalResult);

		}
		else
		{
		    ShowErrorPopup(CheckDataResult::getCheckDataResultText(pCheckDataResult->getResult()));
		}
	}
	else
	{
	    ShowErrorPopup(L"Unknown response");
	}

	Draw();
	Show();

	delete &response;
}

void ConfirmForm::OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r)
{
	HttpServiceChannel::OnTransactionAborted(httpSession, httpTransaction, r);

	AppAssert(_pSubmitPopup);
	if (_pSubmitPopup->IsVisible())
	{
		_pAnimation->Stop();
		_pSubmitPopup->SetShowState(false);
	}

	ShowErrorPopup(L"The selected mart is not available at this moment");
}
