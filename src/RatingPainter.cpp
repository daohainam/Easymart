/*
 * RatingPainter.cpp
 *
 *  Created on: Nov 26, 2010
 *      Author: Dao Hai Nam
 */

#include "RatingPainter.h"

Bitmap* RatingPainter::_starFull = null;
Bitmap* RatingPainter::_starHalf = null;
Bitmap* RatingPainter::_starNone = null;

result RatingPainter::Paint(Canvas &canvas, int currentScore, int maxScore)
{
	result r = E_SUCCESS;

	AppAssert(currentScore >= 0 && currentScore <= maxScore);

	if (!_starFull)
		_starFull = AnimationUtils::GetBitmapN(L"/Res/star_full.png");
	if (!_starHalf)
		_starHalf = AnimationUtils::GetBitmapN(L"/Res/star_half.png");
	if (!_starNone)
		_starNone = AnimationUtils::GetBitmapN(L"/Res/star_none.png");

	Rectangle bounds = canvas.GetBounds();
	int cellWidth = (bounds.width / 5);
	int x, y;
	if (cellWidth <= 16)
		x = 0;
	else
		x = (cellWidth - 16) / 2;
	y = (bounds.height - 16) / 2;

	int n = maxScore > 0 ? (currentScore * 100) / maxScore : 0;

	canvas.DrawBitmap(Rectangle(x, y, 16, 16), (n == 0) ? *_starNone : ((n >= 20) ? *_starFull : *_starHalf));
	x += cellWidth;
	canvas.DrawBitmap(Rectangle(x, y, 16, 16), (n <= 20) ? *_starNone : ((n >= 40) ? *_starFull : *_starHalf));
	x += cellWidth;
	canvas.DrawBitmap(Rectangle(x, y, 16, 16), (n <= 40) ? *_starNone : ((n >= 60) ? *_starFull : *_starHalf));
	x += cellWidth;
	canvas.DrawBitmap(Rectangle(x, y, 16, 16), (n <= 60) ? *_starNone : ((n >= 80) ? *_starFull : *_starHalf));
	x += cellWidth;
	canvas.DrawBitmap(Rectangle(x, y, 16, 16), (n <= 80) ? *_starNone : ((n >= 100) ? *_starFull : *_starHalf));

	return r;
}

