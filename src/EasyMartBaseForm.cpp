/*
 * EasyMartBaseForm.cpp
 *
 *  Created on: Nov 18, 2010
 *      Author: Dao Hai Nam
 */

#include "EasyMartBaseForm.h"

EasyMartBaseForm::EasyMartBaseForm() {
	// TODO Auto-generated constructor stub
	_pBackgroundBitmapPortrait = null;
	_pBackgroundBitmapLanscape = null;
}

EasyMartBaseForm::~EasyMartBaseForm() {
	// TODO Auto-generated destructor stub
}

void EasyMartBaseForm::LoadBackground()
{
	Image image;
	image.Construct();
	_pBackgroundBitmapLanscape = image.DecodeN(L"/Res/background_800x480.png", BITMAP_PIXEL_FORMAT_RGB565);
	_pBackgroundBitmapPortrait = image.DecodeN(L"/Res/background_480x800.png", BITMAP_PIXEL_FORMAT_RGB565);
	//delete pBackgroundBitmap;
}

result EasyMartBaseForm::OnInitializing(void)
{
	//AppLog("EasyMartBaseForm::OnInitializing");

	LoadBackground();

	return E_SUCCESS;
}

result EasyMartBaseForm::OnDraw(void)
{
	PaintBackground();

	return E_SUCCESS;
}

void EasyMartBaseForm::OnOrientationChanged(const Control& source, OrientationStatus orientationStatus)
{
//    int width, height;
//    width=this->GetCanvasN()->GetBounds().width;
//    height=this->GetCanvasN()->GetBounds().height;
//
//    SlidableList* pCategoryList = static_cast<SlidableList *>(GetControl(L"IDC_CATEGORY_LIST"));
//
//    pCategoryList->SetBounds(0,0,width,height);
//    pCategoryList->SetSize(width, height);

    Draw();
    Show();

}
