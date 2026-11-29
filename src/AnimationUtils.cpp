/*
 * AnimationUtils.cpp
 *
 *  Created on: Aug 2, 2010
 *      Author: Dao Hai Nam
 */

#include "AnimationUtils.h"

 Animation* AnimationUtils::CreateWaitingAnimationN(int x, int y, int width, int height)
 {
	    // Create Bitmaps
	    Bitmap* pBitmap1 = GetBitmapN(L"/Res/process1.png");
	    Bitmap* pBitmap2 = GetBitmapN(L"/Res/process2.png");
	    Bitmap* pBitmap3 = GetBitmapN(L"/Res/process3.png");
	    Bitmap* pBitmap4 = GetBitmapN(L"/Res/process4.png");

	    // Create AnimationFrames
	    AnimationFrame* pAniFrame1 = new AnimationFrame(*pBitmap1, 100) ;
	    AnimationFrame* pAniFrame2 = new AnimationFrame(*pBitmap2, 100) ;
	    AnimationFrame* pAniFrame3 = new AnimationFrame(*pBitmap3, 100) ;
	    AnimationFrame* pAniFrame4 = new AnimationFrame(*pBitmap4, 100) ;

	    // Deallocate Bitmaps
	    delete pBitmap1;
	    delete pBitmap2;
	    delete pBitmap3;
	    delete pBitmap4;

	    ArrayList animationFrameList;
	    animationFrameList.Construct();
	    animationFrameList.Add(*pAniFrame1);
	    animationFrameList.Add(*pAniFrame2);
	    animationFrameList.Add(*pAniFrame3);
	    animationFrameList.Add(*pAniFrame4);

	    // Create an Animation
	    Animation* pAnimation = new Animation();
	    pAnimation->Construct(Rectangle(x, y, width, height), animationFrameList);
	    pAnimation->SetRepeatCount(Integer::VALUE_MAX);

	    return pAnimation;
 }


 Bitmap* AnimationUtils::GetBitmapN(String path, int width, int height)
 {
     Image *pImage = new Image();
     result r = pImage->Construct();
     if (IsFailed(r)) return NULL;

     //Decode the image
     Bitmap* pBitmap = pImage->DecodeN(path, BITMAP_PIXEL_FORMAT_RGB565, width, height);

     return pBitmap;
 }
