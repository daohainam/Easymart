/*
 * AuthenticationDataForm.cpp
 *
 *  Created on: Oct 17, 2010
 *      Author: Dao Hai Nam
 */

#include "AuthenticationDataForm.h"

AuthenticationDataForm::AuthenticationDataForm() {
	// TODO Auto-generated constructor stub

}

AuthenticationDataForm::~AuthenticationDataForm() {
	// TODO Auto-generated destructor stub
}

result AuthenticationDataForm::OnInitializing(void)
{
	AppLog("Init AuthenticationDataForm");

	result r = EasyMartBaseForm::OnInitializing();

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_ACCEPT);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	return r;
}

result AuthenticationDataForm::SynchronizeUi()
{
	EditField* txtUserName = static_cast<EditField*>(GetControl(L"IDC_USER_NAME"));
	EditField* txtPassword = static_cast<EditField*>(GetControl(L"IDC_PASSWORD"));

	CheckoutData* pCheckoutData = ServiceManager::getInstance()->getCheckoutData();

	txtUserName->SetText(pCheckoutData->getUser());
	txtPassword->SetText(pCheckoutData->getPassword());

	return E_SUCCESS;
}

void AuthenticationDataForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_GO_BACK)
	{
		ShowForm(GO_BACK);
	}
	else if (actionId == ID_ACCEPT)
	{
		EditField* txtUserName = static_cast<EditField*>(GetControl(L"IDC_USER_NAME"));
		EditField* txtPassword = static_cast<EditField*>(GetControl(L"IDC_PASSWORD"));

		CheckoutData* pCheckoutData = ServiceManager::getInstance()->getCheckoutData();

		pCheckoutData->setUser(txtUserName->GetText());
		pCheckoutData->setPassword(txtPassword->GetText());

		ShowForm(GO_BACK);
	}
}
