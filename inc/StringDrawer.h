/*
 * StringDrawer.h
 *
 *  Created on: Aug 22, 2010
 *      Author: Dao Hai Nam
 */

#ifndef STRINGDRAWER_H_
#define STRINGDRAWER_H_

#include <FBase.h>
#include <FUi.h>

using namespace Osp::Base;
using namespace Osp::Base::Collection;
using namespace Osp::Graphics;

class StringDrawerChar: public Object
{
public:
	mchar c;
	int width;

    bool operator!=(const StringDrawerChar &m) const {
		return this->c != m.c;
	}

	bool operator==(const StringDrawerChar &m) const {
		return this->c == m.c;
	}

	StringDrawerChar &operator=(const StringDrawerChar &m) {
		if (this == &m)
			return *this;

		this->c = m.c;
		this->width = m.width;

		return *this;
	}
};

typedef ArrayList StringDrawerCharList;
typedef ArrayList StringDrawerLineList;

class PreparedDrawString: public Object
{
public:
	PreparedDrawString()
	{
	}

	~PreparedDrawString()
	{
	}

	Dimension Size;
	StringDrawerLineList Lines;
};

class StringDrawer {
	static int GetCharWidth(mchar c, Font &font) {
		if (c == ' ')
		{
			return 6;
		}
		else
		{
			int leftBear, rightBear;

			font.GetLeftBear(c, leftBear);
			font.GetRightBear(c, rightBear);
			return leftBear + rightBear + font.GetCharSpace();
		}
	}


public:
	static result PrepareString(String &s, Font &font, Dimension dim, PreparedDrawString &pds);
	static result DrawPreparedString(Canvas &canvas, Font &font, int x, int y, PreparedDrawString &pds);
};

#endif /* STRINGDRAWER_H_ */
