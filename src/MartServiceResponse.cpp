/*
 * MartServiceResponse.cpp
 *
 *  Created on: Jul 27, 2010
 *      Author: Dao Hai Nam
 */

#include "MartServiceResponse.h"

MartServiceResponse::MartServiceResponse() {
	_responseData = null;
}

MartServiceResponse::~MartServiceResponse() {
	if (_responseData != null)
		delete _responseData;
}
