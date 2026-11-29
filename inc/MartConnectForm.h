/*
 * MartConnectForm.h
 *
 *  Created on: Jul 31, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTCONNECTFORM_H_
#define MARTCONNECTFORM_H_

#include <FApp.h>
#include <FUi.h>
#include <FMedia.h>
#include <FGraphics.h>
#include "EasyMartBaseForm.h"
#include "MartServiceChannel.h"
#include "AppRequests.h"
#include "AnimationUtils.h"
#include "CommonPopup.h"

using namespace Osp::App;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;
using namespace Osp::Graphics;
using namespace Osp::Media;

class MartConnectForm:
	public EasyMartBaseForm,
	public Osp::Ui::IActionEventListener,
	public MartServiceChannel,
	CommonPopup,
	AppRequests
	{
		Popup * _pConnectingPopup;
	Animation* _pAnimation;

public:
	static const int ID_CONNECT = 101;
	static const int ID_GO_BACK = 102;

	MartConnectForm();
	virtual ~MartConnectForm();

	bool Initialize();
	void SynchronizeUi();

	void ShowConnectingPopup()
	{
		_pAnimation->Play();
		_pConnectingPopup->SetShowState(true);
		_pConnectingPopup->Show();
	}

	void HideConnectingPopup()
	{
		if (_pConnectingPopup->IsVisible())
		{
			_pConnectingPopup->SetShowState(false);
			Draw();
			Show();
		}
	}
	virtual result OnInitializing(void);
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);
	virtual void OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response);
	virtual void OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r);
	virtual void OnPopupClosed();
};

#endif /* MARTCONNECTFORM_H_ */
