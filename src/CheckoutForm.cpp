/*
 * CheckoutForm.cpp
 *
 *  Created on: Sep 28, 2010
 *      Author: Dao Hai Nam
 */

#include "CheckoutForm.h"

CheckoutForm::CheckoutForm() {
	// TODO Auto-generated constructor stub

}

CheckoutForm::~CheckoutForm() {
	// TODO Auto-generated destructor stub
}

void CheckoutForm::SynchronizeUi()
{
	Label* pLabel = static_cast<Label*>(GetControl(L"IDC_TOTAL", true));
	Cart* pCart = ServiceManager::getInstance()->getCart();
	Mart* pMart = ServiceManager::getInstance()->getMart();
	CheckoutData* pCheckoutData = ServiceManager::getInstance()->getCheckoutData();
	Button* pLoginButton = static_cast<Button *>(GetControl(L"IDC_LOGIN_BUTTON"));
	Button* pShippingButton = static_cast<Button *>(GetControl(L"IDC_SHIPPING_BUTTON"));

	AppAssert(pLabel);
	AppAssert(pCart);
	AppAssert(pMart);
	AppAssert(pCheckoutData);
	AppAssert(pLoginButton);
	AppAssert(pShippingButton);

	AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
	String sNotSelected;
	resources->GetString("IDS_NOT_SELECTED", sNotSelected);

	String total;
	total.Format(20, pMart->getPriceFormat().GetPointer(), pCart->GetTotalPrice());
	//total.Append(pCart->GetTotalPrice());
	pLabel->SetText(total);

	String label;
	if (pCheckoutData->getUser() != null && pCheckoutData->getUser() != L"")
	{
		resources->GetString("IDS_ACCOUNT2", label);
		label.Append(pCheckoutData->getUser());
	}
	else
	{
		resources->GetString("IDS_ACCOUNT", label);
	}
	pLoginButton->SetText(label);

	ShippingMethod* pShippingMethod = pCheckoutData->getShippingMethod();

	resources->GetString("IDS_SHIPPING2", label);

	if (pShippingMethod != null)
	{
		label.Append(pShippingMethod->getName());
	}
	else
	{
		label.Append(sNotSelected);
	}

	if (ServiceManager::getInstance()->getCheckoutData()->getShippingAddress() != L"")
	{
		label.Append(L"\n");
		label.Append(pCheckoutData->getShippingAddress());
	}

	pShippingButton->SetText(label);

	//------------------------------
	PaymentMethod* pPaymentMethod = pCheckoutData->getPaymentMethod();
	Button* pPaymentButton = static_cast<Button *>(GetControl(L"IDC_PAYMENT_BUTTON"));

	resources->GetString("IDS_PAYMENT2", label);
	if (pPaymentMethod != null)
	{
		label.Append(pPaymentMethod->getName());
	}
	else
	{
		label.Append(sNotSelected);
	}
	pPaymentButton->SetText(label);

	EditArea* pCommentsEdit = static_cast<EditArea*>(GetControl(L"IDC_COMMENTS_EDIT"));
	pCommentsEdit->SetText(pCheckoutData->getComments());

	//AppLog("finish CheckoutForm::SynchronizeUi()");
}

result CheckoutForm::OnInitializing(void)
{
	AppLog("Init CheckoutForm");

	result r = EasyMartBaseForm::OnInitializing();

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_CONFIRM);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	Button *pButton;

	pButton = static_cast<Button*>(GetControl(L"IDC_LOGIN_BUTTON"));
	pButton->SetActionId(ID_LOGIN);
	pButton->AddActionEventListener(*this);

	pButton = static_cast<Button*>(GetControl(L"IDC_PAYMENT_BUTTON"));
	pButton->SetActionId(ID_PAYMENT);
	pButton->AddActionEventListener(*this);

	pButton = static_cast<Button*>(GetControl(L"IDC_SHIPPING_BUTTON"));
	pButton->SetActionId(ID_SHIPPING);
	pButton->AddActionEventListener(*this);

	//EditArea* pCommentsEdit = static_cast<EditArea*>(GetControl(L"IDC_COMMENTS_EDIT"));
	//pCommentsEdit->AddTextEventListener(*this);

	_pSubmitPopup = new Popup();
	_pSubmitPopup->Construct("IDP_CHECKING_DATA_POPUP");

//	Button* pCloseButton = static_cast<Button*>(_pErrorPopup->GetControl(L"IDC_CLOSE_BUTTON"));
//	pCloseButton->SetActionId(ID_CLOSE_ERROR_POPUP);
//	pCloseButton->AddActionEventListener(*this);

    _pAnimation = AnimationUtils::CreateWaitingAnimationN();
    _pAnimation->SetPosition(30, ((_pSubmitPopup->GetHeight() - _pAnimation->GetHeight()) / 2) - 12);

    // Add an Animation to the Form
    _pSubmitPopup->AddControl(*_pAnimation);

	return r;
}

void CheckoutForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	CheckoutData* pCheckoutData = ServiceManager::getInstance()->getCheckoutData();
	EditArea* pComments = static_cast<EditArea*>(GetControl(L"IDC_COMMENTS_EDIT"));
	String comments = pComments->GetText();
	pCheckoutData->setComments(comments);

	if (actionId == ID_GO_BACK)
	{
		ShowForm(GO_BACK);
	}
	else if (actionId == ID_CONFIRM)
	{
		AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
		String sMessage;

	    if (pCheckoutData->getUser() == null || pCheckoutData->getUser() == L"")
	    {
			resources->GetString("IDS_ERROR_ACCOUNT_REQUIRED", sMessage);
	    	ShowErrorPopup(sMessage);
	    }
	    else if (pCheckoutData->getShippingMethod() == null)
	    {
			resources->GetString("IDS_ERROR_SHIPPING_REQUIRED", sMessage);
	    	ShowErrorPopup(sMessage);
	    }
	    else if (pCheckoutData->getPaymentMethod() == null)
	    {
			resources->GetString("IDS_ERROR_PAYMENT_REQUIRED", sMessage);
	    	ShowErrorPopup(sMessage);
	    }
	    else
	    {
	    	result r = sendCheckDataRequest();
	    	if (r == E_SUCCESS)
	    	{
				_pAnimation->Play();
				_pSubmitPopup->SetShowState(true);
				_pSubmitPopup->Show();
	    	}
	    	else
	    	{
	    		ShowErrorPopup(GetErrorMessage(r));
	    	}
	    }
	}
	else if (actionId == ID_LOGIN)
	{
		ShowForm(SHOW_LOGIN_FORM);
	}
	else if (actionId == ID_PAYMENT)
	{
		ShowForm(SHOW_PAYMENT_METHOD_FORM);
	}
	else if (actionId == ID_SHIPPING)
	{
		ShowForm(SHOW_SHIPPING_METHOD_FORM);
	}
//	else if (actionId == ID_CLOSE_ERROR_POPUP)
//	{
//
//		if (_pErrorPopup->GetShowState())
//		{
//			_pErrorPopup->SetShowState(false);
//			Draw();
//			Show();
//		}
//	}
}

void CheckoutForm::OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response)
{
	AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
	String sMessage;

	if (_pSubmitPopup->IsVisible())
	{
		_pAnimation->Stop();
		_pSubmitPopup->SetShowState(false);
	}

	if (response.getResponseType() == MSR_SERVICE_NOT_FOUND)
	{
		resources->GetString("IDS_ERROR_SERVICE_NOT_FOUND", sMessage);
		ShowErrorPopup(sMessage);
	}
	else if (response.getResponseType() == MSR_ERROR_RESPONSE)
	{
		resources->GetString("IDS_ERROR_SERVICE", sMessage);
		ShowErrorPopup(sMessage);
	}
	else if (response.getResponseType() == MSR_CHECK_DATA_RESULT)
	{
		CheckDataResult* pCheckoutDataResult = static_cast<CheckDataResult*>(response.getResponseData());

		switch (pCheckoutDataResult->getResult())
		{
			case CHECK_DATA_NO_ERROR:
				ShowForm(SHOW_CONFIRM_FORM);
				break;
			case CHECK_DATA_AUTHENTICATION_FAILED:
				resources->GetString("IDS_ERROR_AUTHENTICATION_FAILED", sMessage);
				ShowErrorPopup(sMessage);
			    break;
			case CHECK_DATA_INVALID_PAYMENT_METHOD:
				resources->GetString("IDS_ERROR_INVALID_PAYMENT_METHOD", sMessage);
				ShowErrorPopup(sMessage);
				break;
			case CHECK_DATA_INVALID_PAYMENT_DATA:
				resources->GetString("IDS_ERROR_INVALID_PAYMENT_DATA", sMessage);
				ShowErrorPopup(sMessage);
			    break;
			case CHECK_DATA_INVALID_SHIPPING_METHOD:
				resources->GetString("IDS_ERROR_INVALID_SHIPPING_METHOD", sMessage);
				ShowErrorPopup(sMessage);
			    break;
			case CHECK_DATA_INVALID_SHIPPING_DATA:
				resources->GetString("IDS_ERROR_INVALID_SHIPPING_DATA", sMessage);
				ShowErrorPopup(sMessage);
			    break;
			default:
				resources->GetString("IDS_ERROR_RETURN", sMessage);
				ShowErrorPopup(sMessage);
			    break;
		}
	}

	delete response.getResponseData();
	response.setResponseData(null);
	delete &response;

	Draw();
	Show();
}

void CheckoutForm::OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r)
{
	HttpServiceChannel::OnTransactionAborted(httpSession, httpTransaction, r);

	AppAssert(_pSubmitPopup);
	if (_pSubmitPopup->IsVisible())
	{
		_pAnimation->Stop();
		_pSubmitPopup->SetShowState(false);
	}

	AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
	String sMessage;
	resources->GetString("IDS_MART_NOT_AVAILABLE", sMessage);
	ShowErrorPopup(sMessage);
}

void CheckoutForm::OnTextValueChangeCanceled (const Osp::Ui::Control &source)
{
//	EditArea* pCommentsEdit = static_cast<EditArea*>(GetControl(L"IDC_COMMENTS_EDIT"));
//	String s = pCommentsEdit->GetText();

}

void CheckoutForm::OnTextValueChanged (const Osp::Ui::Control &source)
{

}

void CheckoutForm::OnPopupClosed ()
{
	Draw();
	Show();
}
