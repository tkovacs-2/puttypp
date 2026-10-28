#ifndef TESTUTIL_H
#define TESTUTIL_H

#include <stdbool.h>
#include <wchar.h>

typedef struct Conf Conf;
typedef struct Pane Pane;

typedef enum {
    SHOW_RESTORE,
    SHOW_ZOOM,
    SHOW_MINIMIZE
} TestutilShowMode;

typedef enum {
    SCALE_100_DPI = 96,
    SCALE_150_DPI = 144,
    SCALE_200_DPI = 192,
} TestutilDpi;

typedef enum {
    MODIFIER_KEY_NONE = 0,
    MODIFIER_KEY_ALT = 1,
    MODIFIER_KEY_SHIFT = 2,
    MODIFIER_KEY_CTRL = 4
} TestutilModifierKey;

typedef enum {
    FINDDLG_BUTTON_IGNORE_CASE,
    FINDDLG_BUTTON_WHOLE_WORD,
    FINDDLG_BUTTON_CLOSE
} TestutilFindDlgButton;

typedef bool ConfDlgFunction(Conf *conf);

void testutil_reconfigure_term(ConfDlgFunction *function);

void testutil_flip_fullscreen();
void testutil_change_dpi(TestutilDpi dpi);
void testutil_resize_frame(int width, int height);
void testutil_show_frame(TestutilShowMode mode);
void testutil_hold_modifier_key(TestutilModifierKey modifier_key);
void testutil_open_finddlg(Pane *pane);
void testutil_finddlg_button_click(Pane *pane, TestutilFindDlgButton button);
void testutil_type_text(const wchar_t *text);

Conf *testutil_get_active_session_conf(Pane *pane);
int testutil_get_active_session_index(Pane *pane);
int testutil_new_session(Pane *pane, const Conf *conf);
void testutil_activate_session(Pane *pane, int index);
void testutil_close_session(Pane *pane, int index);
Pane *testutil_self_split_session(Pane *pane, int index);
void testutil_merge_session(Pane *pane, int index, Pane *target_pane);
void testutil_merge_panes(Pane *first, Pane *second);
Pane *testutil_get_focused_pane();
void testutil_set_focused_pane(Pane *pane);

Pane *testutil_init_suite(const Conf *initial_conf);
void testutil_uninit_suite();

bool testutil_check_snapped_layout(int cols, int rows, int font_width, int font_height);
bool testutil_check_unsnapped_layout_by_font(int frame_width, int frame_height, int font_width, int font_height, int conf_cols, int conf_rows);
bool testutil_check_unsnapped_layout_by_term(int frame_width, int frame_height, int cols, int rows);
bool testutil_check_session_layout(Pane *pane, int cols, int rows, int font_width, int font_height);
bool testutil_check_scroll_bar_visible();
bool testutil_check_fullscreen_item_checked();

bool testutil_check_finddlg_open(Pane *pane, const wchar_t *text, bool ignore_case, bool whole_word);
bool testutil_check_finddlg_closed(Pane *pane);
bool testutil_check_find_mach_mask(Pane *pane);

#endif
