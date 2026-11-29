/*
 * Mart.h
 *
 *  Created on: Jul 22, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MART_H_
#define MART_H_

#include <FBase.h>
#include <FGraphics.h>

using namespace Osp::Base;
using namespace Osp::Graphics;

class Mart:
	public Object
{
	int _martId;
	String _displayName;
	String _description;
	String _hostAddress;
	String _category;
	String _categoryUri;
	String _loginUri;
	String _checkDataUri;
	String _createOrderUri;

	String _priceFormat;
	String _currency;

	String _defaultShippingMethod;
	String _defaultPaymentMethod;

	bool _allowPostingComment;
	bool _allowVoting;

	Bitmap* _pIcon;

public:
	Mart();
	virtual ~Mart();

    void setCreateOrderUri(String _createOrderUri)
    {
        this->_createOrderUri = _createOrderUri;
    }

    void Construct(const int &martId, const String &displayName, const String &description, const String &category, const String priceFormat, const String currency, const String &hostAddress, const String &categoryUri, const String &loginUri, const String &checkDataUri, const String &createOrderUri, const String &defaultPaymentMethod, const String &defaultShippingMethod, bool allowPostingComment, bool allowVoting, Bitmap* pIcon) {
		_martId = martId;
		_displayName = displayName;
		_description = description;
		_category = category;
		_hostAddress = hostAddress;
		_categoryUri = categoryUri;
		_loginUri = loginUri;
		_checkDataUri = checkDataUri;
		_createOrderUri = createOrderUri;
		_priceFormat = priceFormat;
		_currency = currency;
		_defaultPaymentMethod = defaultPaymentMethod;
		_defaultShippingMethod = defaultShippingMethod;
		_allowPostingComment = allowPostingComment;
		_allowVoting = allowVoting;

		if (this->_pIcon)
		{
			delete this->_pIcon;
			this->_pIcon = null;
		}
		if (pIcon)
		{
			this->_pIcon = new Bitmap();
			this->_pIcon->Construct(*pIcon, Rectangle(0, 0, pIcon->GetWidth(), pIcon->GetHeight()));
		}
	}

	int GetId() { return _martId; }
	String GetDisplayName() const { return _displayName; }
	String GetDescription() const { return _description; }
	String GetCategory() const { return _category; }
	String GetHostAddress() const { return _hostAddress; }
	String GetCategoryUri() const { return _categoryUri; }
    String getCheckDataUri() const { return _checkDataUri; }
    String getCreateOrderUri() const { return _createOrderUri; }
    String getLoginUri() const { return _loginUri; }
    String getDefaultPaymentMethod() const { return _defaultPaymentMethod; }
    String getDefaultShippingMethod() const { return _defaultShippingMethod; }
    String getPriceFormat() const { return _priceFormat; }
    void setPriceFormat(String priceFormat) { this->_priceFormat = priceFormat; }
    String getCurrency() const { return _currency; }
    void setCurrency(String currency) { this->_currency = currency; }

    bool operator!=(const Mart &m) const {
		return this->_martId != m._martId;
	}

	bool operator==(const Mart &m) const {
		return this->_martId == m._martId;
	}

	Mart &operator=(const Mart &m) {
		if (this == &m)
			return *this;

		this->_martId = m._martId;
		this->_displayName = m._displayName;
		this->_description = m._description;
		this->_category = m._category;
		this->_hostAddress = m._hostAddress;
		this->_categoryUri = m._categoryUri;
		this->_loginUri = m._loginUri;
		this->_checkDataUri = m._checkDataUri;
		this->_createOrderUri = m._createOrderUri;

		this->_priceFormat = m._priceFormat;
		this->_currency = m._currency;
		this->_defaultPaymentMethod = m._defaultPaymentMethod;
		this->_defaultShippingMethod = m._defaultShippingMethod;

		if (this->_pIcon)
		{
			delete this->_pIcon;
			this->_pIcon = null;
		}
		if (m._pIcon)
		{
			this->_pIcon = new Bitmap();
			this->_pIcon->Construct(*(m._pIcon), Rectangle(0, 0, m._pIcon->GetWidth(), m._pIcon->GetHeight()));
		}

		return *this;
	}

    bool getAllowPostingComment() const
    {
        return _allowPostingComment;
    }

    bool getAllowVoting() const
    {
        return _allowVoting;
    }

    void setAllowPostingComment(bool _allowPostingComment)
    {
        this->_allowPostingComment = _allowPostingComment;
    }

    void setAllowVoting(bool _allowVoting)
    {
        this->_allowVoting = _allowVoting;
    }

    Bitmap *getIcon() const
    {
        return _pIcon;
    }

    void setIcon(Bitmap *_pIcon)
    {
        this->_pIcon = _pIcon;
    }
};

#endif /* MART_H_ */
