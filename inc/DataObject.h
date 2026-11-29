/*
 * MartObject.h
 *
 *  Created on: Jul 24, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTOBJECT_H_
#define MARTOBJECT_H_

#include <FBase.h>

using namespace Osp::Base;

enum MartObjectTypes
{
	MART_OBJECT_CATEGORY,
	MART_OBJECT_PRODUCT
};

class MartObject: public Object {
protected:
	MartObject* _parent;
	String _objectId;
	String _displayName;
	MartObjectTypes _type;

    void setType(MartObjectTypes _type)
    {
        this->_type = _type;
    }

public:

	MartObject();
	virtual ~MartObject();

    String getDisplayName() const
    {
        return _displayName;
    }

    String getObjectId() const
    {
        return _objectId;
    }

    void setDisplayName(String _displayName)
    {
        this->_displayName = _displayName;
    }

    void setObjectId(String _objectId)
    {
        this->_objectId = _objectId;
    }

    MartObject* getParent() const
    {
        return _parent;
    }

    MartObjectTypes getType() const
    {
        return _type;
    }

    void setParent(MartObject* _parent)
    {
        this->_parent = _parent;
    }

    void Construct(String &objectId, String &displayName) {
		_objectId = objectId;
		_displayName = displayName;
	}
};

#endif /* MARTOBJECT_H_ */
