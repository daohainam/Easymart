/*
 * Product.h
 *
 *  Created on: Jul 24, 2010
 *      Author: Dao Hai Nam
 */

#ifndef PRODUCT_H_
#define PRODUCT_H_

#include <FBase.h>
#include <FGraphics.h>
#include "DataObject.h"

using namespace Osp::Base;
using namespace Osp::Graphics;

class Product: public MartObject {
	String _categoryId;
	String _manufacturer;
	String _description;
	double _price;
	Bitmap* _pThumb;
	String _thumbId;
	bool _thumbRequested;
	int _reviewCount;
	double _reviewScore;

public:
	Product();
	virtual ~Product();
    int getReviewCount() const
    {
        return _reviewCount;
    }

    double getReviewScore() const
    {
        return _reviewScore;
    }

    void setReviewCount(int reviewCount)
    {
        this->_reviewCount = reviewCount;
    }

    void setReviewScore(double reviewScore)
    {
        this->_reviewScore = reviewScore;
    }

    String getCategoryId() const
    {
        return _categoryId;
    }

    void setCategoryId(String _categoryId)
    {
        this->_categoryId = _categoryId;
    }

    result Construct(MartObject* pParent) {
		this->setParent(pParent);

		return E_SUCCESS;
	}

    String getDescription() const
    {
        return _description;
    }

    String getManufacturer() const
    {
        return _manufacturer;
    }

    double getPrice() const
    {
        return _price;
    }

    void setDescription(String _description)
    {
        this->_description = _description;
    }

    void setManufacturer(String _manufacturer)
    {
        this->_manufacturer = _manufacturer;
    }

    void setPrice(double _price)
    {
        this->_price = _price;
    }

    Bitmap *getThumb() const
    {
        return _pThumb;
    }

    void setThumb(Bitmap *pThumb)
    {
        this->_pThumb = pThumb;
    }

    String getThumbId() const
    {
        return _thumbId;
    }

    void setThumbId(String thumbId)
    {
        this->_thumbId = thumbId;
    }

    bool getThumbRequested() const
    {
        return _thumbRequested;
    }

    void setThumbRequested(bool thumbRequested)
    {
        this->_thumbRequested = thumbRequested;
    }

    void Construct() {
	}

    Product &operator=(const Product &p) {
		if (this == &p)
			return *this;

		this->_objectId = p._objectId;
		this->_displayName = p._displayName;
		this->_parent = p._parent;

		this->_categoryId = p._categoryId;
		this->_manufacturer = p._manufacturer;
		this->_description = p._description;
		this->_price = p._price;
		this->_thumbId = p._thumbId;
		this->_thumbRequested = p._thumbRequested;
		this->_reviewCount = p._reviewCount;
		this->_reviewScore = p._reviewScore;

		Bitmap* pThumb = new Bitmap();
		pThumb->Construct(*(p._pThumb), Rectangle(0, 0, p._pThumb->GetWidth(), p._pThumb->GetHeight()));
		this->_pThumb = pThumb;

		return *this;
	}
};

#endif /* PRODUCT_H_ */
