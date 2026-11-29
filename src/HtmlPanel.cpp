/*
 * HtmlPanel.cpp
 *
 *  Created on: Aug 9, 2010
 *      Author: Dao Hai Nam
 */

#include "HtmlPanel.h"

HtmlPanel::HtmlPanel() {
	_pFont = null;
}

HtmlPanel::~HtmlPanel() {
	// TODO Auto-generated destructor stub
	if (_pFont)
		delete _pFont;
}

void HtmlPanel::UpdatePanel()
{
    StringDrawer::PrepareString(_text, *_pFont, this->GetSize(), _preparedDrawString);
    //AppLog("PrepareString: %S", _text.GetPointer());

    if (_preparedDrawString.Size.width > 0 && _preparedDrawString.Size.height > 0)
    	this->SetSize(_preparedDrawString.Size);
}

result HtmlPanel::OnDraw (void)
{
	Panel::OnDraw();

	/*
	Osp::Base::Collection::IList* fontList = Osp::Graphics::Font::GetSystemFontListN();
	for (int i = 0; i < fontList->GetCount(); i++)
		AppLog("FONT: %S", static_cast<String*>(fontList->GetAt(i))->GetPointer());
	fontList->RemoveAll(true);
	*/
	result r = E_SUCCESS;

	Canvas* pCanvas = GetCanvasN();

	//PreparedDrawString preparedDrawString;

    //StringDrawer::PrepareString(_text, *_pFont, this->GetSize(), preparedDrawString);
    //AppLog("DrawPreparedString");
	pCanvas->Clear();
	StringDrawer::DrawPreparedString(*pCanvas, *_pFont, 0, 0, _preparedDrawString);

	delete pCanvas;

	return r;
}

result HtmlPanel::OnInitializing (void)
{
	SetText(L"");

	return E_SUCCESS;
}

