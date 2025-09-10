/******************************** Module Header ********************************\
Module Name:  STLThumbnailProvider.cpp
Project:      CppShellExtThumbnailHandler
Copyright (c) Microsoft Corporation.

The code sample demonstrates the C++ implementation of a thumbnail handler 
for a new file type registered with the .recipe extension. 

A thumbnail image handler provides an image to represent the item. It lets you 
customize the thumbnail of files with a specific file extension. Windows Vista 
and newer operating systems make greater use of file-specific thumbnail images 
than earlier versions of Windows. Thumbnails of 32-bit resolution and as large 
as 256x256 pixels are often used. File format owners should be prepared to 
display their thumbnails at that size. 

The example thumbnail handler implements the IInitializeWithStream and 
IThumbnailProvider interfaces, and provides thumbnails for .recipe files. 
The .recipe file type is simply an XML file registered as a unique file name 
extension. It includes an element called "Picture", embedding an image file. 
The thumbnail handler extracts the embedded image and asks the Shell to 
display it as a thumbnail.

This source is subject to the Microsoft Public License.
See http://www.microsoft.com/opensource/licenses.mspx#Ms-PL.
All other rights reserved.

THIS CODE AND INFORMATION IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND, 
EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED 
WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A PARTICULAR PURPOSE.
\*******************************************************************************/

#include "STLThumbnailProvider.h"
#include <Shlwapi.h>
#include <wincodec.h>
#include <stdio.h>
#include <wchar.h>
#include <cstdlib>

#include <string>
#include <algorithm>

#include <stiif/stiif.h>

#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "windowscodecs.lib")


extern HINSTANCE g_hInst;
extern long g_cDllRef;


// Initialize member data
STLThumbnailProvider::STLThumbnailProvider()
	:
	m_cRef(1),
	initialized(false)
{
    InterlockedIncrement(&g_cDllRef);
}


// Tear down resources
STLThumbnailProvider::~STLThumbnailProvider()
{
    InterlockedDecrement(&g_cDllRef);
}


#pragma region IUnknown

// Query to the interface the component supported.
IFACEMETHODIMP STLThumbnailProvider::QueryInterface(REFIID riid, void **ppv)
{
    static const QITAB qit[] = 
    {
        QITABENT(STLThumbnailProvider, IThumbnailProvider),
        //QITABENT(STLThumbnailProvider, IInitializeWithStream), 
		QITABENT(STLThumbnailProvider, IInitializeWithFile),
        { 0 },
    };
    return QISearch(this, qit, riid, ppv);
}

// Increase the reference count for an interface on an object.
IFACEMETHODIMP_(ULONG) STLThumbnailProvider::AddRef()
{
	return InterlockedIncrement(&m_cRef);
}

// Decrease the reference count for an interface on an object.
IFACEMETHODIMP_(ULONG) STLThumbnailProvider::Release()
{
	ULONG cRef = InterlockedDecrement(&m_cRef);
	if (0 == cRef)
	{
		delete this;
	}

	return cRef;
}

#pragma endregion


//#pragma region IInitializeWithStream
//
//// Initializes the thumbnail handler with a stream.
//IFACEMETHODIMP STLThumbnailProvider::Initialize(IStream *pStream, DWORD grfMode)
//{
//    // A handler instance should be initialized only once in its lifetime. 
//    HRESULT hr = HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
//    if (m_pStream == NULL)
//    {
//        // Take a reference to the stream if it has not been initialized yet.
//        hr = pStream->QueryInterface(&m_pStream);
//    }
//    return hr;
//}
//
//#pragma endregion


#pragma region IInitializeWithFile

// Initializes the thumbnail handler with a file path.
IFACEMETHODIMP STLThumbnailProvider::Initialize(LPCWSTR pszFilePath, DWORD grfMode)
{
	HRESULT hr = HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
	if (!initialized)
	{
		hr = wcscpy_s(stl_filename, pszFilePath);
		initialized = true;
	}
	return hr;
}

#pragma endregion


#pragma region IThumbnailProvider

// Gets a thumbnail image and alpha type. The GetThumbnail is called with the 
// largest desired size of the image, in pixels. Although the parameter is 
// called cx, this is used as the maximum size of both the x and y dimensions. 
// If the retrieved thumbnail is not square, then the longer axis is limited 
// by cx and the aspect ratio of the original image respected. On exit, 
// GetThumbnail provides a handle to the retrieved image. It also provides a 
// value that indicates the color format of the image and whether it has 
// valid alpha information.
IFACEMETHODIMP STLThumbnailProvider::GetThumbnail(UINT cx, HBITMAP* phbmp,
    WTS_ALPHATYPE* pdwAlpha)
{
    // to debug
    // DisableProcessIsolation=REG_DWORD:1


    // convert path to c_str
    std::string path;
    std::wstring wpath(stl_filename);
    path.resize(wpath.size());
    std::transform(wpath.begin(), wpath.end(), path.begin(), [](wchar_t wc) -> char { return static_cast<char>(wc); });

    // read image
    stiif::image* img = stiif::read_image(path.c_str());
    if (!img)
        return E_FAIL;

    const stiif::pixel_format format = img->head.format;
    const uint8_t channels = stiif::get_channel_count(format);
    const uint16_t width = img->head.width, height = img->head.height;

    // determine the correct size to keep aspect ratio
    const float aspect_x = static_cast<float>(width) / static_cast<float>(height);
    const float aspect_y = static_cast<float>(height) / static_cast<float>(width);
    const bool width_side = width > height;
    const uint32_t dest_width = width_side ? cx : static_cast<uint32_t>(cx * aspect_x);
    const uint32_t dest_height = width_side ? static_cast<uint32_t>(cx * aspect_y) : cx;
    const uint32_t offset_x = static_cast<uint32_t>((cx - dest_width) / 2.0f);
    const uint32_t offset_y = static_cast<uint32_t>((cx - dest_height) / 2.0f);

    if (stiif::is_format_float(format))
        return E_FAIL;
    if (stiif::get_channel_bit_depth(format) != 8)
        return E_FAIL;

    // allocate and fill bitmap data
    uint32_t* bitData = new uint32_t[cx * cx];
    for (size_t i = 0; i < cx * cx; i++) {
        bitData[i] = 0x00000000;
    }

    // convert data to bmp
    for (uint32_t y = 0; y < dest_height; y++) {
        for (uint32_t x = 0; x < dest_width; x++) {
            // calculate the corresponding source pixel
            const uint32_t srcX = x * width / dest_width;
            const uint32_t srcY = y * height / dest_height;

            // copy the pixel from the source to the destination
            stiif::pixel_8 p = stiif::pixel_8(img->data_8 + STIIF_INDEX(srcX, srcY, width) * channels, channels);

            if (channels < 4) {
                p.alpha = 0xff;
            }

            // convert data
            bitData[STIIF_INDEX(x + offset_x, y + offset_y, cx)] +=
                (static_cast<uint8_t>(p.alpha) << 24) | (
                    static_cast<uint8_t>(p.red) << 16) |
                (static_cast<uint8_t>(p.green) << 8) |
                static_cast<uint8_t>(p.blue);
        }
    }

    HBITMAP map = CreateBitmap(cx, cx, 1, 32, bitData);
    delete[] bitData;

    stiif::free_image(img);

    *phbmp = map;
    *pdwAlpha = WTSAT_ARGB;
    return S_OK; 

    // testing...
    //HDC hdc = GetDC(NULL);
    //HDC memDC = CreateCompatibleDC(hdc);
    //HBITMAP hBitmap = CreateCompatibleBitmap(hdc, cx, cx);
    //SelectObject(memDC, hBitmap);
    //
    //HBRUSH brush = CreateSolidBrush(RGB(0, 255, 255));
    //RECT rect = { 0, 0, cx, cx };
    //FillRect(memDC, &rect, brush);
    //
    //DeleteObject(brush);
    //DeleteDC(memDC);
    //ReleaseDC(NULL, hdc);
    //
    //*phbmp = hBitmap;
    //*pdwAlpha = WTSAT_ARGB;
    //return S_OK;
}

#pragma endregion