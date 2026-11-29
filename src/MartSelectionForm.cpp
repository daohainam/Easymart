/*
 * MartSelectionForm.cpp
 *
 *  Created on: Jul 18, 2010
 *      Author: Dao Hai Nam
 */

#include "MartSelectionForm.h"


const String MartSelectionForm::REGISTRY_HOST = L"http://www.daohainam.com/";
const String MartSelectionForm::REGISTRY_PATH = L"easymart/registry.php";

MartSelectionForm::MartSelectionForm() {
}

MartSelectionForm::~MartSelectionForm() {
}

bool MartSelectionForm::Initialize()
{
	AppLog("Construct IDF_MART_SELECTION_FORM");
	this->Construct(L"IDF_MART_SELECTION_FORM");
	return true;
}

result MartSelectionForm::OnInitializing(void) {

	AppLog("Init MartSelectionForm");

	result r = EasyMartBaseForm::OnInitializing();
    Tab* pTab = GetTab();

	String* pProxyAddr = null;
	_pHttpSession = new HttpSession();
	_pHttpSession->Construct(NET_HTTP_SESSION_MODE_NORMAL, pProxyAddr, REGISTRY_HOST, null);
	HttpServiceChannel::Initialize(REGISTRY_HOST, ServiceManager::getInstance()->getServiceCache(), _pHttpSession);

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_UPDATE);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_EXIT);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	_martList = static_cast<CustomList *>(GetControl(L"IDC_MART_LIST"));
	_martList->AddCustomItemEventListener(*this);

	_pMartFormat = new CustomListItemFormat;
	_pMartFormat->Construct();
	_pMartFormat->AddElement(ID_FORMAT_SUPPLIER_NAME, Osp::Graphics::Rectangle(10, 15, 460, 35), 34, Color::COLOR_WHITE, Color::COLOR_WHITE);
	_pMartFormat->AddElement(ID_FORMAT_SUPPLIER_DESCRIPTION, Osp::Graphics::Rectangle(10, 65, 460, 85), 30, Color::COLOR_YELLOW, Color::COLOR_YELLOW);

	_pUpdatePopup = new Popup();
	_pUpdatePopup->Construct("IDP_UPDATING_MART_POPUP");
    _pAnimation = AnimationUtils::CreateWaitingAnimationN();
    _pAnimation->SetPosition(30, ((_pUpdatePopup->GetHeight() - _pAnimation->GetHeight()) / 2) - 12);
    _pUpdatePopup->AddControl(*_pAnimation);

    AddOrientationEventListener(*this);

    IList* pMarts = MartDatabase::LoadN();
    MartRegistry* pMartReg = MartRegistry::GetInstance();
    for (int i = 0; i < pMarts->GetCount(); i++)
    {
    	Mart* pMart = static_cast<Mart*>(pMarts->GetAt(i));

    	pMartReg->Register(*pMart);
    }

    delete pMarts;

    if (pTab)
    {
        pTab->AddActionEventListener(*this);
    }

    return r;
}

void MartSelectionForm::RefreshMartList()
{
	MartRegistry* martReg = MartRegistry::GetInstance();
	IListT<String>* pCategories = martReg->GetCategoriesN();
	Tab* pTab = GetTab();

	CustomList* pMartList = static_cast<CustomList *>(GetControl(L"IDC_MART_LIST"));
	String currentTabText;
	if (pTab->GetSelectedItemIndex() < pCategories->GetCount())
	{
		pCategories->GetAt(pTab->GetSelectedItemIndex(), currentTabText);
	}

	pMartList->RemoveAllItems();
	IEnumeratorT<Mart>* e = martReg->GetEnumerator();

	while (e->MoveNext() == E_SUCCESS) {
		Mart m;

		result mr = e->GetCurrent(m);
		AppAssert(mr == E_SUCCESS);

		if (m.GetCategory().CompareTo(currentTabText) == 0)
		{
			CustomListItem* pCli = CreateMartItemN(m);

			pMartList->AddItem(*pCli, m.GetId() + 100);
		}
	}
	delete e;

	delete pCategories;
}

result MartSelectionForm::SynchronizeUi()
{
	MartRegistry* martReg = MartRegistry::GetInstance();

	IListT<String>* pCategories = martReg->GetCategoriesN();
//	if (pCategories->GetCount() == 0)
//		pCategories->Add(L"Uncategorized");

    Tab* pTab = GetTab();
    int currentTab = 0;

    if (pTab)
    {
    	currentTab = pTab->GetSelectedItemIndex();

    	pTab->RemoveAllItems();

    	IEnumeratorT<String>* e = pCategories->GetEnumeratorN();
    	int i = 0;

    	while (e->MoveNext() == E_SUCCESS && i < 100) {
    		String s;
    		result mr = e->GetCurrent(s);
    		AppAssert(mr == E_SUCCESS);

        	pTab->AddItem(s, i++);
    	}
    	delete e;

    	if (currentTab >= 0 && currentTab < pTab->GetItemCount())
    		pTab->SetSelectedItem(currentTab);
    }

    RefreshMartList();
    //SetSoftkeyEnabled(SOFTKEY_1, !ServiceManager::getInstance()->getCart()->IsEmpty());

	delete pCategories;

	return E_SUCCESS;
}

void MartSelectionForm::OnItemStateChanged(const Osp::Ui::Control &source, int index, int itemId, Osp::Ui::ItemStatus status)
{
	AppAssert(itemId >= 100);

	if (status == ITEM_SELECTED)
	{
		int martId = itemId - 100;
		MartRegistry* pMartReg = MartRegistry::GetInstance();
		Mart* pMart = pMartReg->FindMartById(martId);

		if (pMart != null)
		{
			ServiceManager::getInstance()->setMart(*pMart);
			ServiceManager::getInstance()->getCheckoutData()->Construct(PaymentMethod::getPaymentMethod(pMart->getDefaultPaymentMethod()), ShippingMethod::getShippingMethod(pMart->getDefaultShippingMethod()));
			ShowForm(SHOW_CONNECT_FORM);
		}
	}
}

void MartSelectionForm::OnItemStateChanged (const Osp::Ui::Control &source, int index, int itemId, int  elementId, Osp::Ui::ItemStatus status)
{
}

CustomListItem* MartSelectionForm::CreateMartItemN(Mart &mart)
{
	CustomListItem* pItem = new CustomListItem();
	pItem->Construct(150);
    pItem->SetItemFormat(*_pMartFormat);

    pItem->SetElement(ID_FORMAT_SUPPLIER_NAME, mart.GetDisplayName());
    pItem->SetElement(ID_FORMAT_SUPPLIER_DESCRIPTION, mart.GetDescription());

    return pItem;
}

void MartSelectionForm::OnTransactionReadyToRead(HttpSession& httpSession, HttpTransaction& httpTransaction, int availableBodyLen)
{
	ByteBuffer *pBody = null;
	HttpResponse* pHttpResponse = null;

	// Get Response
	pHttpResponse = httpTransaction.GetResponse();

	//AppLog("Supplier list received");

	// Check the Status Code
	if (pHttpResponse->GetStatusCode() == NET_HTTP_STATUS_OK)
	{
		pBody = pHttpResponse->ReadBodyN();
		// Get Http Header
		//AppLog("%s", pBody->GetPointer());
		xmlDocPtr doc;
		//int length = pBody->GetLimit();
		doc = xmlReadMemory((char*)pBody->GetPointer(), availableBodyLen, "noname.xml", NULL, 0);
		if (doc != NULL) {
			LinkedList* pSupplierList = new LinkedList();
			parseMartListResponse(doc, *pSupplierList);

			MartRegistry *mreg = MartRegistry::GetInstance();
			mreg->UnregisterAll();
			int size = pSupplierList->GetCount();

			MartDatabase::Clear();
			for (int i = 0; i < size; i++)
			{
				Mart* pMart = static_cast<Mart*>(pSupplierList->GetAt(i));
				mreg->Register(*pMart);

				MartDatabase::Insert(*pMart);
			}

			delete pSupplierList;
		}
	}

	//delete pAction;
	delete pBody;

	if (_pUpdatePopup->GetShowState())
	{
		_pUpdatePopup->SetShowState(false);
	}

	SynchronizeUi();
	Draw();
	Show();
}

result MartSelectionForm::parseMartListResponse(xmlDocPtr &doc, IList &list) {
	result r = E_SUCCESS;
	xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;
	String messageAction;
	String messageVersion;
	xmlChar* xpathExpr;

    xpathCtx = xmlXPathNewContext(doc);
    if(xpathCtx == NULL) {
        return E_FAILURE;
    }

    xpathExpr = BAD_CAST "//registry/suppliers/supplier";
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if(xpathObj == NULL) {
        xmlXPathFreeContext(xpathCtx);
        return E_FAILURE;
    }

	xmlNodeSetPtr nodes = xpathObj->nodesetval;
	xmlNodePtr cur;
	int size = (nodes) ? nodes->nodeNr : 0;

	for (int i = 0; i < size; i++)
	{
		if(nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
			cur = nodes->nodeTab[i];

			if (strcmp((const char *)cur->name, "supplier") == 0)
			{
		    	int martId = -1;
		    	String displayName;
		    	String description;
		    	String hostAddress;
		    	String categoryUri;
		    	String loginUri;
		    	String checkDataUri;
		    	String createOrderUri;
		    	String priceFormat;
		    	String currency;
		    	String defaultShippingMethod;
		    	String defaultPaymentMethod;
		    	String category;

				xmlAttrPtr attr = cur->properties;
				while (attr)
				{
					if (attr->children)
					{
						if (strcmp((const char *)attr->name, "id") == 0)
						{
							String id;
							id.Append((const char *)attr->children->content);

							Integer::Parse(id, martId);
						}
						else if (strcmp((const char *)attr->name, "name") == 0)
						{
							displayName = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "description") == 0)
						{
							description = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "category") == 0)
						{
							category = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "price-format") == 0)
						{
							priceFormat = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "currency") == 0)
						{
							currency = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "host-address") == 0)
						{
							hostAddress = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "category-uri") == 0)
						{
							categoryUri = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "login-uri") == 0)
						{
							loginUri = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "check-data-uri") == 0)
						{
							checkDataUri = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "create-order-uri") == 0)
						{
							createOrderUri = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "default-payment") == 0)
						{
							defaultPaymentMethod = (const char *)attr->children->content;
						}
						else if (strcmp((const char *)attr->name, "default-shipping") == 0)
						{
							defaultShippingMethod = (const char *)attr->children->content;
						}
					}

					attr = attr->next;
				}

				if (martId != -1)
				{
					Mart* pMart = new Mart;
					pMart->Construct(martId, displayName, description, category, priceFormat, currency, hostAddress, categoryUri, loginUri, checkDataUri, createOrderUri, defaultPaymentMethod, defaultShippingMethod, false, false, null);

					list.Add(*pMart);
				}
			}
		}
	}

    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);

    return r;
}

void MartSelectionForm::OnTransactionAborted(HttpSession& httpSession, HttpTransaction& httpTransaction, result r)
{
	if (_pUpdatePopup->GetShowState())
	{
		_pUpdatePopup->SetShowState(false);
		Draw();
		Show();
	}

	delete &httpTransaction;
}

void MartSelectionForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	if (actionId == ID_UPDATE)
	{
		_pAnimation->Play();
		_pUpdatePopup->SetShowState(true);
		_pUpdatePopup->Show();

		String request;
		request.Append(REGISTRY_HOST);
		request.Append(REGISTRY_PATH);
		//request.Append(L"http://www.daohainam.com/easymart/registry.php");

		SendRequest(request, NET_HTTP_METHOD_GET);
	}
	else if (actionId == ID_EXIT)
	{
		Osp::App::Application::GetInstance()->Terminate();
	}
	else if (actionId >= 0 && actionId < 100){
		RefreshMartList();

		Draw();
		Show();
	}
}

void MartSelectionForm::OnOrientationChanged(const Control& source, OrientationStatus orientationStatus)
{
	//AppLog("orientation changed");

	if (this->GetOrientationStatus() == ORIENTATION_STATUS_PORTRAIT || this->GetOrientationStatus() == ORIENTATION_STATUS_PORTRAIT_REVERSE)
	{
		_pMartFormat = new CustomListItemFormat;
		_pMartFormat->Construct();
		_pMartFormat->AddElement(ID_FORMAT_SUPPLIER_NAME, Osp::Graphics::Rectangle(10, 15, 460, 35), 34, Color::COLOR_WHITE, Color::COLOR_WHITE);
		_pMartFormat->AddElement(ID_FORMAT_SUPPLIER_DESCRIPTION, Osp::Graphics::Rectangle(10, 65, 460, 85), 30, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
	}
	else
	{
		_pMartFormat = new CustomListItemFormat;
		_pMartFormat->Construct();
		_pMartFormat->AddElement(ID_FORMAT_SUPPLIER_NAME, Osp::Graphics::Rectangle(10, 15, 780, 35), 34, Color::COLOR_WHITE, Color::COLOR_WHITE);
		_pMartFormat->AddElement(ID_FORMAT_SUPPLIER_DESCRIPTION, Osp::Graphics::Rectangle(10, 65, 780, 85), 30, Color::COLOR_YELLOW, Color::COLOR_YELLOW);
	}

	SynchronizeUi();
}
