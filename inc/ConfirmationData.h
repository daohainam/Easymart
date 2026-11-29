/*
 * ConfirmationData.h
 *
 *  Created on: Nov 2, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CONFIRMATIONDATA_H_
#define CONFIRMATIONDATA_H_

#include <FBase.h>

using namespace Osp::Base;

class ConfirmationData {
	String _customer;
	double _shippingFee;
	String _shippingAddress;
	double _tax;
	double _total;
	String _deliveryAddress;
	String _deliveryName;
	String _deliveryCity;
public:
	ConfirmationData();
	virtual ~ConfirmationData();

    String getDeliveryAddress() const
    {
        return _deliveryAddress;
    }

    String getDeliveryCity() const
    {
        return _deliveryCity;
    }

    String getDeliveryName() const
    {
        return _deliveryName;
    }

    void setDeliveryAddress(String _deliveryAddress)
    {
        this->_deliveryAddress = _deliveryAddress;
    }

    void setDeliveryCity(String _deliveryCity)
    {
        this->_deliveryCity = _deliveryCity;
    }

    void setDeliveryName(String _deliveryName)
    {
        this->_deliveryName = _deliveryName;
    }

    String getCustomer() const
    {
        return _customer;
    }

    String getShippingAddress() const
    {
        return _shippingAddress;
    }

    double getShippingFee() const
    {
        return _shippingFee;
    }

    double getTax() const
    {
        return _tax;
    }

    double getTotal() const
    {
        return _total;
    }

    void setCustomer(String _customer)
    {
        this->_customer = _customer;
    }

    void setShippingAddress(String _shippingAddress)
    {
        this->_shippingAddress = _shippingAddress;
    }

    void setShippingFee(double _shippingFee)
    {
        this->_shippingFee = _shippingFee;
    }

    void setTax(double _tax)
    {
        this->_tax = _tax;
    }

    void setTotal(double _total)
    {
        this->_total = _total;
    }

};

#endif /* CONFIRMATIONDATA_H_ */
