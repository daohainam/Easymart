/*
 * PaymentMethod.h
 *
 *  Created on: Oct 10, 2010
 *      Author: Dao Hai Nam
 */

#ifndef PAYMENTMETHOD_H_
#define PAYMENTMETHOD_H_

#include <FBase.h>

using namespace Osp::Base;

class PaymentMethod {
	String id;
	String name;

	PaymentMethod(String id, String name);
public:
	virtual ~PaymentMethod();

	static PaymentMethod COLLECT_ON_DELIVERY;
	static PaymentMethod CREDIT_CARD;

	String getId()
	{
		return id;
	}

	String getName()
	{
		return name;
	}

	static PaymentMethod* getPaymentMethod(String id);
};

#endif /* PAYMENTMETHOD_H_ */
