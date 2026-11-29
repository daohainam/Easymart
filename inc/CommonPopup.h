/*
 * CommonPopup.h
 *
 *  Created on: Nov 6, 2010
 *      Author: Dao Hai Nam
 */

#ifndef COMMONPOPUP_H_
#define COMMONPOPUP_H_

#include <FBase.h>
#include <FUi.h>

using namespace Osp::Base;
using namespace Osp::Base::Runtime;
using namespace Osp::Ui::Controls;

class CommonPopup:
	public ITimerEventListener
	{
		Popup * _pPopup;

		void _ShowPopup(const String &popupName, const String &message, int timeout)
		{
			AppAssert(!_pPopup);
			if (!_pPopup)
			{
				_pPopup = new Popup();
				_pPopup->Construct(popupName);
				_pPopup->SetShowState(false);

				Label* pErrorMessage = static_cast<Label*>(_pPopup->GetControl("IDC_MESSAGE_LABEL"));
				pErrorMessage->SetText(message);
				_pPopup->SetShowState(true);
				_pPopup->Show();

				Timer* t = new Timer();
				t->Construct(*this);
				t->Start(timeout);
			}
		}
public:
	//const static int ERROR = 1;

	CommonPopup();
	virtual ~CommonPopup();

	virtual void OnTimerExpired (Timer &timer);
	virtual void OnPopupClosed ();

	void ShowErrorPopup(const String &message, int timeout = 1000)
	{
		_ShowPopup(L"IDP_ERROR_POPUP", message, timeout);
	}

	void ShowMessagePopup(const String &message, int timeout = 1000)
	{
		_ShowPopup(L"IDP_MESSAGE_POPUP", message, timeout);
	}

};

#endif /* COMMONPOPUP_H_ */
