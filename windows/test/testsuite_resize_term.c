#include "testutil.h"
#include "testassert.h"
#include "stubterminal.h"

static const Conf initial_conf = {RESIZE_TERM, 80, 24, false, false, {12, ""}, 0, false, true, false, PROT_SSH, "b"};

static bool change_term_window_style(Conf *conf) {
    conf_set_int(conf, CONF_window_border, 10);
    conf_set_bool(conf, CONF_scrollbar, true);
    conf_set_bool(conf, CONF_sunken_edge, true);
    return true;
}

static bool change_term_size(Conf *conf) {
    conf_set_int(conf, CONF_width, 40);
    conf_set_int(conf, CONF_height, 12);
    conf_set_int(conf, CONF_window_border, 0);
    return true;
}

void testsuite_resize_term() {
    Pane *pane = testutil_init_suite(&initial_conf);

    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_reconfigure_term(change_term_window_style);
    ASSERT_TRUE(conf_get_bool(testutil_get_active_session_conf(pane), CONF_scrollbar));
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 80, 24));

    testutil_reconfigure_term(change_term_size);
    ASSERT_EQUALS(conf_get_int(testutil_get_active_session_conf(pane), CONF_window_border), 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 40, 12));

    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(81, 24, 14, 24));

    testutil_reconfigure_term(change_term_size);
    ASSERT_TRUE(testutil_check_snapped_layout(40, 12, 14, 24));

    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(66, 19, 14, 24));

    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 66, 19));

    testutil_reconfigure_term(change_term_size);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 40, 12));

    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_snapped_layout(66, 19, 14, 24));

    testutil_change_dpi(SCALE_200_DPI);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(948*2, 524*2, 28, 48, 66, 19));

    testutil_change_dpi(SCALE_100_DPI);
    ASSERT_TRUE(testutil_check_snapped_layout(66, 19, 14, 24));

    int new_session_index = testutil_new_session(pane, &initial_conf);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(948, 524, 14, 24, 67, 19));
    testutil_resize_frame(1000, 500);
    ASSERT_TRUE(testutil_check_snapped_layout(70, 18, 14, 24));
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(990, 496, 14, 24, 69, 17));

    Pane *new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_TRUE(testutil_get_focused_pane() == new_pane);
    testutil_resize_frame(960, 540);
    testutil_merge_session(new_pane, 0, pane);
    ASSERT_TRUE(testutil_get_focused_pane() == pane);
    ASSERT_EQUALS(testutil_get_active_session_index(pane), new_session_index);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_EQUALS(testutil_get_focused_pane(), new_pane);
    testutil_resize_frame(1000, 500);
    testutil_merge_panes(pane, new_pane);
    ASSERT_EQUALS(testutil_get_focused_pane(), pane);
    ASSERT_EQUALS(testutil_get_active_session_index(pane), new_session_index);
    ASSERT_TRUE(testutil_check_snapped_layout(70, 18, 14, 24));

    new_pane = testutil_self_split_session(pane, new_session_index);
    testutil_resize_frame(960, 540);
    testutil_close_session(new_pane, 0);
    ASSERT_EQUALS(testutil_get_focused_pane(), pane);
    ASSERT_EQUALS(testutil_get_active_session_index(pane), 0);
    ASSERT_TRUE(testutil_check_snapped_layout(66, 19, 14, 24));

    testutil_show_frame(SHOW_ZOOM);
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 66, 19));
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 66, 19));

    testutil_uninit_suite();
}
