/*
 * Product.cpp
 *
 *  Created on: Jul 24, 2010
 *      Author: Dao Hai Nam
 */

#include "Product.h"

Product::Product() {
	setType(MART_OBJECT_PRODUCT);
	_reviewCount = 0;
	_reviewScore = 0.0;
	_pThumb = null;
}

Product::~Product() {
	// TODO Auto-generated destructor stub
}
