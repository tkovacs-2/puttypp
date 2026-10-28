
#include "testutil.h"
#include "testassert.h"

static ConfDlgFunction *conf_dlg_function = NULL;
static const Conf *new_session_conf = NULL;

static HWND find_tab_bar_hwnd(Pane *pane) {
    WCHAR class_name[64];

    for (HWND child = GetWindow(frame_hwnd, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (GetClassNameW(child, class_name, sizeof(class_name) / sizeof(class_name[0])) == 0) {
            continue;
        }
        if (wcscmp(class_name, WC_TABCONTROLW) != 0) {
            continue;
        }
        if (pane_get_from_tab_bar_hwnd(child) == pane) {
            return child;
        }
    }
    assert(false);
    return NULL;
}

static HWND find_splitter_hwnd(Pane *first, Pane *second) {
    WCHAR class_name[64];

    for (HWND child = GetWindow(frame_hwnd, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (GetClassNameW(child, class_name, sizeof(class_name) / sizeof(class_name[0])) == 0) {
            continue;
        }
        if (wcscmp(class_name, L"SplitterWindow") != 0) {
            continue;
        }
        Split *split = (Split *)GetWindowLong(child, GWLP_USERDATA);
        if (split_get_pane(split_get_first(split)) == first &&
            split_get_pane(split_get_second(split)) == second) {
            return child;
        }
    }
    assert(false);
    return NULL;
}

static void add_initial_session(Pane *pane, const Conf *initial_conf) {
    Conf *conf = conf_new();
    *conf = *initial_conf;
    const char *session_name = dupstr("initial_session");
    WinGuiSession *wgs = add_stale_session(pane, conf, session_name, 0);
    set_palette(wgs);
}

static bool set_new_session_conf(Conf *conf) {
    *conf = *new_session_conf;
    return true;
}

static HWND find_finddlg_hwnd(Pane *pane) {
    WCHAR class_name[64];
    HWND hwnd;

    for (hwnd = GetWindow(frame_hwnd, GW_HWNDPREV); GetWindow(hwnd, GW_OWNER) == frame_hwnd; hwnd = GetWindow(hwnd, GW_HWNDPREV)) {
        GetClassNameW(hwnd, class_name, sizeof(class_name) / sizeof(class_name[0]));
        if (wcscmp(class_name, L"FindDialog") != 0) {
            continue;
        }
        if (pane_get_from_finddlg_hwnd(hwnd) == pane) {
            return hwnd;
        }
    }
    return NULL;
}

INT_PTR CALLBACK ConfDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    ConfDlgParam *param = (ConfDlgParam *)lParam;
    const char *session_name = *param->session_name;
    if (!conf_dlg_function(param->conf)) {
        return IDCANCEL;
    }
    if (session_name && *param->session_name == session_name) {
        *param->session_name = strdup(session_name);
    }
    return IDOK;
}

void testutil_reconfigure_term(ConfDlgFunction *function) {
    conf_dlg_function = function;
    SendMessage(GetFocus(), WM_KEYDOWN, 'R', 0);
}

void testutil_flip_fullscreen() {
    SendMessage(GetFocus(), WM_KEYDOWN, 'S', 0);
}

void testutil_change_dpi(TestutilDpi dpi) {
    stubwinapi_set_monitor_dpi(dpi);
}

void testutil_resize_frame(int width, int height) {
    RECT rect;
    GetWindowRect(frame_hwnd, &rect);
    rect.right = rect.left + width;
    rect.bottom = rect.top + height;
    SendMessage(frame_hwnd, WM_ENTERSIZEMOVE, 0, 0);
    SendMessage(frame_hwnd, WM_SIZING, WMSZ_BOTTOMRIGHT, (LPARAM)&rect);
    SetWindowPos(frame_hwnd, NULL, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE);
    SendMessage(frame_hwnd, WM_EXITSIZEMOVE, 0, 0);
}

void testutil_show_frame(TestutilShowMode mode) {
    switch (mode) {
        case SHOW_RESTORE:
            ShowWindow(frame_hwnd, SW_SHOWNORMAL);
            break;
        case SHOW_ZOOM:
            ShowWindow(frame_hwnd, SW_MAXIMIZE);
            break;
        case SHOW_MINIMIZE:
            ShowWindow(frame_hwnd, SW_MINIMIZE);
            break;
    }
}

void testutil_hold_modifier_key(TestutilModifierKey modifier_key) {
    if (modifier_key & MODIFIER_KEY_ALT) {
        stubwinapi_set_key_down(VK_MENU);
        stubwinapi_set_key_down(VK_LMENU);
    } else {
        stubwinapi_set_key_up(VK_MENU);
        stubwinapi_set_key_up(VK_LMENU);
    }
    if (modifier_key & MODIFIER_KEY_SHIFT) {
        stubwinapi_set_key_down(VK_SHIFT);
        stubwinapi_set_key_down(VK_LSHIFT);
    } else {
        stubwinapi_set_key_up(VK_SHIFT);
        stubwinapi_set_key_up(VK_LSHIFT);
    }
    if (modifier_key & MODIFIER_KEY_CTRL) {
        stubwinapi_set_key_down(VK_CONTROL);
        stubwinapi_set_key_down(VK_LCONTROL);
    } else {
        stubwinapi_set_key_up(VK_CONTROL);
        stubwinapi_set_key_up(VK_LCONTROL);
    }
}

void testutil_open_finddlg(Pane *pane) {
    SendMessage(pane_get_term_hwnd(pane), WM_KEYDOWN, 'F', 0);
}

void testutil_finddlg_button_click(Pane *pane, TestutilFindDlgButton button) {
    HWND finddlg_hwnd = find_finddlg_hwnd(pane);
    int id;
    switch (button) {
      case FINDDLG_BUTTON_IGNORE_CASE:
        id = 1006;
        CheckDlgButton(finddlg_hwnd, id, IsDlgButtonChecked(finddlg_hwnd, id) == BST_CHECKED ? BST_UNCHECKED : BST_CHECKED);
        break;
      case FINDDLG_BUTTON_WHOLE_WORD:
        id = 1007;
        CheckDlgButton(finddlg_hwnd, id, IsDlgButtonChecked(finddlg_hwnd, id) == BST_CHECKED ? BST_UNCHECKED : BST_CHECKED);
        break;
      case FINDDLG_BUTTON_CLOSE:
        id = 1004;
        break;
      default:
        assert(false);
    }
    SendMessage(finddlg_hwnd, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), 0);
}

void testutil_type_text(const wchar_t *text) {
    while (*text) {
        SendMessage(GetFocus(), WM_CHAR, *text, 0);
        text++;
    }
}

Conf *testutil_get_active_session_conf(Pane *pane) {
    return pane_get_active_session(pane)->conf;
}

int testutil_get_active_session_index(Pane *pane) {
    return pane_get_active_session(pane)->tab_index;
}

int testutil_new_session(Pane *pane, const Conf *conf) {
    new_session_conf = conf;
    conf_dlg_function = set_new_session_conf;
    SendMessage(pane_get_term_hwnd(pane), WM_KEYDOWN, 'N', 0);
    return pane_get_active_session(pane)->tab_index;
}

void testutil_activate_session(Pane *pane, int index) {
    TabBarNotify notify = {0};
    notify.hdr.hwndFrom = find_tab_bar_hwnd(pane);
    notify.hdr.idFrom = TAB_BAR_NOTIFY_ID;
    notify.hdr.code = TCN_SELCHANGE;
    notify.tab_origin = index;
    SendMessage(notify.hdr.hwndFrom, TCM_SETCURSEL, (WPARAM)index, 0);
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
}

void testutil_close_session(Pane *pane, int index) {
    if (pane_get_active_session(pane)->tab_index != index) {
        testutil_activate_session(pane, index);
    }
    TabBarNotify notify = {0};
    notify.hdr.hwndFrom = find_tab_bar_hwnd(pane);
    notify.hdr.idFrom = TAB_BAR_NOTIFY_ID;
    notify.hdr.code = TCN_TABDELETE;
    notify.tab_origin = index;
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
}

Pane *testutil_self_split_session(Pane *pane, int index) {
    if (pane_get_active_session(pane)->tab_index != index) {
        testutil_activate_session(pane, index);
    }
    TabBarNotify notify = {0};
    notify.hdr.hwndFrom = find_tab_bar_hwnd(pane);
    notify.hdr.idFrom = TAB_BAR_NOTIFY_ID;
    notify.hdr.code = TCN_OUTSIDE_DRAG;
    notify.tab_origin = index;
    RECT rect;
    GetWindowRect(pane_get_term_hwnd(pane), &rect);
    notify.point.x = (rect.right - rect.left) - 1;
    notify.point.y = (rect.bottom - rect.top) / 2 + tab_bar_common_height();
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
    notify.hdr.code = TCN_OUTSIDE_RELEASE;
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
    return split_get_pane(split_get_second(root_split));
}

void testutil_merge_session(Pane *pane, int index, Pane *target_pane) {
    assert(pane != target_pane);
    if (pane_get_active_session(pane)->tab_index != index) {
        testutil_activate_session(pane, index);
    }
    TabBarNotify notify = {0};
    notify.hdr.hwndFrom = find_tab_bar_hwnd(pane);
    notify.hdr.idFrom = TAB_BAR_NOTIFY_ID;
    notify.hdr.code = TCN_OUTSIDE_DRAG;
    notify.tab_origin = index;
    RECT rect;
    GetWindowRect(pane_get_term_hwnd(target_pane), &rect);
    notify.point.x = rect.left + (rect.right - rect.left) / 2;
    notify.point.y = rect.top + (rect.bottom - (rect.top - tab_bar_common_height())) / 2;
    ScreenToClient(notify.hdr.hwndFrom, &notify.point);
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
    notify.hdr.code = TCN_OUTSIDE_RELEASE;
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
}

void testutil_merge_panes(Pane *first, Pane *second) {
    NMHDR notify;
    notify.hwndFrom = find_splitter_hwnd(first, second);
    notify.idFrom = SPLITTER_NOTIFY_ID;
    notify.code = SPLITTER_NOTIFY_MERGE;
    SendMessage(frame_hwnd, WM_NOTIFY, 0, (LPARAM)&notify);
}

Pane *testutil_get_focused_pane() {
    return focused_pane;
}

void testutil_set_focused_pane(Pane *pane) {
    SendMessage(pane_get_term_hwnd(pane), WM_LBUTTONDOWN, 0, 0);
}

static void check_term_size_from_frame(HWND term_hwnd, int frame_width, int frame_height, int *term_width, int *term_height) {
    int frame_border = (GetWindowStyle(frame_hwnd) & WS_THICKFRAME) ? STUBWINAPI_WINDOW_BORDER : 0;
    int frame_title = (GetWindowStyle(frame_hwnd) & WS_CAPTION) ? STUBWINAPI_WINDOW_TITLE : 0;
    *term_width = frame_width - 2 * frame_border;
    *term_height = frame_height - 2 * frame_border - frame_title - tab_bar_common_height();

    RECT term_rect;
    GetWindowRect(term_hwnd, &term_rect);
    ASSERT_EQUALS(term_rect.left, frame_border);
    ASSERT_EQUALS(term_rect.top, frame_border + frame_title + tab_bar_common_height());
    ASSERT_EQUALS(term_rect.right, term_rect.left + *term_width);
    ASSERT_EQUALS(term_rect.bottom, term_rect.top + *term_height);

    RECT frame_rect;
    GetWindowRect(frame_hwnd, &frame_rect);
    ASSERT_EQUALS(frame_rect.left, 0);
    ASSERT_EQUALS(frame_rect.top, 0);
    ASSERT_EQUALS(frame_rect.right, frame_width);
    ASSERT_EQUALS(frame_rect.bottom, frame_height);
}

bool testutil_check_snapped_layout(int cols, int rows, int font_width, int font_height) {
    WinGuiSession *wgs = pane_get_active_session(split_get_pane(root_split));
    ASSERT_STASH_FAIL_COUNT();
    ASSERT_EQUALS(conf_get_int(wgs->conf, CONF_width), cols);
    ASSERT_EQUALS(conf_get_int(wgs->conf, CONF_height), rows);
    ASSERT_EQUALS(wgs->term->cols, cols);
    ASSERT_EQUALS(wgs->term->rows, rows);
    ASSERT_EQUALS(wgs->font_width, font_width);
    ASSERT_EQUALS(wgs->font_height, font_height);

    int border_width = conf_get_int(wgs->conf, CONF_window_border);
    int term_width = cols * font_width + 2 * border_width;
    int term_height = rows * font_height + 2 * border_width;
    if (conf_get_bool(wgs->conf, CONF_scrollbar)) {
        term_width += STUBWINAPI_WINDOW_HSCROLL;
    }
    if (conf_get_bool(wgs->conf, CONF_sunken_edge)) {
        term_width += 2 * STUBWINAPI_WINDOW_EDGE;
        term_height += 2 * STUBWINAPI_WINDOW_EDGE;
    }

    int frame_width = term_width + 2 * STUBWINAPI_WINDOW_BORDER;
    int frame_height = term_height + 2 * STUBWINAPI_WINDOW_BORDER + STUBWINAPI_WINDOW_TITLE + tab_bar_common_height();
    check_term_size_from_frame(wgs->term_hwnd, frame_width, frame_height, &term_width, &term_height);

    return !ASSERT_HAS_NEW_FAILURE();
}

bool testutil_check_unsnapped_layout_by_font(int frame_width, int frame_height, int font_width, int font_height, int conf_cols, int conf_rows) {
    WinGuiSession *wgs = pane_get_active_session(split_get_pane(root_split));
    ASSERT_STASH_FAIL_COUNT();
    if (split_get_pane(root_split) && !IsZoomed(frame_hwnd)) {
        ASSERT_EQUALS(conf_get_int(wgs->conf, CONF_width), conf_cols);
        ASSERT_EQUALS(conf_get_int(wgs->conf, CONF_height), conf_rows);
    }
    ASSERT_EQUALS(wgs->font_width, font_width);
    ASSERT_EQUALS(wgs->font_height, font_height);

    int term_width, term_height;
    check_term_size_from_frame(wgs->term_hwnd, frame_width, frame_height, &term_width, &term_height);

    int border_width = conf_get_int(wgs->conf, CONF_window_border);
    int cols = term_width;
    int rows = term_height;
    if (conf_get_bool(wgs->conf, CONF_scrollbar)) {
        cols -= STUBWINAPI_WINDOW_VSCROLL;
    }
    if (conf_get_bool(wgs->conf, CONF_sunken_edge)) {
        cols -= 2 * STUBWINAPI_WINDOW_EDGE;
        rows -= 2 * STUBWINAPI_WINDOW_EDGE;
    }
    cols -= 2 * border_width;
    rows -= 2 * border_width;
    cols /= font_width;
    rows /= font_height;
    ASSERT_EQUALS(wgs->term->cols, cols);
    ASSERT_EQUALS(wgs->term->rows, rows);

    return !ASSERT_HAS_NEW_FAILURE();
}

bool testutil_check_unsnapped_layout_by_term(int frame_width, int frame_height, int cols, int rows) {
    WinGuiSession *wgs = pane_get_active_session(split_get_pane(root_split));
    ASSERT_STASH_FAIL_COUNT();
    if (split_get_pane(root_split) && !IsZoomed(frame_hwnd)) {
        ASSERT_EQUALS(conf_get_int(wgs->conf, CONF_width), cols);
        ASSERT_EQUALS(conf_get_int(wgs->conf, CONF_height), rows);
    }
    ASSERT_EQUALS(wgs->term->cols, cols);
    ASSERT_EQUALS(wgs->term->rows, rows);

    int term_width, term_height;
    check_term_size_from_frame(wgs->term_hwnd, frame_width, frame_height, &term_width, &term_height);

    int border_width = conf_get_int(wgs->conf, CONF_window_border);
    int font_width = term_width;
    int font_height = term_height;
    if (conf_get_bool(wgs->conf, CONF_scrollbar)) {
        font_width -= STUBWINAPI_WINDOW_VSCROLL;
    }
    if (conf_get_bool(wgs->conf, CONF_sunken_edge)) {
        font_width -= 2 * STUBWINAPI_WINDOW_EDGE;
        font_height -= 2 * STUBWINAPI_WINDOW_EDGE;
    }
    font_width -= 2 * border_width;
    font_height -= 2 * border_width;
    font_width /= cols;
    font_height /= rows;
    ASSERT_EQUALS(wgs->font_width, font_width);
    ASSERT_EQUALS(wgs->font_height, font_height);

    return !ASSERT_HAS_NEW_FAILURE();
}

bool testutil_check_session_layout(Pane *pane, int cols, int rows, int font_width, int font_height) {
    WinGuiSession *wgs = pane_get_active_session(pane);
    ASSERT_STASH_FAIL_COUNT();
    ASSERT_EQUALS(wgs->term->cols, cols);
    ASSERT_EQUALS(wgs->term->rows, rows);
    ASSERT_EQUALS(wgs->font_width, font_width);
    ASSERT_EQUALS(wgs->font_height, font_height);
    return !ASSERT_HAS_NEW_FAILURE();
}

bool testutil_check_scroll_bar_visible(Pane *pane) {
    WinGuiSession *wgs = pane_get_active_session(pane);
    return (GetWindowLong(wgs->term_hwnd, GWL_STYLE) & WS_VSCROLL) != 0;
}

bool testutil_check_fullscreen_item_checked() {
    return (GetMenuState(popup_menus[0].menu, IDM_FULLSCREEN, MF_BYCOMMAND) & MF_CHECKED) != 0;
}

bool testutil_check_finddlg_open(Pane *pane, const wchar_t *text, bool ignore_case, bool whole_word) {
    HWND finddlg_hwnd = find_finddlg_hwnd(pane);
    if (!finddlg_hwnd) {
        ASSERT_FALSE("Finddlg not found");
        return false;
    }
    ASSERT_STASH_FAIL_COUNT();
    wchar_t edit_text[512];
    pane_get_finddlg_text(pane, edit_text, sizeof(edit_text) / sizeof(edit_text[0]));
    ASSERT_EQUALS(wcscmp(edit_text, text), 0);
    ASSERT_EQUALS(pane_get_finddlg_ignore_case(pane), ignore_case);
    ASSERT_EQUALS(pane_get_finddlg_whole_word(pane), whole_word);
    return !ASSERT_HAS_NEW_FAILURE();
}

bool testutil_check_finddlg_closed(Pane *pane) {
    return find_finddlg_hwnd(pane) == NULL;
}

bool testutil_check_find_mach_mask(Pane *pane) {
    return pane_get_find_match_mask(pane)->cells != NULL;
}

Pane *testutil_init_suite(const Conf *initial_conf) {
    caret_x = -1;
    caret_y = -1;
    memset(&popup_menus, 0, sizeof(popup_menus));
    last_mousemove = 0;
    root_split = NULL;
    focused_pane = NULL;
    menu_font = NULL;
    resizing = false;
    is_zoomed = false;
    is_minimized = false;
    is_fullscr = false;
    is_fullscr_on_zoomed = false;
    skip_update_split_layout = false;
    memset(&split_layout_rect, 0, sizeof(split_layout_rect));
    frame_hwnd = NULL;
    memset(&dpi_info, 0, sizeof(dpi_info));

    stubwinapi_set_monitor_dpi(SCALE_100_DPI);
    stubwinapi_set_key_up(VK_MENU);
    stubwinapi_set_key_up(VK_LMENU);
    stubwinapi_set_key_up(VK_SHIFT);
    stubwinapi_set_key_up(VK_LSHIFT);
    stubwinapi_set_key_up(VK_CONTROL);
    stubwinapi_set_key_up(VK_LCONTROL);

    register_term_hwnd_class();
    register_frame_class();
    create_frame_window();

    init_window_dpi_info(frame_hwnd, &dpi_info);
    menu_font = get_dpi_aware_menu_font();
    tab_bar_common_init(menu_font);
    size_tip_common_init(menu_font);
    split_common_init(session_set_index);
    split_marker_init();

    RECT rect;
    GetClientRect(frame_hwnd, &rect);
    root_split = split_create(&rect);
    Pane *pane = split_get_pane(root_split);
    focused_pane = pane;

    add_initial_session(pane, initial_conf);
    set_term_hwnd_style(pane, pane_get_session(pane, 0));
    pane_select_session(pane, 0);
    realize_palette(pane_get_active_session(pane));
    snap_frame_to_term(pane);

    create_popup_menu();

    ShowWindow(frame_hwnd, SW_SHOWNORMAL);
    stubwinapi_update_windows();
    return pane;
}

void testutil_uninit_suite() {
    SendMessage(frame_hwnd, WM_CLOSE, 0, 0);
    tab_bar_common_uninit();
    DeleteObject(menu_font);
    DestroyMenu(popup_menus[0].menu);
}
