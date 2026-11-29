/*
 * PaymentMethod.cpp
 *
 *  Created on: Oct 10, 2010
 *      Author: Dao Hai Nam
 */

#include "PaymentMethod.h"

PaymentMethod::PaymentMethod(String id, String name) {
	this->id = id;
	this->name = name;
}

PaymentMethod::~PaymentMethod() {
	// TODO Auto-generated destructor stub
}

PaymentMethod PaymentMethod::COLLECT_ON_DELIVERY("cod", L"Collect on Delivery");
PaymentMethod PaymentMethod::CREDIT_CARD("cc", L"Credit Card");

PaymentMethod* PaymentMethod::getPaymentMethod(String id)
{
	if (COLLECT_ON_DELIVERY.id == id)
	{
		return &COLLECT_ON_DELIVERY;
	}
	else if (CREDIT_CARD.id == id)
	{
		return &CREDIT_CARD;
	}
	else
		return null;
}
