/*
 * StringDrawer.cpp
 *
 *  Created on: Aug 22, 2010
 *      Author: Dao Hai Nam
 */

#include "StringDrawer.h"

result StringDrawer::PrepareString(String &s, Font &font, Dimension dim, PreparedDrawString &pds)
{
	const mchar* buff = s.GetPointer();
	int length = s.GetLength();

	int ascender, descender, charWidth, charHeight, lineWidth, width, height;
	StringDrawerCharList* charList = null;

	ascender = font.GetAscender();
	descender = font.GetDescender();
	charHeight = ascender + descender;

	lineWidth = 0;
	width = dim.width;
	height = 0;

	//reset the prepared string
	pds.Lines.RemoveAll(true);

	int i = 0;
	while (i < length)
	{
		int j = i;
		int wordWidth = 0;
		mchar c;

		//find the end of word
		while (j < length && buff[j] != L' ')
		{
			c = buff[j++];
			charWidth = GetCharWidth(c, font);

			wordWidth += charWidth;
		}

		//i now points to start of the word, j points to end of the word not including space
		//note that j can exceed the predefined width
		if (wordWidth + lineWidth > width || charList == null)
		{
			//add new line
			if (wordWidth + lineWidth > width && charList)
			{
				pds.Lines.Add(*charList);
				height += charHeight;
				lineWidth = 0;
			}

			charList = new StringDrawerCharList;
		}

		while (i < length && i <= j)
		{
			c = buff[i];
			charWidth = GetCharWidth(c, font);

			//if the width of this word is wider than the specified width, it needs
			//to be broken to multiple lines
			if (charWidth + lineWidth >= width)
			{
				//next characters will be placed on next line
				i++; //go back 1 char
				break;
			}

			//skip it if this character is a space and it is the first character in the line
			if (c != ' ' || charList->GetCount() != 0)
			{
				StringDrawerChar* pc = new StringDrawerChar;
				pc->c = c;
				pc->width = charWidth;
				lineWidth += charWidth;
				charList->Add(*pc);
			}

			i++;
		}
	}

	if (charList != null && charList->GetCount() > 0)
	{
		//remove all trailing spaces
		StringDrawerChar* pc = static_cast<StringDrawerChar*>(charList->GetAt(charList->GetCount() - 1));
		while (pc->c == L' ')
		{
			charList->RemoveAt(charList->GetCount() - 1, true);

			pc = static_cast<StringDrawerChar*>(charList->GetAt(charList->GetCount() - 1));
		}

		pds.Lines.Add(*charList);
		height += charHeight;
	}

	//try to stretch lines
	for (int i = pds.Lines.GetCount() - 2; i >= 0; i--)
	{
		StringDrawerCharList* charList = static_cast<StringDrawerCharList*>(pds.Lines.GetAt(i));

		if (charList->GetCount() > 1) //only if the line has more than 1 character
		{
			int totalWidth = 0;
			int noOfSpaces = 0;
			int lastWordWidth = 0;
			bool spaceFound = false;

//			int lastCharWidth = (static_cast<StringDrawerChar*>(charList->GetAt(charList->GetCount() - 1)))->width;

			for (int j = charList->GetCount() - 1; j >= 0; j--)
			{
				StringDrawerChar* pc = static_cast<StringDrawerChar*>(charList->GetAt(j));

				totalWidth += pc->width;
				if (pc->c == L' ')
				{
					noOfSpaces++;
					spaceFound = true;
				}
				else
				{
					if (!spaceFound)
						lastWordWidth += pc->width;
				}
			}

			if (noOfSpaces)
			{
//				double d = (totalWidth == lastCharWidth) ? 1.0 : (width * 1.0) / (totalWidth - lastCharWidth); //prevent divide by zero error
				int d = Osp::Base::Utility::Math::Floor(((width - totalWidth) * 1.0) / noOfSpaces);

				for (int j = charList->GetCount() - 1; j >= 0; j--)
				{
					StringDrawerChar* pc = static_cast<StringDrawerChar*>(charList->GetAt(j));

					if (pc->c == L' ')
					{
						pc->width += d;
						totalWidth += d;
					}
				}

//				for (int j = charList->GetCount() - 1; j >= 0 && (totalWidth < width); j--)
//				{
//					StringDrawerChar* pc = static_cast<StringDrawerChar*>(charList->GetAt(j));
//
//					if (pc->c == L' ')
//					{
//						pc->width += 1;
//						totalWidth += 1;
//					}
//				}
			}
		}
	}

	pds.Size.width = width;
	pds.Size.height = height;

	return E_SUCCESS;
}

result StringDrawer::DrawPreparedString(Canvas &canvas, Font &font, int x, int y, PreparedDrawString &pds)
{
	result r = E_SUCCESS;

	if (pds.Lines.GetCount() == 0)
		return r;

	canvas.SetFont(font);

	int lineHeight = font.GetAscender() + font.GetDescender();
	int dy = y;
	for (int l = 0; l < pds.Lines.GetCount(); l++)
	{
		StringDrawerCharList* pCharList = static_cast<StringDrawerCharList*>(pds.Lines.GetAt(l));
		int dx = x;
		for (int i = 0; i < pCharList->GetCount(); i++)
		{
			StringDrawerChar* sdc = static_cast<StringDrawerChar*>(pCharList->GetAt(i));
			canvas.DrawText(Point(dx, dy), String(sdc->c));

//			if (sdc->c == ' ')
//				AppLog("space found");

			dx += sdc->width;
		}

		dy += lineHeight;
	}

	return r;
}
