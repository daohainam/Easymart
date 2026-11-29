/*
 * ConfirmForm.h
 *
 *  Created on: Sep 28, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CONFIRMFORM_H_
#define CONFIRMFORM_H_

#include <FBase.h>
#include <FUi.h>
#include "EasyMartBaseForm.h"
#include "AppRequests.h"
#include "AnimationUtils.h"
#include "MartServiceChannel.h"
#include "CommonPopup.h"

using namespace Osp::Ui;
using namespace Osp::Ui::Controls;
using namespace Osp::Base::Runtime;

class ConfirmForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	public MartServiceChannel,
	public CommonPopup,
	public AppRequests {

	Popup * _pSubmitPopup;
	Popup * _pOrderCreatedPopup;
	Animation* _pAnimation;
public:
	static const int ID_GO_BACK = 101;
	static const int ID_ACCEPT = 102;
	static const int ID_CONTINUE_SHOPPING = 103;

	ConfirmForm();
	virtual ~ConfirmForm();

	bool Initialize()
	{
		AppLog("Construct IDF_CONFIRM_FORM");
		this->Construct(L"IDF_CONFIRM_FORM");

		return true;
	}

	void SynchronizeUi();
	virtual result OnInitializing(void);
	void OnActionPerformed(const Control& source, int actionId);

	virtual void OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response);
	virtual void OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r);
};

#endif /* CONFIRMFORM_H_ */
