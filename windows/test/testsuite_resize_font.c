#include "testutil.h"
#include "testassert.h"
#include "stubterminal.h"

static const Conf initial_conf = {RESIZE_FONT, 80, 24, false, false, {12, ""}, 0, false, false, false, PROT_SSH, "b"};

static bool change_term_window_border(Conf *conf) {
    conf_set_int(conf, CONF_window_border, 10);
    return true;
}

static bool change_term_size(Conf *conf) {
    conf_set_int(conf, CONF_width, 40);
    conf_set_int(conf, CONF_height, 12);
    conf_set_int(conf, CONF_window_border, 0);
    return true;
}

static bool change_term_size_to_default(Conf *conf) {
    conf_set_int(conf, CONF_width, 80);
    conf_set_int(conf, CONF_height, 24);
    conf_set_int(conf, CONF_window_border, 10);
    return true;
}

void testsuite_resize_font() {
    Pane *pane = testutil_init_suite(&initial_conf);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_reconfigure_term(change_term_window_border);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 80, 24));

    testutil_reconfigure_term(change_term_size);
    ASSERT_EQUALS(conf_get_int(testutil_get_active_session_conf(pane), CONF_window_border), 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 40, 12));

    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(40, 12, 28, 49));

    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(40, 12, 23, 39));

    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 40, 12));

    testutil_reconfigure_term(change_term_size_to_default);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 80, 24));

    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 11, 18));

    int new_session_index = testutil_new_session(pane, &initial_conf);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(910, 516, 80, 24));
    testutil_resize_frame(1000, 500);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 12, 18));
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(970, 496, 80, 24));

    Pane *new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_TRUE(testutil_get_focused_pane() == new_pane);
    testutil_resize_frame(960, 540);
    testutil_merge_session(new_pane, 0, pane);
    ASSERT_TRUE(testutil_get_focused_pane() == pane);
    ASSERT_EQUALS(testutil_get_active_session_index(pane), new_session_index);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 11, 19));

    testutil_uninit_suite();
}
