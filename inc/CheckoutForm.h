/*
 * CheckoutForm.h
 *
 *  Created on: Sep 28, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CHECKOUTFORM_H_
#define CHECKOUTFORM_H_

#include <FApp.h>
#include <FBase.h>
#include <FUi.h>

#include "EasyMartBaseForm.h"
#include "AppRequests.h"
#include "Cart.h"
#include "ServiceManager.h"
#include "MartServiceChannel.h"
#include "AnimationUtils.h"
#include "CommonPopup.h"

using namespace Osp::App;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class CheckoutForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	public MartServiceChannel,
	public AppRequests,
	public CommonPopup,
	public ITextEventListener
	{

	Popup * _pSubmitPopup;
	Animation* _pAnimation;
public:
	static const int ID_GO_BACK = 101;
	static const int ID_CONFIRM = 102;
	static const int ID_LOGIN = 103;
	static const int ID_SHIPPING = 104;
	static const int ID_PAYMENT = 105;
	static const int ID_CLOSE_ERROR_POPUP = 106;

	CheckoutForm();
	virtual ~CheckoutForm();

	bool Initialize()
	{
		AppLog("Construct IDF_CHECKOUT_FORM");
		this->Construct(L"IDF_CHECKOUT_FORM");

		return true;
	}

	void SynchronizeUi();
	virtual result OnInitializing(void);
	void OnActionPerformed(const Control& source, int actionId);

	virtual void OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response);
	virtual void OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r);
	virtual void  OnTextValueChangeCanceled (const Osp::Ui::Control &source);
	virtual void  OnTextValueChanged (const Osp::Ui::Control &source);

	virtual void OnPopupClosed ();
};

#endif /* CHECKOUTFORM_H_ */
