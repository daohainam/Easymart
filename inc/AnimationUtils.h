/*
 * AnimationUtils.h
 *
 *  Created on: Aug 2, 2010
 *      Author: Dao Hai Nam
 */

#ifndef ANIMATIONUTILS_H_
#define ANIMATIONUTILS_H_

#include <FUi.h>
#include <FBase.h>
#include <FGraphics.h>
#include <FMedia.h>

using namespace Osp::Base;
using namespace Osp::Base::Collection;
using namespace Osp::Ui::Controls;
using namespace Osp::Graphics;
using namespace Osp::Media;

class AnimationUtils {
public:
	static Bitmap* GetBitmapN(String path, int width, int height);
	static Bitmap* GetBitmapN(String path)
	{
		return GetBitmapN(path, 24, 24);
	}

	static Animation* CreateWaitingAnimationN()
	{
		return CreateWaitingAnimationN(30, 70, 32, 32);
	}

	static Animation* CreateWaitingAnimationN(int x, int y)
	{
		return CreateWaitingAnimationN(x, y, 32, 32);
	}

	static Animation* CreateWaitingAnimationN(int x, int y, int width, int height);
};

#endif /* ANIMATIONUTILS_H_ */
