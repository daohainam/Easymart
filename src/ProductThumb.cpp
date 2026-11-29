/*
 * ProductThumb.cpp
 *
 *  Created on: Aug 5, 2010
 *      Author: Dao Hai Nam
 */

#include "ProductThumb.h"

ProductThumb::ProductThumb() {
	_thumb = null;
}

ProductThumb::~ProductThumb() {
	if (_thumb)
		delete _thumb;
}
