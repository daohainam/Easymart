/*
 * ShippingMethod.h
 *
 *  Created on: Oct 10, 2010
 *      Author: Dao Hai Nam
 */

#ifndef SHIPPINGMETHOD_H_
#define SHIPPINGMETHOD_H_

#include <FBase.h>

using namespace Osp::Base;

class ShippingMethod {
	String id;
	String name;

	ShippingMethod(String id, String name);
public:
	virtual ~ShippingMethod();

	static ShippingMethod FLAT_RATE;
	static ShippingMethod TABLE_RATE;

	String getId()
	{
		return id;
	}

	String getName()
	{
		return name;
	}

	static ShippingMethod* getShippingMethod(String id);
};

#endif /* SHIPPINGMETHOD_H_ */
