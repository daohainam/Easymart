/*
 * MartDatabase.h
 *
 *  Created on: Nov 5, 2010
 *      Author: Dao Hai Nam
 */

#ifndef MARTDATABASE_H_
#define MARTDATABASE_H_

#include <FBase.h>
#include <FIo.h>
#include "Mart.h"

using namespace Osp::Base;
using namespace Osp::Base::Collection;
using namespace Osp::Io;

class MartDatabase {
public:
	static String SQL_CREATE_MART_TABLE;// = L"CREATE TABLE IF NOT EXISTS marts ( mart_id INTEGER PRIMARY KEY, display_name TEXT, description TEXT, host TEXT, category_uri TEXT, login_uri TEXT, check_data_uri TEXT, create_order_uri TEXT, price_format TEXT, currency TEXT, default_shipping_method TEXT, default_payment_method TEXT )";

	MartDatabase();
	virtual ~MartDatabase();

	static IList* LoadN();
	static void Clear();
	static void Insert(Mart &mart);
	//static void Insert(IList &list);
};

#endif /* MARTDATABASE_H_ */
