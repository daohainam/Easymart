/*
 * CategoryForm.h
 *
 *  Created on: Jul 18, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CATEGORYFORM_H_
#define CATEGORYFORM_H_

#include <FBase.h>
#include <FUi.h>
#include "EasyMartBaseForm.h"
#include "MartServiceChannel.h"
#include "AnimationUtils.h"
#include "MartObjectCustomListItem.h"
#include "AppRequests.h"
#include "RatingPainter.h"

using namespace Osp::Base::Collection;
using namespace Osp::Base::Runtime;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;
using namespace Osp::Graphics;

class CategoryForm :
	public EasyMartBaseForm,
	public IActionEventListener,
	public ICustomItemEventListener,
	public ISlidableListEventListener,
	public MartServiceChannel,
	public AppRequests
{
	Category* _pCurrentParent; //= null if the current category is the top category
	CustomListItemFormat* _pCategoryFormat;
	CustomListItemFormat* _pProductFormat;
	Popup * _pDownloadingDataPopup;
	Animation* _pAnimation;
	Timer* _pTimer;
	Bitmap* _pNoImageThumb;

	static const int ID_GO_BACK = 101;
	static const int ID_VIEW_CART = 102;

	static const int ID_FORMAT_CATEGORY_IMAGE = 601;
	static const int ID_FORMAT_CATEGORY_NAME = 602;
	static const int ID_FORMAT_PRODUCT_IMAGE = 603;
	static const int ID_FORMAT_PRODUCT_NAME = 604;
	static const int ID_FORMAT_PRODUCT_PRICE = 605;
	static const int ID_FORMAT_PRODUCT_DESCRIPTION = 606;
	static const int ID_FORMAT_PRODUCT_RATE = 607;

	CustomListItem* CreateCategoryItemN(Category &category);
	CustomListItem* CreateProductItemN(Product &product);
	void ShowDownloadingDataPopup();
	void HideDownloadingDataPopup();

public:
	CategoryForm();
	virtual ~CategoryForm();

	bool Initialize()
	{
		AppLog("Construct IDF_CATEGORY_FORM");
		this->Construct(L"IDF_CATEGORY_FORM");

		return true;
	}

	void ApplyProductImage(String imageId, Bitmap* pThumb, ArrayList* pList);

	void ResetCurrentCategory()
	{
		_pCurrentParent = null;
	}
	void SynchronizeUi();
	virtual result OnInitializing(void);
	virtual void OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, Osp::Ui::ItemStatus status);
	virtual void OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, int  elementId, Osp::Ui::ItemStatus status);
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);
	virtual void OnServiceResponseN(HttpSession& httpSession, HttpTransaction& httpTransaction, MartServiceResponse &response);
	virtual void OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r);

	virtual void  OnListPropertyRequested (const Control &source);
	virtual void  OnLoadToBottomRequested (const Control &source, int index, int numItems);
	virtual void  OnLoadToTopRequested (const Control &source, int index, int numItems);
	virtual void  OnUnloadItemRequested (const Control &source, int index);

	virtual void OnOrientationChanged(const Control& source, OrientationStatus orientationStatus);
};

#endif /* CATEGORYFORM_H_ */
