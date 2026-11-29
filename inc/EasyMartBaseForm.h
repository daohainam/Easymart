/*
 * EasyMartBaseForm.h
 *
 *  Created on: Nov 18, 2010
 *      Author: Dao Hai Nam
 */

#ifndef EASYMARTBASEFORM_H_
#define EASYMARTBASEFORM_H_

#include <FBase.h>
#include <FMedia.h>
#include <FUi.h>
#include <FGraphics.h>

using namespace Osp::Base;
using namespace Osp::Graphics;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;
using namespace Osp::Media;

class EasyMartBaseForm:
	public Osp::Ui::Controls::Form,
	public IOrientationEventListener
{

	Bitmap* _pBackgroundBitmapLanscape;
	Bitmap* _pBackgroundBitmapPortrait;

protected:
	virtual void LoadBackground();
	virtual void PaintBackground()
	{
		Canvas* pCanvas = GetCanvasN();

		if(pCanvas != null)
		{
			Rectangle rt = GetClientAreaBounds();
			if (GetOrientationStatus() == ORIENTATION_STATUS_PORTRAIT)
			{
				pCanvas->DrawBitmap(Rectangle(rt.x, rt.y, rt.width, rt.height),* _pBackgroundBitmapPortrait);
			}
			else
			{
				pCanvas->DrawBitmap(Rectangle(rt.x, rt.y, rt.width, rt.height),* _pBackgroundBitmapLanscape);
			}
			delete pCanvas;
		}
	}

public:
	EasyMartBaseForm();
	virtual ~EasyMartBaseForm();

	virtual result OnInitializing(void);
	virtual void OnOrientationChanged(const Control& source, OrientationStatus orientationStatus);

	result OnDraw(void);
};

#endif /* EASYMARTBASEFORM_H_ */
