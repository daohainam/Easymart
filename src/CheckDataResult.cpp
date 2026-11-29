/*
 * CheckDataResult.cpp
 *
 *  Created on: Oct 25, 2010
 *      Author: Dao Hai Nam
 */

#include "CheckDataResult.h"

CheckDataResult::CheckDataResult() {
	// TODO Auto-generated constructor stub

}

CheckDataResult::~CheckDataResult() {
	// TODO Auto-generated destructor stub
}

String CheckDataResult::getCheckDataResultText(CheckDataResults result)
{
	AppResource* resources = Osp::App::Application::GetInstance()->GetAppResource();
	String sMessage;

	switch (result)
	{
	case CHECK_DATA_AUTHENTICATION_FAILED:
		resources->GetString("IDS_CHECK_DATA_AUTHENTICATION_FAILED", sMessage);
	case CHECK_DATA_INVALID_PAYMENT_DATA:
		resources->GetString("IDS_CHECK_DATA_INVALID_PAYMENT_DATA", sMessage);
	case CHECK_DATA_INVALID_PAYMENT_METHOD:
		resources->GetString("IDS_CHECK_DATA_INVALID_PAYMENT_METHOD", sMessage);
	case CHECK_DATA_INVALID_RESPONSE:
		resources->GetString("IDS_CHECK_DATA_INVALID_RESPONSE", sMessage);
	case CHECK_DATA_INVALID_SHIPPING_DATA:
		resources->GetString("IDS_CHECK_DATA_INVALID_SHIPPING_DATA", sMessage);
	case CHECK_DATA_INVALID_SHIPPING_METHOD:
		resources->GetString("IDS_CHECK_DATA_INVALID_SHIPPING_METHOD", sMessage);
	case CHECK_DATA_NO_ERROR:
		resources->GetString("IDS_CHECK_DATA_NO_ERROR", sMessage);
	case CHECK_DATA_UNCHECK:
		resources->GetString("IDS_CHECK_DATA_UNCHECK", sMessage);
	case CHECK_DATA_SITE_TEMPORARILY_DOWN:
		resources->GetString("IDS_CHECK_DATA_SITE_TEMPORARILY_DOWN", sMessage);
	case CHECK_DATA_CHECK_OUT_NOT_ALLOWED:
		resources->GetString("IDS_CHECK_DATA_CHECK_OUT_NOT_ALLOWED", sMessage);
	default:
		resources->GetString("IDS_UNKNOWN_ERROR", sMessage);
	}

	return sMessage;
}
