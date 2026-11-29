/*
 * HtmlPanel.h
 *
 *  Created on: Aug 9, 2010
 *      Author: Dao Hai Nam
 */

#ifndef HTMLPANEL_H_
#define HTMLPANEL_H_

#include <FBase.h>
#include <FUi.h>
#include "StringDrawer.h"

using namespace Osp::Base;
using namespace Osp::Base::Utility;
using namespace Osp::Graphics;
using namespace Osp::Media;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class HtmlPanel: public Panel {
	String _text;
	Color _color;
	Font* _pFont;
	PreparedDrawString _preparedDrawString;

	void UpdatePanel();
public:
	HtmlPanel();
	virtual ~HtmlPanel();

    result Construct(const Osp::Graphics::Rectangle &rect, GroupStyle groupStyle, Font *pFont)
	{
		result r = Panel::Construct(rect, groupStyle);

		if (IsFailed(r))
			return r;

		_text = L"";
		_color = Color::COLOR_WHITE;
		_pFont = pFont;

		return E_SUCCESS;
	}

    virtual result OnDraw (void);
    virtual result OnInitializing (void);

    String GetText() const
    {
        return _text;
    }

    void SetText(String text)
    {
        this->_text = text;

        UpdatePanel();
    }

    Color GetTextColor (void) const
	{
    	return _color;
	}
    void SetTextColor (Color &color)
    {
    	_color = color;
    }

};

#endif /* HTMLPANEL_H_ */
