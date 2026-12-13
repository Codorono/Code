//###########################################################################
//
// Implementation of get window text functionality.
//
// Copyright (c) Paul MacDonald. All rights reserved.
//
//###########################################################################

#include "StdAfx.h"

#include <WinApi/Wnd.h>

#include <WinApi/LastError.h>

//======================================================================================================================

std::wstring Pw::GetWindowTextW(HWND hWnd)
{
	std::wstring strResult;

	//allocate stack buffer

	std::array<wchar_t, _PMAC_STACK_ALLOC_WCHARS> arrStackBuffer;

	int nBufferSize{ static_cast<int>(arrStackBuffer.size()) };

	//get window text

	Pw::SetLastError(ERROR_SUCCESS);

	int nResultSize{ ::GetWindowTextW(hWnd, arrStackBuffer.data(), nBufferSize) };

	//failure or empty window

	if (nResultSize == 0)
	{
		DWORD dwLastError{ Pw::GetLastError() };

		//failure

		if (dwLastError != ERROR_SUCCESS)
		{
			THROW_WIN32(dwLastError);
		}
	}

	//success

	else if ((nResultSize + 1) < nBufferSize)
	{
		strResult.assign(arrStackBuffer.data(), static_cast<size_t>(nResultSize));
	}

	//stack buffer too small

	else
	{
		//loop until it fits

		for (;;)
		{
			//get window text length

			Pw::SetLastError(ERROR_SUCCESS);

			int nTextLength{ ::GetWindowTextLengthW(hWnd) };

			//failure or empty window

			if (nTextLength == 0)
			{
				DWORD dwLastError{ Pw::GetLastError() };

				//failure

				if (dwLastError != ERROR_SUCCESS)
				{
					THROW_WIN32(dwLastError);
				}

				//empty window

				else
				{
					break;
				}
			}

			//success

			else
			{
				//increase buffer size

				nBufferSize = nTextLength + 2;

				//allocate heap buffer

				std::unique_ptr<wchar_t[]> ptrHeapBuffer{ std::make_unique_for_overwrite<wchar_t[]>(nBufferSize) };

				//get window text

				Pw::SetLastError(ERROR_SUCCESS);

				nResultSize = ::GetWindowTextW(hWnd, ptrHeapBuffer.get(), nBufferSize);

				//failure or empty window

				if (nResultSize == 0)
				{
					DWORD dwLastError{ Pw::GetLastError() };

					//failure

					if (dwLastError != ERROR_SUCCESS)
					{
						THROW_WIN32(dwLastError);
					}

					//empty window

					else
					{
						break;
					}
				}

				//success

				else if ((nResultSize + 1) < nBufferSize)
				{
					strResult.assign(ptrHeapBuffer.get(), nResultSize);

					break;
				}
			}
		}
	}

	return strResult;
}

//======================================================================================================================

std::wstring Pw::GetWindowTextW(HWND hWnd, size_t zMaxSize)
{
	std::wstring strResult;

	if (zMaxSize != 0)
	{
		//resize and overwrite

		strResult.resize_and_overwrite
		(
			zMaxSize,
			[&](wchar_t* pchString, size_t zStringSize)
			{
				Pw::SetLastError(ERROR_SUCCESS);

				int nResultSize{ ::GetWindowTextW(hWnd, pchString, static_cast<int>(zStringSize + 1)) };

				if (nResultSize == 0)
				{
					DWORD dwLastError{ Pw::GetLastError() };

					if (dwLastError != ERROR_SUCCESS)
					{
						THROW_WIN32(dwLastError);
					}
				}

				return nResultSize;
			}
		);
	}

	return strResult;
}

//======================================================================================================================
