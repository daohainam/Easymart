/*
 * ShippingMethodForm.h
 *
 *  Created on: Oct 5, 2010
 *      Author: Dao Hai Nam
 */

#ifndef SHIPPINGMETHODFORM_H_
#define SHIPPINGMETHODFORM_H_

#include <FUi.h>
#include "Mart.h"
#include "AppRequests.h"
#include "ShippingMethod.h"
#include "ServiceManager.h"
#include "EasyMartBaseForm.h"

using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class ShippingForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	AppRequests
{
public:
	static const int ID_GO_BACK = 101;
	static const int ID_ACCEPT = 102;

	ShippingForm();
	virtual ~ShippingForm();

	bool Initialize()
	{
		AppLog("Construct IDF_SHIPPING_FORM");
		this->Construct(L"IDF_SHIPPING_FORM");

		return true;
	}

	virtual result OnInitializing(void);
	virtual result SynchronizeUi();
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);
};

#endif /* SHIPPINGMETHODFORM_H_ */
