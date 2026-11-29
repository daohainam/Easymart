/*
 * CartContentForm.h
 *
 *  Created on: Sep 21, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CARTCONTENTFORM_H_
#define CARTCONTENTFORM_H_

#include <FBase.h>
#include <FUi.h>
#include "EasyMartBaseForm.h"
#include "AppRequests.h"
#include "Cart.h"
#include "ServiceManager.h"
#include "MartObjectCustomListItem.h"
#include "AnimationUtils.h"

using namespace Osp::Base;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;
using namespace Osp::Graphics;

class CartContentForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	public ICustomItemEventListener,
	public AppRequests
{
	CustomListItemFormat* _pProductFormat;
	Bitmap* _pNoImageThumb;

	Popup* _pUpdateQuantityPopup;

	void ShowUpdateQuantityPopup(CartItem cartItem);
public:
	static const int ID_GO_BACK = 101;
	static const int ID_CHECK_OUT = 102;

	static const int ID_FORMAT_PRODUCT_IMAGE = 603;
	static const int ID_FORMAT_PRODUCT_NAME = 604;
	static const int ID_FORMAT_PRODUCT_PRICE = 605;
	static const int ID_FORMAT_PRODUCT_DESCRIPTION = 606;
	static const int ID_FORMAT_CART_ITEM_COUNT = 607;

	CartContentForm();
	virtual ~CartContentForm();

	bool Initialize()
	{
		AppLog("Construct IDF_CART_CONTENT_FORM");
		this->Construct(L"IDF_CART_CONTENT_FORM");

		return true;
	}

	virtual result OnInitializing(void);
	virtual result SynchronizeUi();
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);
	CustomListItem* CreateProductItemN(CartItem &cartItem);

	virtual void OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, Osp::Ui::ItemStatus status);
	virtual void OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, int  elementId, Osp::Ui::ItemStatus status);
};

#endif /* CARTCONTENTFORM_H_ */
