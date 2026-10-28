#define DECLSPEC_IMPORT __declspec()

#include <windows.h>
#include <stdbool.h>
#include <Commctrl.h>
#include <windowsx.h>
#include <assert.h>
#include <stdio.h>

#include "tabbar.h"
#include "pane.h"
#include "panesizetip.h"
#include "split.h"
#include "splitmarker.h"
#include "pastedlg.h"
#include "finddlg.h"
#include "tabbar_res.h"

#include "stubterminal.h"
#include "stubdialog.h"
#include "stubwinapi.h"

#include "frame.h"
#include "stubwindow.c"
#include "testassert.h"

DEFINE_ASSERT_FAIL_COUNTER;

WINUSERAPI BOOL WINAPI GetMonitorInfo(HMONITOR mon, LPMONITORINFO info);
WINUSERAPI HMONITOR WINAPI MonitorFromWindow(HWND hwnd, DWORD flags);
WINUSERAPI HRESULT WINAPI GetDpiForMonitor(HMONITOR mon, enum MONITOR_DPI_TYPE dpiType, UINT *dpiX, UINT *dpiY);
WINUSERAPI BOOL WINAPI SystemParametersInfoForDpi(UINT action, UINT param, PVOID ptr, UINT winini, UINT dpi);

static void init_winfuncs() {
    p_GetMonitorInfoA = GetMonitorInfoA;
    p_MonitorFromWindow = MonitorFromWindow;
    p_GetDpiForMonitor = GetDpiForMonitor;
    p_SystemParametersInfoForDpi = SystemParametersInfoForDpi;
}

bool do_term_remote(HWND hwnd, TermRemoteResult *result) {
    return false;
}

void testsuite_resize_term();
void testsuite_resize_font();
void testsuite_resize_either();
void testsuite_finddlg();
void testsuite_fullscreen();
void testsuite_reconfig();
void testsuite_reconfig_either();

int main() {
    for (int i=IDI_BACKEND_FIRST; i<=IDI_BACKEND_LAST; i++) {
        stubwinapi_resource_add_icon(i);
    }
    stubwinapi_resource_add_bitmap(IDR_CLOSETAB, 11, 11);
    stubwinapi_resource_add_bitmap(IDR_CLOSETAB_INACT, 11, 11);
    stubwinapi_resource_add_bitmap(IDR_CLOSETAB_HOVER, 11, 11);
    stubwinapi_resource_add_bitmap(IDR_CLOSETAB_PUSH, 11, 11);
    stubwinapi_resource_add_bitmap(IDR_BLINKTAB, 8, 8);
    init_winfuncs();

    testsuite_resize_term();
    testsuite_resize_font();
    testsuite_resize_either();
    testsuite_finddlg();
    testsuite_fullscreen();
    testsuite_reconfig();
    testsuite_reconfig_either();

    ASSERT_CHECK_FAIL_COUNT();

    return 0;
}

#include "frame.c"
#include "testutil.c"
