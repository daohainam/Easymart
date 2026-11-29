/*
 * HttpServiceChannel.cpp
 *
 *  Created on: Jul 22, 2010
 *      Author: Dao Hai Nam
 */

#include "HttpServiceChannel.h"
#include "HttpServiceChannelTask.h"
#include "ServiceManager.h"

void HttpServiceChannel::Initialize(String hostAddress, Cache* pCache, HttpSession* pSession) {
	_hostAddress = hostAddress;
	_pCache = pCache;
	_pSession = pSession;
}

result HttpServiceChannel::TrySendNextQueuedRequest()
{
	HttpSession* pSession;
	result r = E_FAILURE;
	if (_pSession == null)
		pSession = ServiceManager::getInstance()->getHttpSession();
	else
		pSession = _pSession;

	_queueLock.Acquire();
	if (pSession->GetActiveTransactionCount() == 0)
	{
		Object* pObj = _taskQueue.Dequeue();
		if (pObj)
		{

			HttpServiceChannelTask* pTask = static_cast<HttpServiceChannelTask *>(pObj);
			String uri = pTask->getRequest();
			//HttpHeader* pHeader= null;
			HttpTransaction* pHttpTransaction = null;

			//ServiceManager::getInstance()->getHttpSession()->CloseAllTransactions();

			// Open a new Http Transaction within the HttpSession
			pHttpTransaction = pSession->OpenTransactionN();

			AppAssert(pHttpTransaction);

			// Add Listener
			// OnTransactionCompleted() will be called when response is arrived
			pHttpTransaction->AddHttpTransactionListener(*this);

			// Get Http Request
			HttpRequest* pHttpRequest = pHttpTransaction->GetRequest();

			// Set HTTP Method
			pHttpRequest->SetMethod(pTask->getMethod());

			// Set Uri
			pHttpRequest->SetUri(uri);

			// Fill HTTP Header
			//pHeader = pHttpRequest->GetHeader();
			//pHeader->AddField(L"Accept", L"image/gif");

			r = pHttpTransaction->Submit();
		}
		else
			r = E_SUCCESS;
	}
	_queueLock.Release();

	return r;
}

result HttpServiceChannel::SendRequest(String request, NetHttpMethod method)
{
	Uri uri;
	//AppLog("request: %S", request.GetPointer());
	result r = uri.SetUri(request);

	String encodedUri = uri.GetEncodedString();
	encodedUri.Replace(L"+", L"%2B");

	if (r == E_SUCCESS)
	{
		_queueLock.Acquire();
		HttpServiceChannelTask* pTask = new HttpServiceChannelTask;
		pTask->Construct(encodedUri, method);
		_taskQueue.Enqueue(*pTask);
		_queueLock.Release();

		//AppLog("%S", encodedUri.GetPointer());

		TrySendNextQueuedRequest();
	}
	else
	{
		AppLog("%s", GetErrorMessage(r));
	}

	return r;
}

void HttpServiceChannel::OnTransactionReadyToRead(HttpSession& httpSession, HttpTransaction& httpTransaction, int availableBodyLen)
{
	//AppLog("####### OnTransactionReadyToRead! #######");
}

void HttpServiceChannel::OnTransactionCompleted(HttpSession& httpSession, HttpTransaction& httpTransaction)
{
	//AppLog("####### OnTransactionCompleted! #######");

	delete &httpTransaction;
	TrySendNextQueuedRequest();
}

void HttpServiceChannel::OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r)
{
	//AppLog("####### OnTransactionAborted! (%s)#######", GetErrorMessage(r));

	delete &httpTransaction;
	TrySendNextQueuedRequest();
}

void HttpServiceChannel::OnTransactionReadyToWrite(HttpSession& httpSession, HttpTransaction& httpTransaction, int recommendedChunkSize)
{
	//AppLog("####### OnTransactionReadyToWrite! #######");
}

void HttpServiceChannel::OnTransactionHeaderCompleted(HttpSession& httpSession, HttpTransaction& httpTransaction, int headerLen, bool rs)
{
	//AppLog("####### OnTransactionHeaderCompleted! #######");
}

void HttpServiceChannel::OnTransactionCertVerificationRequiredN(HttpSession& httpSession, HttpTransaction& httpTransaction, String* pCert)
{
	AppLog("####### OnTransactionCertVerificationRequiredN! #######");
}

String HttpServiceChannel::encodeString(String is)
{
    String replaces[] = {L"%21", L"%2A", L"%27", L"%28", L"%29", L"%3B", L"%3A", L"%40", L"%26", L"%3D", L"%2B", L"%24", L"%2C", L"%2F", L"%3F", L"%5D", L"%23", L"%5B", L"%25"};
    mchar origins[] = {L'!', L'*', L'\'', L'(', L')', L';', L':', L'@', L'&', L'=', L'+', L'$', L',', L'/', L'?', L']', L'#', L'[', L'%'};

    //AppAssert(sizeof(replaces) == sizeof(origins));

    result r = E_SUCCESS;
    mchar c;
    for (int i = 0; i < is.GetLength(); i++)
    {
		if (is.GetCharAt(i, c) == E_SUCCESS)
		{
			for (unsigned int j = 0; j <= 18 && r == E_SUCCESS; j++)
			{
				if (origins[j] == c)
				{
					//is.Replace(String(origins[j]), replaces[j]);
					is.Remove(i, 1);
					is.Insert(replaces[j], i);

					break;
				}
			}
		}
    }

    return is;
}

