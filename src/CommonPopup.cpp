/*
 * CommonPopup.cpp
 *
 *  Created on: Nov 6, 2010
 *      Author: Dao Hai Nam
 */

#include "CommonPopup.h"

CommonPopup::CommonPopup() {
	// TODO Auto-generated constructor stub
	_pPopup = null;
}

CommonPopup::~CommonPopup() {
	// TODO Auto-generated destructor stub
}

void CommonPopup::OnTimerExpired(Timer &timer)
{
	delete &timer;

	if (_pPopup && _pPopup->GetShowState())
	{
		_pPopup->SetShowState(false);
		OnPopupClosed();

		delete _pPopup;
		_pPopup = null;
	}
}

void CommonPopup::OnPopupClosed ()
{

}
