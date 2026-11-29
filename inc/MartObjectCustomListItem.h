/*
 * MartObjectCustomListItem.h
 *
 *  Created on: Aug 6, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTOBJECTCUSTOMLISTITEM_H_
#define MARTOBJECTCUSTOMLISTITEM_H_

#include <FBase.h>
#include <FUi.h>
#include "Category.h"
#include "Product.h"

using namespace Osp::Base;
using namespace Osp::Ui::Controls;

class MartObjectCustomListItem:
	public CustomListItem {

	MartObject* _pMartObject;
public:
	MartObjectCustomListItem();
	virtual ~MartObjectCustomListItem();

    MartObject *getMartObject() const
    {
        return _pMartObject;
    }

    void setMartObject(MartObject *pMartObject)
    {
    	_pMartObject = pMartObject;
    }

};

#endif /* MARTOBJECTCUSTOMLISTITEM_H_ */
