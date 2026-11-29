/*
 * AuthenticationDataForm.h
 *
 *  Created on: Oct 17, 2010
 *      Author: Dao Hai Nam
 */

#ifndef AUTHENTICATIONDATAFORM_H_
#define AUTHENTICATIONDATAFORM_H_

#include <FUi.h>
#include "EasyMartBaseForm.h"
#include "Mart.h"
#include "AppRequests.h"
#include "PaymentMethod.h"
#include "ServiceManager.h"

using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class AuthenticationDataForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	AppRequests
{
public:
	static const int ID_GO_BACK = 101;
	static const int ID_ACCEPT = 102;

	AuthenticationDataForm();
	virtual ~AuthenticationDataForm();

	bool Initialize()
	{
		AppLog("Construct IDF_LOGIN_FORM");
		this->Construct(L"IDF_LOGIN_FORM");

		return true;
	}

	virtual result OnInitializing(void);
	virtual result SynchronizeUi();
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);
};

#endif /* AUTHENTICATIONDATAFORM_H_ */
