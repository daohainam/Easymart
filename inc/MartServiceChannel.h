/*
 * MartServiceChannel.h
 *
 *  Created on: Jul 24, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTSERVICECHANNEL_H_
#define MARTSERVICECHANNEL_H_

#include <FBase.h>
#include <FXml.h>
#include <FText.h>
#include <FGraphics.h>
#include <FMedia.h>
#include "HttpServiceChannel.h"
#include "Mart.h"
#include "Product.h"
#include "Category.h"
#include "ServiceManager.h"
#include "MartServiceResponse.h"
#include "ProductThumb.h"
#include "CheckDataResult.h"

using namespace Osp::Base::Collection;
using namespace Osp::Xml;
using namespace Osp::Text;
using namespace Osp::Graphics;
using namespace Osp::Media;


class MartServiceChannel: public HttpServiceChannel {
	result parseCreateOrderResponse(xmlDocPtr &doc, MartServiceResponse &response);
	result parseCheckDataResponse(xmlDocPtr &doc, MartServiceResponse &response);
	result parseCategoryResponse(xmlDocPtr &doc, MartServiceResponse &response);
	result parseResponseHeader(xmlDocPtr &doc, String &messageAction, String &messageVersion);
	result parseCategoriesNode(xmlNodePtr &node, Category* pParent, ArrayList &pCategories);
	result parseProductsNode(xmlNodePtr &node, Category* pParent, ArrayList &pProducts);

	result sendOrderQueryString(bool checkOnly);
public:
	MartServiceChannel();
	virtual ~MartServiceChannel();

//	bool Initialize() {
//		AppLog("MartServiceChannel inittialize");
//
//		String hostAddress = ServiceManager::getInstance()->getMart()->GetHostAddress();
//		HttpServiceChannel::Initialize(hostAddress, ServiceManager::getInstance()->getServiceCache(), null);
//
//		return true;
//	}

	result sendCategoryRequest();
	result sendCheckDataRequest();
	result sendCreateOrderRequest();
	result sendProductListRequest(String categoryId);
	result sendProductThumbRequest(String thumbId);

	virtual void OnTransactionReadyToRead(HttpSession& httpSession, HttpTransaction& httpTransaction, int availableBodyLen);
	virtual void OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response);
};

#endif /* MARTSERVICECHANNEL_H_ */
