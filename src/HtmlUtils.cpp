/*
 * HtmlUtils.cpp
 *
 *  Created on: Aug 20, 2010
 *      Author: Dao Hai Nam
 */

#include "HtmlUtils.h"

String HtmlUtils::html2PlainText(String html)
{
	if (html.GetLength() == 0)
	{
		return L"";
	}

	String delimiters(L"<> \t\n\r");

	html.Replace(L"&lt;", L"<");
	html.Replace(L"&gt;", L">");
	html.Replace(L"&quot;", L"\"");
	html.Replace(L"&apos;", L"'");
	html.Replace(L"&amp;", L"&");
	StringTokenizer strTok(html, delimiters, true);

    String token;
    bool isInTag = false;

    String plainText;

    while (strTok.HasMoreTokens())
    {
        strTok.GetNextToken(token);

        if (isInTag)
        {
        	if (token == L">")
        	{
        		isInTag = false;
        	}
        }
        else
        {
        	if (token == L"<")
        	{
        		isInTag = true;
        	}
        	else if (token == L"\n" || token == L"\r")
        	{
        		//parsedDesc.Append("\n");
        	}
        	else
        	{
           		plainText.Append(token);
        	}
        }
    }

    return plainText;
}
