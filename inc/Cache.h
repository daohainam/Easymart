/*
 * Cache.h
 *
 *  Created on: Jul 26, 2010
 *      Author: Dao Hai Nam
 */

#ifndef CACHE_H_
#define CACHE_H_

#include <FBase.h>
#include <FSystem.h>

using namespace Osp::Base;

class Cache {
	int _cacheTimeout; //timeout in minutes

protected:
	bool isExpired(const DateTime &dt) {
		DateTime clonedDt(dt);
		DateTime now;
		Osp::System::SystemTime::GetCurrentTime(now); //get the current time in UTC

		clonedDt.AddMinutes(_cacheTimeout);

		//it is expires if the (time + timeout minutes) is still less than current time
		return clonedDt < now;
	}

public:
	Cache();
	virtual ~Cache();

	virtual ByteBuffer* GetCachedData(const String &url);

    int getCacheTimeout() const
    {
        return _cacheTimeout;
    }

    void setCacheTimeout(int cacheTimeout)
    {
        this->_cacheTimeout = cacheTimeout;
    }

};
#endif /* CACHE_H_ */
