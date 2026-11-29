/*
 * HttpServiceChannelTask.h
 *
 *  Created on: Aug 5, 2010
 *      Author: Dao Hai Nam
 */

#ifndef HTTPSERVICECHANNELTASK_H_
#define HTTPSERVICECHANNELTASK_H_

#include <FBase.h>
#include <FNet.h>

using namespace Osp::Base;
using namespace Osp::Net::Http;

class HttpServiceChannelTask: public Object {
	String _request;
	NetHttpMethod _method;

public:
	void Construct(const String &request, const NetHttpMethod &method)
	{
		this->_request = request;
		this->_method = method;
	}

    NetHttpMethod getMethod() const
    {
        return _method;
    }

    String getRequest() const
    {
        return _request;
    }

    void setMethod(NetHttpMethod method)
    {
        this->_method = method;
    }

    void setRequest(String request)
    {
        this->_request = request;
    }

};

#endif /* HTTPSERVICECHANNELTASK_H_ */
