/*
 * ShippingMethod.cpp
 *
 *  Created on: Oct 10, 2010
 *      Author: Dao Hai Nam
 */

#include "ShippingMethod.h"

ShippingMethod::ShippingMethod(String id, String name) {
	this->id = id;
	this->name = name;
}

ShippingMethod::~ShippingMethod() {
	// TODO Auto-generated destructor stub
}

ShippingMethod ShippingMethod::FLAT_RATE(L"flat", L"Flat Rate");
ShippingMethod ShippingMethod::TABLE_RATE(L"table", L"Table Rate");

ShippingMethod* ShippingMethod::getShippingMethod(String id)
{
	if (FLAT_RATE.id == id)
	{
		return &FLAT_RATE;
	}
	else if (TABLE_RATE.id == id)
	{
		return &TABLE_RATE;
	}
	else
		return null;
}
