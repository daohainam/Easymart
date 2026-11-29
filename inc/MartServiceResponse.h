/*
 * MartServiceResponse.h
 *
 *  Created on: Jul 27, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTSERVICERESPONSE_H_
#define MARTSERVICERESPONSE_H_

#include <FBase.h>

using namespace Osp::Base;

enum MartServiceResponses {
	MSR_ERROR_RESPONSE,
	MSR_SERVICE_NOT_FOUND,
	MSR_CATEGORY_LISTING,
	MSR_PRODUCT_LISTING,
	MSR_PRODUCT_THUMB,
	MSR_SERVICE_INFO,
	MSR_CHECK_DATA_RESULT,
	MSR_SUBMIT_ORDER_RESULT,
	MSR_CREATE_ORDER_RESULT
};

class MartServiceResponse {
	MartServiceResponses _responseType;
	String _responseVersion;
	Object* _responseData;

public:
	MartServiceResponse();
	virtual ~MartServiceResponse();

	result Construct(MartServiceResponses responseType, String responseVersion, Object* responseData) {
		_responseType = responseType;
		_responseVersion = responseVersion;
		_responseData = responseData;

		return E_SUCCESS;
	}

    Object* getResponseData() const
    {
        return _responseData;
    }

    MartServiceResponses getResponseType() const
    {
        return _responseType;
    }

    String getResponseVersion() const
    {
        return _responseVersion;
    }

    void setResponseData(Object* _responseData)
    {
        this->_responseData = _responseData;
    }

    void setResponseType(MartServiceResponses _responseType)
    {
        this->_responseType = _responseType;
    }

    void setResponseVersion(String _responseVersion)
    {
        this->_responseVersion = _responseVersion;
    }

};

#endif /* MARTSERVICERESPONSE_H_ */
