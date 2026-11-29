/*
 * MartSelectionForm.h
 *
 *  Created on: Jul 18, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTSELECTIONFORM_H_
#define MARTSELECTIONFORM_H_

#include <FApp.h>
#include <FUi.h>
#include "Mart.h"
#include "MartServiceChannel.h"
#include "AppRequests.h"
#include "AnimationUtils.h"
#include "MartRegistry.h"
#include "ServiceManager.h"
#include "MartDatabase.h"
#include "EasyMartBaseForm.h"
#include "CommonPopup.h"

using namespace Osp::App;
using namespace Osp::Graphics;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;
using namespace Osp::Base::Runtime;

class MartSelectionForm:
	public EasyMartBaseForm,
	public IActionEventListener,
	public ICustomItemEventListener,
	public HttpServiceChannel,
	public CommonPopup,
	AppRequests
{
	HttpSession* _pHttpSession;
	CustomList* _martList;
	CustomListItemFormat* _pMartFormat;
	CustomListItem* CreateMartItemN(Mart &mart);

	Popup * _pUpdatePopup;
	Animation* _pAnimation;

	void RefreshMartList();
public:
	static const String REGISTRY_HOST;
	static const String REGISTRY_PATH;

	static const int ID_UPDATE = 101;
	static const int ID_EXIT = 102;

	static const int ID_FORMAT_SUPPLIER_NAME = 201;
	static const int ID_FORMAT_SUPPLIER_DESCRIPTION = 202;

	MartSelectionForm();
	virtual ~MartSelectionForm();

	bool Initialize();

	virtual result OnInitializing(void);
	result SynchronizeUi();
	virtual void OnActionPerformed(const Osp::Ui::Control& source, int actionId);

	virtual void OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, Osp::Ui::ItemStatus status);
	virtual void OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, int  elementId, Osp::Ui::ItemStatus status);

	virtual void OnTransactionReadyToRead(HttpSession& httpSession, HttpTransaction& httpTransaction, int availableBodyLen);
	virtual void OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r);

	virtual void OnOrientationChanged(const Control& source, OrientationStatus orientationStatus);
	result parseMartListResponse(xmlDocPtr &doc, IList &list);
};
#endif /* MARTSELECTIONFORM_H_ */
