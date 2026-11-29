/*
 * CheckoutData.h
 *
 *  Created on: Oct 10, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CHECKOUTDATA_H_
#define CHECKOUTDATA_H_

#include "PaymentMethod.h"
#include "ShippingMethod.h"

class CheckoutData {
	PaymentMethod *_pPaymentMethod;
	ShippingMethod *_pShippingMethod;
	String shippingAddress;
	String bankAccount;
	String user;
	String password;
	String comments;
public:
	CheckoutData();
	virtual ~CheckoutData();

    String getPassword() const
    {
        return password;
    }

    String getUser() const
    {
        return user;
    }

    void setPassword(String password)
    {
        this->password = password;
    }

    void setUser(String user)
    {
        this->user = user;
    }

    String getBankAccount() const
    {
        return bankAccount;
    }

    void setBankAccount(String bankAccount)
    {
        this->bankAccount = bankAccount;
    }

    String getShippingAddress() const
    {
        return shippingAddress;
    }

    void setShippingAddress(String shippingAddress)
    {
        this->shippingAddress = shippingAddress;
    }

    PaymentMethod *getPaymentMethod() const
    {
        return _pPaymentMethod;
    }

    ShippingMethod *getShippingMethod() const
    {
        return _pShippingMethod;
    }

    void setPaymentMethod(PaymentMethod *pPaymentMethod)
    {
        this->_pPaymentMethod = pPaymentMethod;
    }

    void setShippingMethod(ShippingMethod *_pShippingMethod)
    {
        this->_pShippingMethod = _pShippingMethod;
    }

	String getComments() const
    {
        return comments;
    }

    void setComments(String comments)
    {
        this->comments = comments;
    }

    result Construct(PaymentMethod *pPaymentMethod, ShippingMethod *pShippingMethod)
    {
        this->_pPaymentMethod = pPaymentMethod;
        this->_pShippingMethod = pShippingMethod;

        return E_SUCCESS;
    }
};

#endif /* CHECKOUTDATA_H_ */
