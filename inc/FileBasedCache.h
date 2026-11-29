/*
 * FileBasedCache.h
 *
 *  Created on: Jul 26, 2010
 *      Author: Dao Hai Nam
 */

#ifndef FILEBASEDCACHE_H_
#define FILEBASEDCACHE_H_

#include "Cache.h"

class FileBasedCache: public Cache {
	String _cacheDirectory;

public:
	FileBasedCache();
	virtual ~FileBasedCache();

	void Construct(const String &cd) {
		setCacheDirectory(cd);
	}

	virtual ByteBuffer* GetCachedData(const String &url);

    String getCacheDirectory() const
    {
        return _cacheDirectory;
    }

    void setCacheDirectory(String _cacheDirectory)
    {
        this->_cacheDirectory = _cacheDirectory;
    }

};

#endif /* FILEBASEDCACHE_H_ */
