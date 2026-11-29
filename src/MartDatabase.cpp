/*
 * MartDatabase.cpp
 *
 *  Created on: Nov 5, 2010
 *      Author: Dao Hai Nam
 */

#include "MartDatabase.h"

String MartDatabase::SQL_CREATE_MART_TABLE = L"CREATE TABLE IF NOT EXISTS marts ( mart_id INTEGER PRIMARY KEY, display_name TEXT, description TEXT, category TEXT, host TEXT, category_uri TEXT, login_uri TEXT, check_data_uri TEXT, create_order_uri TEXT, price_format TEXT, currency TEXT, default_shipping_method TEXT, default_payment_method TEXT )";

MartDatabase::MartDatabase() {
	// TODO Auto-generated constructor stub

}

MartDatabase::~MartDatabase() {
	// TODO Auto-generated destructor stub
}

IList* MartDatabase::LoadN()
{
	LinkedList* list = new LinkedList;

	Database *pDatabase;
	DbEnumerator* pEnum;
	String sql;
	result r = E_SUCCESS;

    pDatabase = new Database();
    if (!pDatabase)
        goto CATCH;

    r = pDatabase->Construct(L"/Home/easymart", true);
	if (IsFailed(r))
	{
		AppLog("Error constructing database");
		goto CATCH;
	}

	//Database::Delete(L"/Home/easymart.db");
    sql.Append(SQL_CREATE_MART_TABLE);

    r = pDatabase->ExecuteSql(sql, true);
	if (IsFailed(r))
		goto CATCH;

	pEnum = pDatabase->QueryN(L"SELECT * FROM marts");
	r = GetLastResult();
    if (pEnum)
    {
    	int martId;
    	String displayName;
    	String description;
    	String hostAddress;
    	String category;
    	String categoryUri;
    	String loginUri;
    	String checkDataUri;
    	String createOrderUri;
    	String priceFormat;
    	String currency;
    	String defaultShippingMethod;
    	String defaultPaymentMethod;

        while (pEnum->MoveNext() == E_SUCCESS)
        {
            r = pEnum->GetIntAt(0, martId);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(1, displayName);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(2, description);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(3, category);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(4, hostAddress);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(5, categoryUri);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(6, loginUri);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(7, checkDataUri);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(8, createOrderUri);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(9, priceFormat);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(10, currency);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(11, defaultShippingMethod);
            if (IsFailed(r))
                goto CATCH;

            r = pEnum->GetStringAt(12, defaultPaymentMethod);
            if (IsFailed(r))
                goto CATCH;

            Mart* pMart = new Mart;
            pMart->Construct(martId, displayName, description, category, priceFormat, currency, hostAddress, categoryUri, loginUri, checkDataUri, createOrderUri, defaultPaymentMethod, defaultShippingMethod, false, false, null);

            list->Add(*pMart);
        }
        delete pEnum;
    }

CATCH:
	if(pDatabase)
	{
		delete pDatabase;
		pDatabase = null;
	}

	return list;
}

void MartDatabase::Clear()
{
	Database *pDatabase;
	String sql;
	result r = E_SUCCESS;

    pDatabase = new Database();
    if (!pDatabase)
        goto CATCH;

    r = pDatabase->Construct(L"/Home/easymart", true);
	if (IsFailed(r))
	{
		AppLog("Error constructing database");
		goto CATCH;
	}

    sql.Append(SQL_CREATE_MART_TABLE);

    r = pDatabase->ExecuteSql(sql, true);
	if (IsFailed(r))
		goto CATCH;

	r = pDatabase->ExecuteSql(L"DELETE FROM marts", true);

CATCH:
	if(pDatabase)
	{
		delete pDatabase;
		pDatabase = null;
	}
}

void MartDatabase::Insert(Mart &mart)
{
	Database *pDatabase;
	DbStatement* pStmt;
	DbEnumerator* pEnum;
	String sql;
	result r = E_SUCCESS;

    pDatabase = new Database();
    if (!pDatabase)
        goto CATCH;

    r = pDatabase->Construct(L"/Home/easymart", true);
	if (IsFailed(r))
	{
		AppLog("Error constructing database");
		goto CATCH;
	}
    sql.Append(SQL_CREATE_MART_TABLE);

    r = pDatabase->ExecuteSql(sql, true);
	if (IsFailed(r))
		goto CATCH;

	pStmt = pDatabase->CreateStatementN(L"INSERT INTO marts (mart_id, display_name, description, category, host, category_uri, login_uri, check_data_uri, create_order_uri, price_format, currency, default_shipping_method, default_payment_method) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
	r = GetLastResult();
	pStmt->BindInt(0, mart.GetId());
	pStmt->BindString(1, mart.GetDisplayName());
	pStmt->BindString(2, mart.GetDescription());
	pStmt->BindString(3, mart.GetCategory());
	pStmt->BindString(4, mart.GetHostAddress());
	pStmt->BindString(5, mart.GetCategoryUri());
	pStmt->BindString(6, mart.getLoginUri());
	pStmt->BindString(7, mart.getCheckDataUri());
	pStmt->BindString(8, mart.getCreateOrderUri());
	pStmt->BindString(9, mart.getPriceFormat());
	pStmt->BindString(10, mart.getCurrency());
	pStmt->BindString(11, mart.getDefaultShippingMethod());
	pStmt->BindString(12, mart.getDefaultPaymentMethod());

	pEnum = pDatabase->ExecuteStatementN(*pStmt);

CATCH:
	if(pDatabase)
	{
		delete pDatabase;
		pDatabase = null;
	}
}

