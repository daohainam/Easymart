/*
 * ProductDetailsForm.h
 *
 *  Created on: Aug 7, 2010
 *      Author: Dao Hai Nam
 */

#ifndef PRODUCTDETAILSFORM_H_
#define PRODUCTDETAILSFORM_H_

#include <FApp.h>
#include <FBase.h>
#include <FUi.h>
#include <FGraphics.h>
#include "AppRequests.h"
#include "Product.h"
#include "ServiceManager.h"
#include "Rating.h"
#include "HtmlUtils.h"
#include "HtmlPanel.h"
#include "StringDrawer.h"
#include "CommonPopup.h"
#include "EasyMartBaseForm.h"

using namespace Osp::App;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class ProductDetailsForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	public ITouchEventListener,
	public CommonPopup,
	public AppRequests
{
	//Label* _pProductImage;
	//Label* _pProductNameLabel;
	//Label* _pCommentCountLabel;
	Rating* _pRating;
	HtmlPanel* _pDescription;
	Button* _pAddCart;
	PreparedDrawString* _pPreparedDrawString;

public:
	static const int ID_GO_BACK = 101;
	static const int ID_ADD_TO_CART = 102;
	static const int ID_VIEW_CART = 103;

	ProductDetailsForm();
	virtual ~ProductDetailsForm();

	bool Initialize()
	{
		AppLog("Construct IDF_PRODUCT_DETAILS_FORM");
		this->Construct(L"IDF_PRODUCT_DETAILS_FORM");

		return true;
	}

	void SynchronizeUi();

	virtual result OnInitializing(void);
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);

	virtual void  OnTouchDoublePressed (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo) {}
	virtual void  OnTouchFocusIn (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo) {}
	virtual void  OnTouchFocusOut (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo) {}
	virtual void  OnTouchLongPressed (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo) {}
	virtual void  OnTouchMoved (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo) {}
	virtual void  OnTouchPressed (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo);
	virtual void  OnTouchReleased (const Osp::Ui::Control &source, const Osp::Graphics::Point &currentPosition, const TouchEventInfo &touchInfo) {}

	virtual void  OnOrientationChanged (const Osp::Ui::Control &source, Osp::Ui::OrientationStatus orientationStatus);
	//virtual result OnDraw();
};

#endif /* PRODUCTDETAILSFORM_H_ */
