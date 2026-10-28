#include "testutil.h"
#include "testassert.h"
#include "stubterminal.h"

static const Conf initial_conf = {RESIZE_TERM, 80, 24, false, false, {12, ""}, 0, false, false, false, PROT_SSH, "b"};

void testsuite_finddlg() {
    Pane *pane = testutil_init_suite(&initial_conf);

    testutil_open_finddlg(pane);
    testutil_type_text(L"hello");
    testutil_finddlg_button_click(pane, FINDDLG_BUTTON_IGNORE_CASE);
    testutil_finddlg_button_click(pane, FINDDLG_BUTTON_WHOLE_WORD);

    int new_session_index = testutil_new_session(pane, &initial_conf);
    ASSERT_TRUE(testutil_check_finddlg_closed(pane));
    ASSERT_FALSE(testutil_check_find_mach_mask(pane));

    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"hello", true, true));
    ASSERT_TRUE(testutil_check_find_mach_mask(pane));

    testutil_activate_session(pane, new_session_index);
    testutil_open_finddlg(pane);
    testutil_type_text(L"world");
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"world", false, false));
    ASSERT_TRUE(testutil_check_find_mach_mask(pane));

    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"hello", true, true));
    ASSERT_TRUE(testutil_check_find_mach_mask(pane));

    Pane *new_pane = testutil_self_split_session(pane, 0);
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"world", false, false));
    ASSERT_TRUE(testutil_check_finddlg_open(new_pane, L"hello", true, true));

    testutil_finddlg_button_click(new_pane, FINDDLG_BUTTON_CLOSE);
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"world", false, false));
    ASSERT_TRUE(testutil_check_finddlg_closed(new_pane));
    ASSERT_TRUE(testutil_check_find_mach_mask(pane));
    ASSERT_FALSE(testutil_check_find_mach_mask(new_pane));

    testutil_open_finddlg(new_pane);
    testutil_type_text(L"hello");
    testutil_finddlg_button_click(new_pane, FINDDLG_BUTTON_WHOLE_WORD);
    ASSERT_TRUE(testutil_check_finddlg_open(new_pane, L"hello", false, true));
    ASSERT_TRUE(testutil_get_focused_pane() == new_pane);
    testutil_merge_panes(pane, new_pane);
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"hello", false, true));
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_finddlg_open(pane, L"world", false, false));

    testutil_uninit_suite();
}
