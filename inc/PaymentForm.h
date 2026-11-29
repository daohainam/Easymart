/*
 * PaymentForm.h
 *
 *  Created on: Oct 5, 2010
 *      Author: Dao Hai Nam
 */

#ifndef PAYMENTFORM_H_
#define PAYMENTFORM_H_

#include <FUi.h>
#include "Mart.h"
#include "AppRequests.h"
#include "PaymentMethod.h"
#include "ServiceManager.h"
#include "EasyMartBaseForm.h"

using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class PaymentForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	AppRequests
{
	void UpdatePaymentDataVisibility();
public:
	static const int ID_GO_BACK = 101;
	static const int ID_ACCEPT = 102;

	PaymentForm();
	virtual ~PaymentForm();

	bool Initialize()
	{
		AppLog("Construct IDF_PAYMENT_FORM");
		this->Construct(L"IDF_PAYMENT_FORM");

		return true;
	}

	virtual result OnInitializing(void);
	virtual result SynchronizeUi();
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);
};

#endif /* PAYMENTFORM_H_ */
