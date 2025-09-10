#pragma once
#include <guiddef.h>
/*
Windows Registry Editor Version 5.00

[HKEY_CLASSES_ROOT\CLSID\{951730dc-17db-4f9b-b74c-31c770e84ed7}]
@="STIIF Thumbnail Provider"

[HKEY_CLASSES_ROOT\CLSID\{951730dc-17db-4f9b-b74c-31c770e84ed7}\InprocServer32]
@="Path to your DLL"
"ThreadingModel"="Apartment"

[HKEY_CLASSES_ROOT\.stiif\shellex\{e357fccd-a995-4576-b01f-234630154e96}]
@="{951730dc-17db-4f9b-b74c-31c770e84ed7}"
*/

// 951730dc-17db-4f9b-b74c-31c770e84ed7
DEFINE_GUID(CLSID_STIIF_ThumbnailProvider,
    0x951730dc, 0x17db, 0x4f9b, 0xb7, 0x4c, 0x31, 0xc7, 0x70, 0xe8, 0x4e, 0xd7);