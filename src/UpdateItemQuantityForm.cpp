
#include "UpdateItemQuantityForm.h"

using namespace Osp::Base;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;


UpdateItemQuantityForm::UpdateItemQuantityForm(void)
{
}

UpdateItemQuantityForm::~UpdateItemQuantityForm(void)
{
}

bool UpdateItemQuantityForm::Initialize()
{
	AppLog("Construct IDF_UPDATE_ITEM_QUANTITY_FORM");
	this->Construct(L"IDF_UPDATE_ITEM_QUANTITY_FORM");

	return true;
}

result UpdateItemQuantityForm::SynchronizeUi()
{
	Cart* pCart = ServiceManager::getInstance()->getCart();
	AppAssert(pCart);

	Label* pProductImage = static_cast<Label *>(GetControl(L"IDC_PRODUCT_IMAGE", true));

	CartItem* pCartItem = ServiceManager::getInstance()->getUpdatingCartItem();

	if (pCartItem && pCartItem->getProduct()->getThumb())
	{
//		Bitmap* pNewThumb = new Bitmap;
//		pNewThumb->Construct(*pCartItem->getProduct()->getThumb(), Rectangle(0, 0, pCartItem->getProduct()->getThumb()->GetWidth(), pCartItem->getProduct()->getThumb()->GetHeight()));
		pProductImage->SetBackgroundBitmap(*(pCartItem->getProduct()->getThumb()));
	}

	Label* pProductName = static_cast<Label *>(GetControl(L"IDC_PRODUCT_NAME", true));
	pProductName->SetText(pCartItem->getProduct()->getDisplayName());

	String count;
	count.Format(2, L"%i", pCartItem->getCount());
	EditField* pQuantityEdit = static_cast<EditField*>(GetControl(L"IDC_QUANTITY_EDIT", true));
	pQuantityEdit->SetText(count);

	updateRemoveNoteVisibility(pCartItem->getCount() == 0);

	Draw();
	Show();

	return E_SUCCESS;
}

result UpdateItemQuantityForm::OnInitializing(void)
{
	AppLog("Init UpdateItemQuantityForm");

	result r = EasyMartBaseForm::OnInitializing();

	Color background(0xFF, 0xFF, 0xFF, 0x30);

	// TODO: Add your initialization code here
	Button* pIncButton = static_cast<Button *>(GetControl(L"IDC_INC_1_BUTTON", true));
	pIncButton->SetActionId(ID_INC_1_QUANTITY);
	pIncButton->AddActionEventListener(*this);

	Button* pDecButton = static_cast<Button *>(GetControl(L"IDC_DEC_1_BUTTON", true));
	pDecButton->SetActionId(ID_DEC_1_QUANTITY);
	pDecButton->AddActionEventListener(*this);

	_pRating = new Rating;
	_pRating->Construct(Osp::Graphics::Rectangle(20, 130, 100, 30), GROUP_STYLE_NONE);
	_pRating->setMaxScore(10);
	_pRating->SetBackgroundColor(background);
	this->AddControl(*_pRating);

	EditField* pQuantityEdit = static_cast<EditField*>(GetControl(L"IDC_QUANTITY_EDIT", true));
	pQuantityEdit->SetInputModeCategory(EDIT_INPUTMODE_NUMERIC, true);

	SetSoftkeyEnabled(SOFTKEY_0, true);
	SetSoftkeyActionId(SOFTKEY_0, ID_UPDATE_QUANTITY);
	AddSoftkeyActionListener(SOFTKEY_0, *this);

	SetSoftkeyEnabled(SOFTKEY_1, true);
	SetSoftkeyActionId(SOFTKEY_1, ID_GO_BACK);
	AddSoftkeyActionListener(SOFTKEY_1, *this);

	return r;
}

result UpdateItemQuantityForm::OnTerminating(void)
{
	result r = E_SUCCESS;

	// TODO: Add your termination code here

	return r;
}

void UpdateItemQuantityForm::OnActionPerformed(const Osp::Ui::Control& source, int actionId)
{
	Cart* pCart = ServiceManager::getInstance()->getCart();
	CartItem* pCartItem = ServiceManager::getInstance()->getUpdatingCartItem();
	AppAssert(pCartItem);

	if (actionId == ID_GO_BACK)
	{
		ShowForm(GO_BACK);
	}
	else if (actionId == ID_UPDATE_QUANTITY)
	{
		EditField* pQuantityEdit = static_cast<EditField*>(GetControl(L"IDC_QUANTITY_EDIT", true));
		int count;

		if (Integer::Parse(pQuantityEdit->GetText(), count) == E_SUCCESS)
		{
			if (count > 0)
			{
				pCartItem->setCount(count);
			}
			else
			{
				pCart->Remove(pCartItem->getProduct()->getObjectId());
//				MessageBox msg;
//				msg.Construct(L"", L"Remove this item?", MSGBOX_STYLE_YESNOCANCEL);
			}
		}

		ShowForm(GO_BACK);
	}
	else if (actionId == ID_INC_1_QUANTITY)
	{
		if (pCartItem->getCount() < 99)
		{
			pCartItem->setCount(pCartItem->getCount() + 1);

			String count;
			count.Format(3, L"%i", pCartItem->getCount());
			EditField* pQuantityEdit = static_cast<EditField*>(GetControl(L"IDC_QUANTITY_EDIT", true));
			pQuantityEdit->SetText(count);
			pQuantityEdit->Draw();
			pQuantityEdit->Show();

			updateRemoveNoteVisibility(pCartItem->getCount() == 0);
		}
	}
	else if (actionId == ID_DEC_1_QUANTITY)
	{
		if (pCartItem->getCount() > 0)
		{
			pCartItem->setCount(pCartItem->getCount() - 1);

			String count;
			count.Format(3, L"%i", pCartItem->getCount());
			EditField* pQuantityEdit = static_cast<EditField*>(GetControl(L"IDC_QUANTITY_EDIT", true));
			pQuantityEdit->SetText(count);
			pQuantityEdit->Draw();
			pQuantityEdit->Show();

			updateRemoveNoteVisibility(pCartItem->getCount() == 0);
		}
	}
}


