/*
 * AppRequests.cpp
 *
 *  Created on: Jul 26, 2010
 *      Author: Dao Hai Nam
 */

#include "AppRequests.h"

using namespace Osp::App;
using namespace Osp::Base;
using namespace Osp::Base::Collection;

result AppRequests::SendAppRequest(RequestId requestId, const Osp::Base::Collection::IList *pArgs)
{
	Application *pApp = Application::GetInstance();
	pApp->SendUserEvent(requestId, pArgs);

	return E_SUCCESS;
}

result AppRequests::ShowForm(long formCommandId)
{
	result r = E_SUCCESS;
	ArrayList * list = new ArrayList;
	if(list)
	{
		r = list->Construct();
		if(IsFailed(r)) return E_INVALID_STATE;

		return SendAppRequest(formCommandId, list);
	} else {
		return E_INVALID_STATE;
	}
}

