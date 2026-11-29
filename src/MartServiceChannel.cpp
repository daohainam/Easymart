/*
 * MartServiceChannel.cpp
 *
 *  Created on: Jul 24, 2010
 *      Author: Dao Hai Nam
 */

#include "MartServiceChannel.h"

MartServiceChannel::MartServiceChannel() {
}

MartServiceChannel::~MartServiceChannel() {
}

result MartServiceChannel::sendCategoryRequest() {
	Mart *pMart = ServiceManager::getInstance()->getMart();
	AppAssert(pMart);

	if (pMart != null)
	{

		String request = pMart->GetHostAddress();
		request.Append(pMart->GetCategoryUri());
		request.Append(L"?action=category");

		return SendRequest(request, NET_HTTP_METHOD_GET);
	}
	else
		return E_INVALID_CONDITION;
}

result MartServiceChannel::sendOrderQueryString(bool checkOnly)
{
	Mart *pMart = ServiceManager::getInstance()->getMart();
	AppAssert(pMart);

	String request;
	CheckoutData *pCheckoutData = ServiceManager::getInstance()->getCheckoutData();

	request = pMart->GetHostAddress();
	if (checkOnly)
	{
		request.Append(pMart->getCheckDataUri());
		request.Append(L"?action=check-data");
	}
	else
	{
		request.Append(pMart->getCreateOrderUri());
		request.Append(L"?action=create-order");
	}

	request.Append(L"&login=");
	request.Append(encodeString(pCheckoutData->getUser()));
	request.Append(L"&password=");
	request.Append(encodeString(pCheckoutData->getPassword()));

	IList* pCartItems = ServiceManager::getInstance()->getCart()->getCartItemsN();
	String p;
	for (int i = 0; i < pCartItems->GetCount(); i++)
	{
		CartItem* pCartItem = static_cast<CartItem*>(pCartItems->GetAt(i));
		if (i > 0)
			p.Append(L"%7C");
		p.Append(pCartItem->getProduct()->getObjectId());
		p.Append(L"$");
		p.Append(pCartItem->getCount());
	}
	delete pCartItems;

	request.Append(L"&p=");
	request.Append(p);

	if (!pCheckoutData->getComments().IsEmpty())
	{
		request.Append(L"&comments=");
		request.Append(encodeString(pCheckoutData->getComments()));
	}

	request.Append(L"&payment=");
	request.Append(pCheckoutData->getPaymentMethod()->getId());

	request.Append(L"&shipping=");
	request.Append(pCheckoutData->getShippingMethod()->getId());

	AppLog("SendRequest(request, NET_HTTP_METHOD_GET)");

	return SendRequest(request, NET_HTTP_METHOD_GET);
}

result MartServiceChannel::sendCheckDataRequest()
{
	return sendOrderQueryString(true);
}

result MartServiceChannel::sendCreateOrderRequest()
{
	return sendOrderQueryString(false);
}

result MartServiceChannel::sendProductListRequest(String categoryId)
{
	Mart *pMart = ServiceManager::getInstance()->getMart();
	AppAssert(pMart);

	if (pMart != null)
	{
		String request = pMart->GetHostAddress();
		request.Append(pMart->GetCategoryUri());
		request.Append(L"?action=product-list&category=");
		request.Append(categoryId);

		return SendRequest(request, NET_HTTP_METHOD_GET);
	}
	else
		return E_INVALID_CONDITION;
}

result MartServiceChannel::sendProductThumbRequest(String thumbId)
{
	Mart *pMart = ServiceManager::getInstance()->getMart();
	AppAssert(pMart);

	if (pMart != null)
	{
		String request = pMart->GetHostAddress();
		request.Append(pMart->GetCategoryUri());
		request.Append(L"?action=product-thumb&image=");
		request.Append(thumbId);

		return SendRequest(request, NET_HTTP_METHOD_GET);
	}
	else
		return E_INVALID_CONDITION;

}

void MartServiceChannel::OnTransactionReadyToRead(HttpSession& httpSession, HttpTransaction& httpTransaction, int availableBodyLen)
{
	ByteBuffer *pBody = null;
	HttpResponse* pHttpResponse = null;
	HttpHeader* pHttpHeader = null;
	MartServiceResponse* pServiceResponse;

	// Get Response
	pHttpResponse = httpTransaction.GetResponse();

	// Check the Status Code
	if (pHttpResponse->GetStatusCode() == NET_HTTP_STATUS_OK)
	{
		// Get Http Header
		pHttpHeader = pHttpResponse->GetHeader();

		IEnumerator* en = pHttpHeader->GetFieldValuesN("EM-Action");
		bool hasError = true;

		if (en)
		{
			String* pAction;
			if (en->MoveNext() != E_SUCCESS)
			{
				AppLog("No EM-Action specified");

				delete en;
			}
			else
			{
				pAction = static_cast<String *>(en->GetCurrent());
				delete en;

				if (pAction)
				{
					// Read the body from the HttpResponse
					pBody = pHttpResponse->ReadBodyN();

					if (*pAction == "category" || *pAction == "product-list")
					{
						//parse the xml document
						xmlDocPtr doc;
						//int length = pBody->GetLimit();
						doc = xmlReadMemory((char*)pBody->GetPointer(), availableBodyLen, "noname.xml", NULL, 0);
						if (doc != NULL) {
							pServiceResponse = new MartServiceResponse;
							parseCategoryResponse(doc, *pServiceResponse);
							xmlFreeDoc(doc);

							hasError = false;
							OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
						}
					}
					else if (*pAction == "product-thumb")
					{
						String* pImageId = null;
						IEnumerator* pen = pHttpHeader->GetFieldValuesN("image");
						if (pen)
						{
							if (pen->MoveNext() == E_SUCCESS)
							{
								pImageId = static_cast<String*>(pen->GetCurrent());
							}
						}
						delete pen;

						if (pImageId)
						{
							Bitmap* pThumb;
							Image *pImage = new Image();
							result r = pImage->Construct();
							if (!IsFailed(r))
							{
								pThumb = pImage->DecodeN(*pBody, IMG_FORMAT_PNG, BITMAP_PIXEL_FORMAT_RGB565, 100, 100);
								if (pThumb)
								{
									pServiceResponse = new MartServiceResponse;
									ProductThumb* pProductThumb = new ProductThumb;

									pProductThumb->setImageId(*pImageId);
									pProductThumb->setThumb(pThumb);

									pServiceResponse->setResponseData(pProductThumb);
									pServiceResponse->setResponseType(MSR_PRODUCT_THUMB);

									hasError = false;
									OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
								}
							}
							else
							{
								AppLog("Unable to create Image object");
							}

							delete pImage;
//							delete pImageId;
						}
					}
					else if (*pAction == "check-data")
					{
						AppLog("%s", pBody->GetPointer());
						xmlDocPtr doc;
						//int length = pBody->GetLimit();
						doc = xmlReadMemory((char*)pBody->GetPointer(), availableBodyLen, "noname.xml", NULL, 0);
						if (doc != NULL) {
							pServiceResponse = new MartServiceResponse;
							parseCheckDataResponse(doc, *pServiceResponse);

							hasError = false;
							OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
						}
					}
					else if (*pAction == "create-order")
					{
						//AppLog("%s", pBody->GetPointer());
						xmlDocPtr doc;
						//int length = pBody->GetLimit();
						doc = xmlReadMemory((char*)pBody->GetPointer(), availableBodyLen, "noname.xml", NULL, 0);
						if (doc != NULL) {
							pServiceResponse = new MartServiceResponse;
							parseCreateOrderResponse(doc, *pServiceResponse);

							hasError = false;
							OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
						}
					}
					else
					{
						AppLog("Unknown action: %S", pAction->GetPointer());
					}
				}

				//delete pAction;
				delete pBody;
			}
		}
		else
		{
			pServiceResponse = new MartServiceResponse;
			pServiceResponse->setResponseType(MSR_ERROR_RESPONSE);
			OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
		}
	}
	else if (pHttpResponse->GetStatusCode() == NET_HTTP_STATUS_NOT_FOUND)
	{
		pServiceResponse = new MartServiceResponse;
		pServiceResponse->setResponseType(MSR_SERVICE_NOT_FOUND);
		OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
	}
	else
	{
		pServiceResponse = new MartServiceResponse;
		pServiceResponse->setResponseType(MSR_ERROR_RESPONSE);
		OnServiceResponseN(httpSession, httpTransaction, *pServiceResponse);
	}
}

void MartServiceChannel::OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response) {
	if (response.getResponseType() == MSR_SERVICE_NOT_FOUND)
	{
		AppLog("Service not found");
	}
	else if (response.getResponseType() == MSR_ERROR_RESPONSE)
	{
		AppLog("An error returned from server");
	}
	else
	{
		AppLog("A response received: %i, %s", response.getResponseType(), response.getResponseVersion().GetPointer());
	}

	delete &response;
}

result MartServiceChannel::parseCategoryResponse(xmlDocPtr &doc, MartServiceResponse &response) {
	result r = E_SUCCESS;
	xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;
	String messageAction;
	String messageVersion;
	xmlChar* xpathExpr;

	r = parseResponseHeader(doc, messageAction, messageVersion);
	if (r != E_SUCCESS)
		return r;

    xpathCtx = xmlXPathNewContext(doc);
    if(xpathCtx == NULL) {
        return E_FAILURE;
    }

    xpathExpr = BAD_CAST "//message/data/*";
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if(xpathObj == NULL) {
        xmlXPathFreeContext(xpathCtx);
        return E_FAILURE;
    }

    if (messageAction == "category") {
		xmlNodeSetPtr nodes = xpathObj->nodesetval;
		xmlNodePtr cur;
		int size = (nodes) ? nodes->nodeNr : 0;
		ArrayList* categories = new ArrayList;

		for(int i = 0; i < size; ++i) {
    		if(nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
    			cur = nodes->nodeTab[i];

    			parseCategoriesNode(cur, null, *categories);
    		}
        }

		response.setResponseData(categories);
	    response.setResponseType(MSR_CATEGORY_LISTING);
	    response.setResponseVersion(messageVersion);
    }
    else if (messageAction == "product-list") {
		xmlNodeSetPtr nodes = xpathObj->nodesetval;
		xmlNodePtr cur;
		int size = (nodes) ? nodes->nodeNr : 0;
		ArrayList* products = new ArrayList;

		for(int i = 0; i < size; ++i) {
    		if(nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
    			cur = nodes->nodeTab[i];

    			parseProductsNode(cur, null, *products);
    		}
        }

		response.setResponseData(products);
	    response.setResponseType(MSR_PRODUCT_LISTING);
	    response.setResponseVersion(messageVersion);
    }
    else {
        xmlXPathFreeObject(xpathObj);
        xmlXPathFreeContext(xpathCtx);
    	return E_UNSUPPORTED_OPERATION;
    }

    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);

    return r;
}

result MartServiceChannel::parseCheckDataResponse(xmlDocPtr &doc, MartServiceResponse &response) {
	result r = E_SUCCESS;
	xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;
	String messageAction;
	String messageVersion;
	xmlChar* xpathExpr;

	r = parseResponseHeader(doc, messageAction, messageVersion);
	if (r != E_SUCCESS)
		return r;

    xpathCtx = xmlXPathNewContext(doc);
    if(xpathCtx == NULL) {
        return E_FAILURE;
    }

    xpathExpr = BAD_CAST "//message/data/*";
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if(xpathObj == NULL) {
        xmlXPathFreeContext(xpathCtx);
        return E_FAILURE;
    }

    if (messageAction == "check-data") {
		xmlNodeSetPtr nodes = xpathObj->nodesetval;
		xmlNodePtr cur;
		int size = (nodes) ? nodes->nodeNr : 0;
		CheckDataResult* pCheckDataResult = new CheckDataResult();

		CheckDataResults checkResult = CHECK_DATA_UNCHECK;
		//if (size == 1)
		{
			for (int i = 0; i < size; i++)
			{
				if(nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
					cur = nodes->nodeTab[i];

					if (strcmp((const char *)cur->name, "status") == 0)
					{
						if (checkResult != CHECK_DATA_UNCHECK)
						{
							checkResult = CHECK_DATA_INVALID_RESPONSE;
							break;
						}

						if (strcmp((const char *)cur->children->content, "ok") == 0)
						{
							checkResult = CHECK_DATA_NO_ERROR;
						}
						else if (strcmp((const char *)cur->children->content, "invalid_payment") == 0)
						{
							checkResult = CHECK_DATA_INVALID_PAYMENT_METHOD;
						}
						else if (strcmp((const char *)cur->children->content, "invalid_shipping") == 0)
						{
							checkResult = CHECK_DATA_INVALID_SHIPPING_METHOD;
						}
						else if (strcmp((const char *)cur->children->content, "auth_fail") == 0)
						{
							checkResult = CHECK_DATA_AUTHENTICATION_FAILED;
						}
						else if (strcmp((const char *)cur->children->content, "site_is_down") == 0)
						{
							checkResult = CHECK_DATA_SITE_TEMPORARILY_DOWN;
						}
						else if (strcmp((const char *)cur->children->content, "not_allowed") == 0)
						{
							checkResult = CHECK_DATA_CHECK_OUT_NOT_ALLOWED;
						}
					}
					else if (strcmp((const char *)cur->name, "customer") == 0)
					{
						ServiceManager::getInstance()->getConfirmationData()->setCustomer((const char *)cur->children->content);
					}
					else if (strcmp((const char *)cur->name, "total") == 0)
					{
						double total;
						String s((const char *)cur->children->content);
						if (Double::Parse(s, total) == E_SUCCESS)
						{
							ServiceManager::getInstance()->getConfirmationData()->setTotal(total);
						}
						else
						{
							checkResult = CHECK_DATA_INVALID_RESPONSE;
							break;
						}
					}
					else if (strcmp((const char *)cur->name, "tax") == 0)
					{
						double tax;
						String s((const char *)cur->children->content);
						if (Double::Parse(s, tax) == E_SUCCESS)
						{
							ServiceManager::getInstance()->getConfirmationData()->setTax(tax);
						}
						else
						{
							checkResult = CHECK_DATA_INVALID_RESPONSE;
							break;
						}
					}
					else if (strcmp((const char *)cur->name, "delivery_name") == 0 && cur->children)
					{
						ServiceManager::getInstance()->getConfirmationData()->setDeliveryName((const char *)cur->children->content);
					}
					else if (strcmp((const char *)cur->name, "delivery_address") == 0 && cur->children)
					{
						ServiceManager::getInstance()->getConfirmationData()->setDeliveryAddress((const char *)cur->children->content);
					}
					else if (strcmp((const char *)cur->name, "delivery_city") == 0 && cur->children)
					{
						ServiceManager::getInstance()->getConfirmationData()->setDeliveryCity((const char *)cur->children->content);
					}
				}
			}
		}

		pCheckDataResult->setResult(checkResult);

		response.setResponseData(pCheckDataResult);
	    response.setResponseType(MSR_CHECK_DATA_RESULT);
	    response.setResponseVersion(messageVersion);
    }
    else {
        xmlXPathFreeObject(xpathObj);
        xmlXPathFreeContext(xpathCtx);
    	return E_UNSUPPORTED_OPERATION;
    }

    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);

    return r;
}

result MartServiceChannel::parseCreateOrderResponse(xmlDocPtr &doc, MartServiceResponse &response) {
	result r = E_SUCCESS;
	xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;
	String messageAction;
	String messageVersion;
	xmlChar* xpathExpr;

	r = parseResponseHeader(doc, messageAction, messageVersion);
	if (r != E_SUCCESS)
		return r;

    xpathCtx = xmlXPathNewContext(doc);
    if(xpathCtx == NULL) {
        return E_FAILURE;
    }

    xpathExpr = BAD_CAST "//message/data/*";
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if(xpathObj == NULL) {
        xmlXPathFreeContext(xpathCtx);
        return E_FAILURE;
    }

    if (messageAction == "create-order") {
		xmlNodeSetPtr nodes = xpathObj->nodesetval;
		xmlNodePtr cur;
		int size = (nodes) ? nodes->nodeNr : 0;
		CheckDataResult* pCheckDataResult = new CheckDataResult();

		CheckDataResults checkResult = CHECK_DATA_UNCHECK;
		//if (size == 1)
		{
			for (int i = 0; i < size; i++)
			{
				if(nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
					cur = nodes->nodeTab[i];

					if (strcmp((const char *)cur->name, "status") == 0)
					{
						if (checkResult != CHECK_DATA_UNCHECK)
						{
							checkResult = CHECK_DATA_INVALID_RESPONSE;
							break;
						}
						if (strcmp((const char *)cur->children->content, "ok") == 0)
						{
							checkResult = CHECK_DATA_NO_ERROR;
						}
						else if (strcmp((const char *)cur->children->content, "auth_fail") == 0)
						{
							checkResult = CHECK_DATA_AUTHENTICATION_FAILED;
						}
						else if (strcmp((const char *)cur->children->content, "site_is_down") == 0)
						{
							checkResult = CHECK_DATA_SITE_TEMPORARILY_DOWN;
						}
						else if (strcmp((const char *)cur->children->content, "not_allowed") == 0)
						{
							checkResult = CHECK_DATA_CHECK_OUT_NOT_ALLOWED;
						}
					}
				}
			}
		}

		pCheckDataResult->setResult(checkResult);

		response.setResponseData(pCheckDataResult);
	    response.setResponseType(MSR_CREATE_ORDER_RESULT);
	    response.setResponseVersion(messageVersion);
    }
    else {
        xmlXPathFreeObject(xpathObj);
        xmlXPathFreeContext(xpathCtx);
    	return E_UNSUPPORTED_OPERATION;
    }

    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);

    return r;
}

result MartServiceChannel::parseCategoriesNode(xmlNodePtr &node, Category* pParent, ArrayList &pCategories)
{
	result r = E_SUCCESS;
	xmlNodePtr categoryNode;
	if (strcmp((const char *)node->name, "categories") != 0) {
		return E_FAILURE;
	}

	for (categoryNode = node->children; categoryNode; categoryNode = categoryNode->next)
	{
		if (strcmp((const char *)categoryNode->name, "category") == 0) {
			Category* pCategory = new Category();
			xmlNodePtr children;

			pCategory->Construct(pParent);

			for (children = categoryNode->children; children; children = children->next) {
				if (children->type == XML_ELEMENT_NODE) {
					if (strcmp((const char *)children->name, "id") == 0 && children->children) {
						pCategory->setObjectId((const char *)children->children->content);
					}
					else if (strcmp((const char *)children->name, "text") == 0 && children->children) {
						pCategory->setDisplayName((const char *)children->children->content);
					}
					else if (strcmp((const char *)children->name, "product_count") == 0 && children->children) {
						int productCount;
						if (Integer::Parse((const char *)children->children->content, productCount) == E_SUCCESS)
						{
							pCategory->setProductCount(productCount);
						}
						else
						{
							delete pCategory;
							return E_FAILURE;
						}
					}
					else if (strcmp((const char *)children->name, "categories") == 0) {
						if (parseCategoriesNode(children, pCategory, *(pCategory->getSubObjects())) != E_SUCCESS)
						{
							delete pCategory;
							return E_FAILURE;
						}
					}
				}
			}

			pCategories.Add(*pCategory);
		}
	}

	return r;
}

result MartServiceChannel::parseProductsNode(xmlNodePtr &node, Category* pParent, ArrayList &pProducts)
{
	result r = E_SUCCESS;
	xmlNodePtr productNode;
	if (strcmp((const char *)node->name, "products") != 0) {
		return E_FAILURE;
	}

	for (productNode = node->children; productNode; productNode = productNode->next)
	{
		if (strcmp((const char *)productNode->name, "product") == 0) {
			Product* pProduct = new Product();
			xmlNodePtr children;

			pProduct->Construct();

			for (children = productNode->children; children; children = children->next) {
				if (children->type == XML_ELEMENT_NODE) {
					if (strcmp((const char *)children->name, "id") == 0 && children->children) {
						pProduct->setObjectId((const char *)children->children->content);
					}
					else if (strcmp((const char *)children->name, "category_id") == 0 && children->children) {
						pProduct->setCategoryId((const char *)children->children->content);
					}
					else if (strcmp((const char *)children->name, "name") == 0 && children->children) {
						pProduct->setDisplayName((const char *)children->children->content);
					}
					else if (strcmp((const char *)children->name, "thumb_id") == 0 && children->children) {
						pProduct->setThumbId((const char *)children->children->content);
					}
					else if (strcmp((const char *)children->name, "description") == 0 && children->children) {
						String desc = (const char *)children->children->content;
						pProduct->setDescription(desc);
					}
					else if (strcmp((const char *)children->name, "price") == 0 && children->children) {
						double productPrice;
						if (Double::Parse((const char *)children->children->content, productPrice) == E_SUCCESS)
						{
							pProduct->setPrice(productPrice);
						}
						else
						{
							delete pProduct;
							return E_FAILURE;
						}
					}
					else if (strcmp((const char *)children->name, "reviews") == 0 && children->properties && children->properties->children) {
						int reviewCount;
						if (Integer::Parse((const char *)children->properties->children->content, reviewCount) == E_SUCCESS)
						{
							pProduct->setReviewCount(reviewCount);
						}
						else
						{
							delete pProduct;
							return E_FAILURE;
						}
					}
				}
			}

			pProducts.Add(*pProduct);
		}
	}

	return r;
}

result MartServiceChannel::parseResponseHeader(xmlDocPtr &doc, String &messageAction, String &messageVersion) {
    xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;
    bool versionFound = false;
    bool actionFound = false;

    xpathCtx = xmlXPathNewContext(doc);
    if(xpathCtx == NULL) {
        xmlFreeDoc(doc);

        return E_FAILURE;
    }

    xpathObj = xmlXPathEvalExpression(BAD_CAST "//message/header", xpathCtx);
    if(xpathObj == NULL) {
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        return E_FAILURE;
    }

    xmlNodeSetPtr nodes = xpathObj->nodesetval;
    xmlNodePtr cur;
    int size = (nodes) ? nodes->nodeNr : 0;

    for(int i = 0; i < size; ++i) {
		if(nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
			cur = nodes->nodeTab[i];

//			if(cur->ns) {
//				AppLog("= element node \"%s:%s\"\n", cur->ns->href, cur->name);
//			} else {
//				AppLog("= element node \"%s\"\n", cur->name);
//			}

			if (strcmp((const char *)cur->name, "header") == 0) {
				xmlNodePtr children = cur->children;

			    for (children = cur->children; children; children = children->next) {
			        if (children->type == XML_ELEMENT_NODE) {
			        	if (strcmp((const char *)children->name, "action") == 0 && children->children->content) {
			        		actionFound = true;
			        		messageAction = (const char *)children->children->content;
			        	}
			        	else if (strcmp((const char *)children->name, "version") == 0 && children->children->content) {
			        		versionFound = true;
			        		messageVersion = (const char *)children->children->content;
			        	}
			        }
			    }
			}
		}
    }

    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);

    if (versionFound && actionFound)
    	return E_SUCCESS;
    else
    	return E_FAILURE;
}

