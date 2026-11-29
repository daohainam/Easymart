/*
 * RatingPainter.h
 *
 *  Created on: Nov 26, 2010
 *      Author: Dao Hai Nam
 */

#ifndef RATINGPAINTER_H_
#define RATINGPAINTER_H_

#include <FBase.h>
#include <FUi.h>
#include "AnimationUtils.h"

using namespace Osp::Base;
using namespace Osp::Graphics;
using namespace Osp::Media;

class RatingPainter {
	static Bitmap* _starFull;
	static Bitmap* _starHalf;
	static Bitmap* _starNone;

public:
	result static Paint(Canvas &canvas, int currentScore, int maxScore);
};

#endif /* RATINGPAINTER_H_ */
