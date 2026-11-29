/*
 * Rating.h
 *
 *  Created on: Aug 8, 2010
 *      Author: Dao Hai Nam
 */

#ifndef RATING_H_
#define RATING_H_

#include <FBase.h>
#include <FUi.h>
#include "RatingPainter.h"

using namespace Osp::Base;
using namespace Osp::Graphics;
using namespace Osp::Media;
using namespace Osp::Ui;
using namespace Osp::Ui::Controls;

class Rating: public Panel {
	int _maxScore;
	int _currentScore;
	int _ratingCount;
public:
	Rating();
	virtual ~Rating();

	virtual result OnDraw (void);

	result Construct(const Osp::Graphics::Rectangle &rect, GroupStyle groupStyle=GROUP_STYLE_NONE)
	{
		result r = Panel::Construct(rect, groupStyle);

		if (IsFailed(r))
			return r;

		return E_SUCCESS;
	}

    int getCurrentScore() const
    {
        return _currentScore;
    }

    int getMaxScore() const
    {
        return _maxScore;
    }

    int getRatingCount() const
    {
        return _ratingCount;
    }

    void setCurrentScore(int currentScore)
    {
    	if (currentScore > _maxScore)
    		currentScore = _maxScore;

    	if (currentScore < 0)
    		currentScore = 0;

        this->_currentScore = currentScore;
    }

    void setMaxScore(int maxScore)
    {
    	if (_currentScore > maxScore)
    		_currentScore = maxScore;

    	this->_maxScore = maxScore;
    }

    void setRatingCount(int ratingCount)
    {
        this->_ratingCount = ratingCount;
    }

};

#endif /* RATING_H_ */
