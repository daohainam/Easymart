/*
 * MartConnectForm.cpp
 *
 *  Created on: Jul 31, 2010
 *      Author: Dao Hai Nam
 */

#include "MartConnectForm.h"

MartConnectForm::MartConnectForm() {
	// TODO Auto-generated constructor stub

}

MartConnectForm::~MartConnectForm() {
	// TODO Auto-generated destructor stub
}

bool MartConnectForm::Initialize()
{
	//MartServiceChannel::Initialize();
	AppLog("Construct IDF_CONNECT_FORM");
	this->Construct(L"IDF_CONNECT_FORM");

    return true;
}


result MartConnectForm::OnInitializing(void)
{
	AppLog("Init MartConnectForm");

	result r = EasyMartBaseForm::OnInitializing();

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_CONNECT);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	_pConnectingPopup = new Popup();
    _pConnectingPopup->Construct("IDP_CONNECTING_POPUP");

	_pAnimation = AnimationUtils::CreateWaitingAnimationN(30, ((_pConnectingPopup->GetHeight() - 32) / 2) - 12);

    // Add an Animation to the Form
    _pConnectingPopup->AddControl(*_pAnimation);

    LoadBackground();

    return r;
}

void MartConnectForm::SynchronizeUi()
{
	Mart* pMart = ServiceManager::getInstance()->getMart();

	AppAssert(pMart);

	//this->SetTitleText(pMart->GetDisplayName());

	Label* pMartNameLabel = static_cast <Label *>(GetControl("IDC_MART_NAME"));
	pMartNameLabel->SetText(pMart->GetDisplayName());

	Label* pHostAddressLabel = static_cast <Label *>(GetControl("IDC_HOST_ADDRESS"));
	pHostAddressLabel->SetText(pMart->GetHostAddress());

	Label* pDescriptionLabel = static_cast <Label *>(GetControl("IDC_MART_DESCRIPTION"));
	pDescriptionLabel->SetText(pMart->GetDescription());

	Draw();
	Show();
}

void MartConnectForm::OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response)
{
	HideConnectingPopup();

	if (response.getResponseType() == MSR_SERVICE_NOT_FOUND)
	{
		ShowErrorPopup(L"Service not found");
	}
	else if (response.getResponseType() == MSR_ERROR_RESPONSE)
	{
		ShowErrorPopup(L"Service error");
	}
	else if (response.getResponseType() == MSR_CATEGORY_LISTING)
	{
		ArrayList* pCategories = static_cast<ArrayList *>(response.getResponseData());
		AppAssert(pCategories);

		ServiceManager::getInstance()->setCategoryList(pCategories);
		ShowForm(SHOW_CATEGORY_FORM);
	}

	delete &response;
}

void MartConnectForm::OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r)
{
	HttpServiceChannel::OnTransactionAborted(httpSession, httpTransaction, r);
	HideConnectingPopup();

	AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
	String sMessage;
	resources->GetString("IDS_MART_NOT_AVAILABLE", sMessage);
	ShowErrorPopup(sMessage);
}

void MartConnectForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_CONNECT)
	{
		setSession(null);

		ShowConnectingPopup();
	    if (sendCategoryRequest() != E_SUCCESS)
	    {
	    	HideConnectingPopup();
	    }
	}
	else
		if (actionId == ID_GO_BACK)
		{
			ShowForm(SHOW_MART_SELECTION_FORM);
		}
}

void MartConnectForm::OnPopupClosed ()
{
	Draw();
	Show();
}
