/*
 * ShippingMethodForm.cpp
 *
 *  Created on: Oct 5, 2010
 *      Author: Dao Hai Nam
 */

#include "ShippingForm.h"

ShippingForm::ShippingForm() {
	// TODO Auto-generated constructor stub

}

ShippingForm::~ShippingForm() {
	// TODO Auto-generated destructor stub
}

result ShippingForm::OnInitializing(void) {
	AppLog("Init ShippingForm");

	result r = EasyMartBaseForm::OnInitializing();

	RadioGroup *pGroup = new RadioGroup();
	pGroup->Construct();

	CheckButton* cb;

	cb = static_cast<CheckButton *> (GetControl(L"IDC_FLAT_RATE_SHIPPING"));
	cb->SetText(ShippingMethod::FLAT_RATE.getName());

	cb = static_cast<CheckButton *> (GetControl(L"IDC_TABLE_RATE_SHIPPING"));
	cb->SetText(ShippingMethod::TABLE_RATE.getName());
//pGroup->Add(*cb);

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_ACCEPT);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	return r;
}

result ShippingForm::SynchronizeUi() {
	CheckButton* cbFlatRateShipping = static_cast<CheckButton *> (GetControl(L"IDC_FLAT_RATE_SHIPPING"));
	CheckButton* cbTableRateShipping = static_cast<CheckButton *> (GetControl(L"IDC_TABLE_RATE_SHIPPING"));

	if (ServiceManager::getInstance()->getCheckoutData()->getShippingMethod() == null)
	{
		cbFlatRateShipping->SetSelected(false);
	}
	else if (ServiceManager::getInstance()->getCheckoutData()->getShippingMethod()->getId() == ShippingMethod::FLAT_RATE.getId())
	{
		cbFlatRateShipping->SetSelected(true);
	}
	else if (ServiceManager::getInstance()->getCheckoutData()->getShippingMethod()->getId() == ShippingMethod::TABLE_RATE.getId())
	{
		cbTableRateShipping->SetSelected(true);
	}

	return E_SUCCESS;
}

void ShippingForm::OnActionPerformed(const Osp::Ui::Control& source,
		int actionId) {
	if (actionId == ID_GO_BACK) {
		ShowForm(GO_BACK);
	} else if (actionId == ID_ACCEPT) {
		CheckButton* cbFlatRateShipping = static_cast<CheckButton *> (GetControl(L"IDC_FLAT_RATE_SHIPPING"));
		CheckButton* cbTableRateShipping = static_cast<CheckButton *> (GetControl(L"IDC_TABLE_RATE_SHIPPING"));
				//EditArea* txtShippingAddress = static_cast<EditArea *>(GetControl(L"IDC_SHIPPING_ADDRESS"));

		if (cbFlatRateShipping->IsSelected())
		{
			 ServiceManager::getInstance()->getCheckoutData()->setShippingMethod(&ShippingMethod::FLAT_RATE);
		}
		else if (cbTableRateShipping->IsSelected())
		{
			 ServiceManager::getInstance()->getCheckoutData()->setShippingMethod(&ShippingMethod::TABLE_RATE);
		}
		else
		{
			 ServiceManager::getInstance()->getCheckoutData()->setShippingMethod(null);
		}
		//ServiceManager::getInstance()->getCheckoutData()->setShippingAddress(txtShippingAddress->GetText());

		ShowForm(GO_BACK);
	}
							}
