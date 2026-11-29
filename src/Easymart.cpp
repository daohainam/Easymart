/**
 * Name        : Easymart
 * Version     : 
 * Vendor      : Dao Hai Nam
 * Description : 
 */


#include "Easymart.h"


Easymart::Easymart()
{
}

Easymart::~Easymart()
{
}

Application*
Easymart::CreateInstance(void)
{
	// Create the instance through the constructor.
	return new Easymart();
}

bool
Easymart::OnAppInitializing(AppRegistry& appRegistry)
{
	AppLog("OnAppInitializing");
	// TODO:
	// Initialize UI resources and application specific data.
	// The application's permanent data and context can be obtained from the appRegistry.
	//
	// If this method is successful, return true; otherwise, return false.
	// If this method returns false, the application will be terminated.

	// Uncomment the following statement to listen to the screen on/off events.
	//PowerManager::SetScreenEventListener(*this);

//	MartRegistry *mreg = MartRegistry::GetInstance();
//	Mart* demoMart = new Mart();
//	demoMart->Construct(0, L"EasyMart demo site", L"This is a pre-registered site for local testing", L"%01.0f VND", L"VND", L"http://localhost:8000/", L"http://localhost:8000/easymart.php", L"http://localhost:8000/easymart.php", L"http://localhost:8000/easymart.php", L"http://localhost:8000/easymart.php", PaymentMethod::COLLECT_ON_DELIVERY.getId(), ShippingMethod::FLAT_RATE.getId());
//	mreg->Register(*demoMart);

    // Create a form
	//	MainForm *pMainForm = new MainForm();
	//	pMainForm->Initialize();
	this->_pMartSelectionForm = new MartSelectionForm();
	this->_pMartSelectionForm->Initialize();

	this->_pConnectForm = null;
	this->_pCategoryForm = null;
	this->_pProductDetailsForm = null;
	this->_pCartContentForm = null;
	this->_pCheckoutForm = null;
	this->_pConfirmForm = null;
	this->_pPaymentForm = null;
	this->_pShippingMethodForm = null;
	this->_pAuthenticationDataForm = null;
	this->_pUpdateItemQuantityForm = null;

	_navigationHistory.Construct(10);

	// Add the form to the frame
	Frame *pFrame = GetAppFrame()->GetFrame();
	pFrame->AddControl(*_pMartSelectionForm);
//	pFrame->AddControl(*_pConnectForm);
//	pFrame->AddControl(*_pCategoryForm);
//	pFrame->AddControl(*_pProductDetailsForm);
//	pFrame->AddControl(*_pCartContentForm);
//	pFrame->AddControl(*_pCheckoutForm);
//	pFrame->AddControl(*_pConfirmForm);
//	pFrame->AddControl(*_pPaymentForm);
//	pFrame->AddControl(*_pShippingMethodForm);
//	pFrame->AddControl(*_pAuthenticationDataForm);
//	pFrame->AddControl(*_pUpdateItemQuantityForm);

	// Set the current form
	_pMartSelectionForm->SynchronizeUi();
	pFrame->SetCurrentForm(*_pMartSelectionForm);

	// Draw and Show the form
	_pMartSelectionForm->Draw();
	_pMartSelectionForm->Show();

	AppLog("Done OnAppInitializing");

	return true;
}

bool
Easymart::OnAppTerminating(AppRegistry& appRegistry, bool forcedTermination)
{
	// TODO:
	// Deallocate resources allocated by this application for termination.
	// The application's permanent data and context can be saved via appRegistry.

	return true;
}

void
Easymart::OnForeground(void)
{
	// TODO:
	// Start or resume drawing when the application is moved to the foreground.
}

void
Easymart::OnBackground(void)
{
	// TODO:
	// Stop drawing when the application is moved to the background.
}

void
Easymart::OnLowMemory(void)
{
	// TODO:
	// Free unused resources or close the application.
}

void
Easymart::OnBatteryLevelChanged(BatteryLevel batteryLevel)
{
	// TODO:
	// Handle any changes in battery level here.
	// Stop using multimedia features(camera, mp3 etc.) if the battery level is CRITICAL.
}

void
Easymart::OnScreenOn (void)
{
	// TODO:
	// Get the released resources or resume the operations that were paused or stopped in OnScreenOff().
}

void
Easymart::OnScreenOff (void)
{
	// TODO:
	//  Unless there is a strong reason to do otherwise, release resources (such as 3D, media, and sensors) to allow the device to enter the sleep mode to save the battery.
	// Invoking a lengthy asynchronous method within this listener method can be risky, because it is not guaranteed to invoke a callback before the device enters the sleep mode.
	// Similarly, do not perform lengthy operations in this listener method. Any operation must be a quick one.
}

void Easymart::OnUserEventReceivedN (RequestId requestId, IList *pArgs)
{
	Frame *pFrame;

	//if(!pArgs) return;

	if (requestId == AppRequests::CLEAR_HISTORY)
	{
		if (_navigationHistory.GetCount() > 0)
		{
			_navigationHistory.RemoveAll();
		}
	}

	if (requestId == AppRequests::GO_BACK)
	{
		if (_navigationHistory.GetCount() > 0)
		{
			RequestId previousForm;

			if (_navigationHistory.Pop(previousForm) == E_SUCCESS)
			{
				requestId = previousForm;
			}
			else
			{
				AppLog("Error accessing history");

				return;
			}
		}
		else
		{
			AppLog("Could not go back because history is empty");

			return;
		}
	}
	else
	{
		/*
		if (_navigationHistory.GetCount() >= 10)
		{
		}
		*/
		_navigationHistory.Push(_currentForm);
	}

	_currentForm = requestId;

	pFrame = GetAppFrame()->GetFrame();
	switch (requestId)
	{
	case AppRequests::SHOW_CONNECT_FORM:
		if (_pConnectForm == null)
		{
			this->_pConnectForm = new MartConnectForm();
			this->_pConnectForm->Initialize();

			pFrame->AddControl(*_pConnectForm);
		}

		_pConnectForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pConnectForm);
		_pConnectForm->Draw();
		_pConnectForm->Show();
		break;
	case AppRequests::SHOW_CATEGORY_FORM:
		if (this->_pCategoryForm == null)
		{
			this->_pCategoryForm = new CategoryForm();
			this->_pCategoryForm->Initialize();

			pFrame->AddControl(*_pCategoryForm);
		}

		_pCategoryForm->ResetCurrentCategory();
		_pCategoryForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pCategoryForm);
		_pCategoryForm->Draw();
		_pCategoryForm->Show();
		break;
	case AppRequests::SHOW_CATEGORY_FORM_WITHOUT_SYNC:
		if (this->_pCategoryForm == null)
		{
			this->_pCategoryForm = new CategoryForm();
			this->_pCategoryForm->Initialize();

			pFrame->AddControl(*_pCategoryForm);
		}
		_pCategoryForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pCategoryForm);
		_pCategoryForm->Draw();
		_pCategoryForm->Show();
		break;
	case AppRequests::SHOW_MART_SELECTION_FORM:
		if (_pMartSelectionForm == null)
		{
			this->_pMartSelectionForm = new MartSelectionForm();
			this->_pMartSelectionForm->Initialize();

			pFrame->AddControl(*_pMartSelectionForm);
		}

		pFrame->SetCurrentForm(*_pMartSelectionForm);
		_pMartSelectionForm->Draw();
		_pMartSelectionForm->Show();
		break;
	case AppRequests::SHOW_PRODUCT_DETAILS_FORM:
		if (_pProductDetailsForm == null)
		{
			this->_pProductDetailsForm = new ProductDetailsForm();
			this->_pProductDetailsForm->Initialize();

			pFrame->AddControl(*_pProductDetailsForm);
		}

		_pProductDetailsForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pProductDetailsForm);
		_pProductDetailsForm->Draw();
		_pProductDetailsForm->Show();
		break;
	case AppRequests::SHOW_CART_CONTENT_FORM:
		if (_pCartContentForm == null)
		{
			this->_pCartContentForm = new CartContentForm();
			this->_pCartContentForm->Initialize();

			pFrame->AddControl(*_pCartContentForm);
		}

		_pCartContentForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pCartContentForm);
		_pCartContentForm->Draw();
		_pCartContentForm->Show();
		break;
	case AppRequests::SHOW_CHECKOUT_FORM:
		if (_pCheckoutForm == null)
		{
			this->_pCheckoutForm = new CheckoutForm();
			this->_pCheckoutForm->Initialize();

			pFrame->AddControl(*_pCheckoutForm);
		}

		_pCheckoutForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pCheckoutForm);
		_pCheckoutForm->Draw();
		_pCheckoutForm->Show();
		break;
	case AppRequests::SHOW_CONFIRM_FORM:
		if (_pConfirmForm == null)
		{
			this->_pConfirmForm = new ConfirmForm();
			this->_pConfirmForm->Initialize();

			pFrame->AddControl(*_pConfirmForm);
		}

		_pConfirmForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pConfirmForm);
		_pConfirmForm->Draw();
		_pConfirmForm->Show();
		break;
	case AppRequests::SHOW_PAYMENT_METHOD_FORM:
		if (_pPaymentForm == null)
		{
			this->_pPaymentForm = new PaymentForm();
			this->_pPaymentForm->Initialize();

			pFrame->AddControl(*_pPaymentForm);
		}

		_pPaymentForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pPaymentForm);
		_pPaymentForm->Draw();
		_pPaymentForm->Show();
		break;
	case AppRequests::SHOW_SHIPPING_METHOD_FORM:
		if (_pShippingMethodForm == null)
		{
			this->_pShippingMethodForm = new ShippingForm();
			this->_pShippingMethodForm->Initialize();

			pFrame->AddControl(*_pShippingMethodForm);
		}

		_pShippingMethodForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pShippingMethodForm);
		_pShippingMethodForm->Draw();
		_pShippingMethodForm->Show();
		break;
	case AppRequests::SHOW_LOGIN_FORM:
		if (_pAuthenticationDataForm == null)
		{
			this->_pAuthenticationDataForm = new AuthenticationDataForm();
			this->_pAuthenticationDataForm->Initialize();

			pFrame->AddControl(*_pAuthenticationDataForm);
		}

		_pAuthenticationDataForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pAuthenticationDataForm);
		_pAuthenticationDataForm->Draw();
		_pAuthenticationDataForm->Show();
		break;
	case AppRequests::SHOW_UPDATE_CART_ITEM_QUANTITY_FORM:
		if (_pUpdateItemQuantityForm == null)
		{
			this->_pUpdateItemQuantityForm = new UpdateItemQuantityForm();
			this->_pUpdateItemQuantityForm->Initialize();

			pFrame->AddControl(*_pUpdateItemQuantityForm);
		}

		_pUpdateItemQuantityForm->SynchronizeUi();
		pFrame->SetCurrentForm(*_pUpdateItemQuantityForm);
		_pUpdateItemQuantityForm->Draw();
		_pUpdateItemQuantityForm->Show();
		break;
	}

	//Integer * tabindex = static_cast<Integer *>(pArgs->GetAt(0));

	pArgs->RemoveAll(true);
	delete pArgs;
}

