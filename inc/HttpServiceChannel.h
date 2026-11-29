/*
 * HttpServiceChannel.h
 *
 *  Created on: Jul 22, 2010
 *      Author: Dao Hai Nam
 */

#ifndef HTTPSERVICECHANNEL_H_
#define HTTPSERVICECHANNEL_H_

#include <FBase.h>
#include <FNet.h>
#include "Cache.h"

using namespace Osp::Base;
using namespace Osp::Base::Collection;
using namespace Osp::Base::Runtime;
using namespace Osp::Base::Utility;
using namespace Osp::Net::Http;

class HttpServiceChannel : public IHttpTransactionEventListener {
private:
	String _hostAddress;
	Cache* _pCache;
	HttpSession* _pSession;
	Queue _taskQueue;
	Mutex _queueLock;

	result TrySendNextQueuedRequest();
public:
	HttpServiceChannel(void){
		_pCache = null;
		_pSession = null;

		_queueLock.Create();
		_taskQueue.Construct(30);
	}

	~HttpServiceChannel(void) {
		_taskQueue.RemoveAll(true);
	}

	void Initialize(String hostAddress, Cache* pCache, HttpSession* pSession);
	result SendRequest(String request, NetHttpMethod method);

	virtual void OnTransactionReadyToRead(HttpSession& httpSession, HttpTransaction& httpTransaction, int availableBodyLen);
	virtual void OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r);
	virtual void OnTransactionReadyToWrite(HttpSession& httpSession, HttpTransaction& httpTransaction, int recommendedChunkSize);
	virtual void OnTransactionHeaderCompleted(HttpSession& httpSession, HttpTransaction& httpTransaction, int headerLen, bool rs);
	virtual void OnTransactionCompleted(HttpSession& httpSession, HttpTransaction& httpTransaction);
	virtual void OnTransactionCertVerificationRequiredN(HttpSession& httpSession, HttpTransaction& httpTransaction, String* pCert);

    HttpSession *getSession() const
    {
        return _pSession;
    }

    void setSession(HttpSession *_pSession)
    {
        this->_pSession = _pSession;
    }

    String encodeString(String is);

};

#endif /* HTTPSERVICECHANNEL_H_ */
