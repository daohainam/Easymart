/*
 * PaymentForm.cpp
 *
 *  Created on: Oct 5, 2010
 *      Author: Dao Hai Nam
 */

#include "PaymentForm.h"

PaymentForm::PaymentForm() {
	// TODO Auto-generated constructor stub

}

PaymentForm::~PaymentForm() {
	// TODO Auto-generated destructor stub
}

result PaymentForm::OnInitializing(void)
{
	AppLog("Init PaymentForm");

	result r = EasyMartBaseForm::OnInitializing();

	CheckButton* cb;

	cb = static_cast<CheckButton *>(GetControl(L"IDC_COD"));
	cb->SetText(PaymentMethod::COLLECT_ON_DELIVERY.getName());
	cb->AddActionEventListener(*this);

	cb = static_cast<CheckButton *>(GetControl(L"IDC_CREDIT_CARD"));
	cb->SetText(PaymentMethod::CREDIT_CARD.getName());
	cb->AddActionEventListener(*this);
	cb->SetEnabled(false);

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_ACCEPT);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	return r;
}

result PaymentForm::SynchronizeUi()
{
	CheckButton* cbCod = static_cast<CheckButton *>(GetControl(L"IDC_COD"));
	CheckButton* cbCreditCard = static_cast<CheckButton *>(GetControl(L"IDC_CREDIT_CARD"));

	if (ServiceManager::getInstance()->getCheckoutData()->getPaymentMethod() == null)
	{
		cbCod->SetSelected(false);
	}
	else if (ServiceManager::getInstance()->getCheckoutData()->getPaymentMethod()->getId() == PaymentMethod::COLLECT_ON_DELIVERY.getId())
	{
		cbCod->SetSelected(true);

		Label* lbPaymentPrompt = static_cast<Label *>(GetControl(L"IDC_PAYMENT_DATA_PROMPT"));
		EditField* txtPaymentData = static_cast<EditField *>(GetControl(L"IDC_PAYMENT_DATA"));

		lbPaymentPrompt->SetShowState(false);
		txtPaymentData->SetShowState(false);
	}
	else if (ServiceManager::getInstance()->getCheckoutData()->getPaymentMethod()->getId() == PaymentMethod::CREDIT_CARD.getId())
	{
		Label* lbPaymentPrompt = static_cast<Label *>(GetControl(L"IDC_PAYMENT_DATA_PROMPT"));
		EditField* txtPaymentData = static_cast<EditField *>(GetControl(L"IDC_PAYMENT_DATA"));

		txtPaymentData->SetText(ServiceManager::getInstance()->getCheckoutData()->getBankAccount());

		lbPaymentPrompt->SetShowState(true);
		txtPaymentData->SetShowState(true);

		cbCreditCard->SetSelected(true);
	}

	return E_SUCCESS;
}

void PaymentForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	CheckButton* cbCod = static_cast<CheckButton *>(GetControl(L"IDC_COD"));
	CheckButton* cbCreditCard = static_cast<CheckButton *>(GetControl(L"IDC_CREDIT_CARD"));

	if (actionId == ID_GO_BACK)
	{
		ShowForm(GO_BACK);
	}
	else if (actionId == ID_ACCEPT)
	{
		if (cbCod->IsSelected())
		{
			 ServiceManager::getInstance()->getCheckoutData()->setPaymentMethod(&PaymentMethod::COLLECT_ON_DELIVERY);
		}
		else if (cbCreditCard->IsSelected())
		{
			EditField* txtPaymentData = static_cast<EditField *>(GetControl(L"IDC_PAYMENT_DATA"));

			ServiceManager::getInstance()->getCheckoutData()->setPaymentMethod(&PaymentMethod::CREDIT_CARD);
			ServiceManager::getInstance()->getCheckoutData()->setBankAccount(txtPaymentData->GetText());
		}
		else
		{
			 ServiceManager::getInstance()->getCheckoutData()->setPaymentMethod(null);
		}


		ShowForm(GO_BACK);
	}
	else
	{
		if (&source == cbCreditCard)
		{
			Label* lbPaymentPrompt = static_cast<Label *>(GetControl(L"IDC_PAYMENT_DATA_PROMPT"));
			EditField* txtPaymentData = static_cast<EditField *>(GetControl(L"IDC_PAYMENT_DATA"));

			lbPaymentPrompt->SetShowState(true);
			txtPaymentData->SetShowState(true);

			Draw();
			Show();
		}
		else if (&source == cbCod)
		{
			Label* lbPaymentPrompt = static_cast<Label *>(GetControl(L"IDC_PAYMENT_DATA_PROMPT"));
			EditField* txtPaymentData = static_cast<EditField *>(GetControl(L"IDC_PAYMENT_DATA"));

			lbPaymentPrompt->SetShowState(false);
			txtPaymentData->SetShowState(false);

			Draw();
			Show();
		}
	}
}
