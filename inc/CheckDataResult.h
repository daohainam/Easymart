/*
 * CheckDataResult.h
 *
 *  Created on: Oct 25, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CHECKDATARESULT_H_
#define CHECKDATARESULT_H_

#include <FApp.h>
#include <FBase.h>

using namespace Osp::App;
using namespace Osp::Base;

enum CheckDataResults
{
	CHECK_DATA_UNCHECK,
	CHECK_DATA_UNKNOWN_ERROR,
	CHECK_DATA_NO_ERROR,
	CHECK_DATA_INVALID_RESPONSE,
	CHECK_DATA_AUTHENTICATION_FAILED,
	CHECK_DATA_INVALID_SHIPPING_METHOD,
	CHECK_DATA_INVALID_SHIPPING_DATA,
	CHECK_DATA_INVALID_PAYMENT_METHOD,
	CHECK_DATA_INVALID_PAYMENT_DATA,
	CHECK_DATA_SITE_TEMPORARILY_DOWN,
	CHECK_DATA_CHECK_OUT_NOT_ALLOWED
};

class CheckDataResult: public Object {
	CheckDataResults _result;
	String _checkInfo;
public:
	CheckDataResult();
	virtual ~CheckDataResult();
    void setResult(CheckDataResults _result)
    {
        this->_result = _result;
    }

    void Construct(CheckDataResults result, String checkInfo) {
		_result = result;
		_checkInfo = checkInfo;
	}

    String getCheckInfo() const
    {
        return _checkInfo;
    }

    CheckDataResults getResult() const
    {
        return _result;
    }

    static String getCheckDataResultText(CheckDataResults result);
};

#endif /* CHECKDATARESULT_H_ */
