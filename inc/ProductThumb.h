/*
 * ProductThumb.h
 *
 *  Created on: Aug 5, 2010
 *      Author: Dao Hai Nam
 */

#ifndef PRODUCTTHUMB_H_
#define PRODUCTTHUMB_H_

#include <FBase.h>
#include <FGraphics.h>

using namespace Osp::Base;
using namespace Osp::Graphics;

class ProductThumb: public Object {
	String _imageId;
	Bitmap* _thumb;

public:
	ProductThumb();
	virtual ~ProductThumb();

    String getImageId() const
    {
        return _imageId;
    }

    Bitmap *getThumb() const
    {
        return _thumb;
    }

    void setImageId(const String imageId)
    {
        this->_imageId = imageId;
    }

    void setThumb(Bitmap *thumb)
    {
        this->_thumb = thumb;
    }

};

#endif /* PRODUCTTHUMB_H_ */
