/*
 * Rating.cpp
 *
 *  Created on: Aug 8, 2010
 *      Author: Dao Hai Nam
 */

#include "Rating.h"

Rating::Rating() {
	this->_currentScore = 0;
	this->_maxScore = 0;
	this->_ratingCount = 0;
}

Rating::~Rating() {
	// TODO Auto-generated destructor stub
}

result Rating::OnDraw (void)
{
	result r = E_SUCCESS;

	Canvas* pCanvas = GetCanvasN();
	if (pCanvas)
	{
//		Rectangle bounds = pCanvas->GetBounds();
//		int cellWidth = (bounds.width / 5);
//		int x, y;
//		if (cellWidth <= 16)
//			x = 0;
//		else
//			x = (cellWidth - 16) / 2;
//		y = (bounds.height - 16) / 2;
//
//		AppAssert(_currentScore >= 0 && _currentScore <= _maxScore);
//		int n = _maxScore > 0 ? (_currentScore * 100) / _maxScore : 0;
//
//		pCanvas->DrawBitmap(Rectangle(x, y, 16, 16), (n == 0) ? *_starNone : ((n >= 20) ? *_starFull : *_starHalf));
//		x += cellWidth;
//		pCanvas->DrawBitmap(Rectangle(x, y, 16, 16), (n <= 20) ? *_starNone : ((n >= 40) ? *_starFull : *_starHalf));
//		x += cellWidth;
//		pCanvas->DrawBitmap(Rectangle(x, y, 16, 16), (n <= 40) ? *_starNone : ((n >= 60) ? *_starFull : *_starHalf));
//		x += cellWidth;
//		pCanvas->DrawBitmap(Rectangle(x, y, 16, 16), (n <= 60) ? *_starNone : ((n >= 80) ? *_starFull : *_starHalf));
//		x += cellWidth;
//		pCanvas->DrawBitmap(Rectangle(x, y, 16, 16), (n <= 80) ? *_starNone : ((n >= 100) ? *_starFull : *_starHalf));
		RatingPainter::Paint(*pCanvas, _currentScore, _maxScore);

		delete pCanvas;
	}
	else
		r = GetLastResult();

	return r;
}
