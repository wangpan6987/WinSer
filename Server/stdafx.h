
// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 某些 CString 构造函数将是显式的

// 关闭 MFC 对某些常见但经常可放心忽略的警告消息的隐藏
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 核心组件和标准组件
#include <afxext.h>         // MFC 扩展


#include <afxdisp.h>        // MFC 自动化类



#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC 对 Internet Explorer 4 公共控件的支持
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // MFC 对 Windows 公共控件的支持
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // 功能区和控件条的 MFC 支持



#include <string>
#include <map>
#include <vector>
using namespace std;

#include <WinSock2.h>
#pragma comment( lib, "ws2_32.lib" )

#define WM_ADD_SCOKET (WM_USER + 1012)
#define WM_SUB_SCOKET (WM_USER + 1013)
#define WM_ADD_EXBIT (WM_USER + 1014)
#define WM_PROJECTOR_POWER_ON WM_USER + 1002
#define WM_PROJECTOR_POWER_OFF WM_USER + 1003
#define WM_OPEN_ALL WM_USER + 1004
#define WM_CLOSE_ALL WM_USER + 1005
#define WM_OPENLIGHT_ALL WM_USER + 1006
#define WM_CLOSELIGHT_ALL WM_USER + 1007
#define WM_OPENLIGHT_SUB WM_USER + 1015
#define WM_CLOSELIGHT_SUB WM_USER + 1016
#define WM_MEDIA_CMD WM_USER + 1017
#define WM_POWON WM_USER + 1018

#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif


