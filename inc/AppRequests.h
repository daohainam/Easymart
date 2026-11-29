/*
 * AppRequests.h
 *
 *  Created on: Jul 26, 2010
 *      Author: Dao Hai Nam
 */

#ifndef APPREQUESTS_H_
#define APPREQUESTS_H_

#include <FBase.h>
#include <FApp.h>
#include "Mart.h"

class AppRequests {
public:
	const static long GO_BACK = 200;
	const static long SHOW_CONNECT_FORM = 201;
	const static long SHOW_CATEGORY_FORM = 202;
	const static long SHOW_PRODUCT_DETAILS_FORM = 203;
	const static long SHOW_MART_SELECTION_FORM = 204;
	const static long SHOW_CATEGORY_FORM_WITHOUT_SYNC = 205;
	const static long SHOW_CART_CONTENT_FORM = 206;
	const static long SHOW_CHECKOUT_FORM = 207;
	const static long SHOW_CONFIRM_FORM = 208;
	const static long SHOW_PAYMENT_METHOD_FORM = 209;
	const static long SHOW_SHIPPING_METHOD_FORM = 210;
	const static long SHOW_LOGIN_FORM = 211;
	const static long SHOW_UPDATE_CART_ITEM_QUANTITY_FORM = 212;

	const static long CLEAR_HISTORY = 300;

	result SendAppRequest(RequestId requestId, const Osp::Base::Collection::IList *pArgs);
	result ShowForm(long formCommandId);
	result ClearHistory()
	{
		return ShowForm(CLEAR_HISTORY);
	}
};

#endif /* APPREQUESTS_H_ */
