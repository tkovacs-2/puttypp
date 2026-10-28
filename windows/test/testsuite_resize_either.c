#include "testutil.h"
#include "testassert.h"
#include "stubterminal.h"

static const Conf initial_conf = {RESIZE_EITHER, 80, 24, false, false, {12, ""}, 0, false, false, false, PROT_SSH, "b"};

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
    return true;
}

void testsuite_resize_either() {
    Pane *pane = testutil_init_suite(&initial_conf);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    /* cosmetic reconfigure does not change term size. */
    testutil_reconfigure_term(change_term_window_border);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    /* reconfigure term size at zoomed. */
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 80, 24));
    testutil_reconfigure_term(change_term_size);
    ASSERT_EQUALS(conf_get_int(testutil_get_active_session_conf(pane), CONF_window_border), 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 40, 12));

    /* reconfigure term size at normal. */
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(81, 24, 14, 24));
    testutil_reconfigure_term(change_term_size_to_default);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_resize_frame(960, 540); // 948x520, font 14x24, term 67x19
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 1. resize */
    testutil_resize_frame(1150, 660);
    ASSERT_TRUE(testutil_check_snapped_layout(81, 24, 14, 24));
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 2. SHOW_ZOOM, SHOW_RESTORE */
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 3. toggle_fullscreen, toggle_fullscreen */
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 4. SCALE_150_DPI, SHOW_ZOOM, SCALE_100_DPI, SHOW_RESTORE */
    testutil_change_dpi(SCALE_150_DPI);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1422, 780, 21, 36, 67, 19));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_change_dpi(SCALE_100_DPI);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 5. resize+alt, SHOW_ZOOM, SHOW_RESTORE */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 17, 31));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(81, 24, 14, 24));
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 6. resize+alt, SHOW_ZOOM, SHOW_RESTORE+alt */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 17, 31));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_show_frame(SHOW_RESTORE);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 17, 31));
    testutil_show_frame(SHOW_ZOOM);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 7. resize(900, 500)+alt, SCALE_200_DPI, SHOW_ZOOM, SCALE_100_DPI, SHOW_RESTORE+alt */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(900, 500);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 13, 22));
    testutil_change_dpi(SCALE_200_DPI);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1762, 964, 26, 46, 67, 19));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_change_dpi(SCALE_100_DPI);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_show_frame(SHOW_RESTORE);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 13, 22));
    testutil_show_frame(SHOW_ZOOM);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    int new_session_index = testutil_new_session(pane, &initial_conf);
    testutil_activate_session(pane, 0);

    /* 8. resize+alt, split, resize+alt */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 17, 31));
    Pane *new_pane = testutil_self_split_session(pane, new_session_index);
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(960, 540);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 33, 19, 14, 24));
    testutil_merge_panes(pane, new_pane);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 9. SHOW_ZOOM, split */
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 68, 42, 14, 24));
    testutil_show_frame(SHOW_RESTORE);
    testutil_merge_panes(pane, new_pane);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 10. split, SHOW_ZOOM, merge */
    new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 33, 19, 14, 24));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 68, 42, 14, 24));
    testutil_merge_panes(pane, new_pane);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 68, 42));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* 11. split, SCALE_150_DPI, SHOW_ZOOM, merge, SHOW_RESTORE */
    new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 33, 19, 14, 24));
    testutil_change_dpi(SCALE_150_DPI);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 33, 19, 21, 36));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 45, 27, 21, 36));
    testutil_merge_panes(pane, new_pane);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 45, 27));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 21, 36));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 1. inactivate, resize, SHOW_ZOOM, activate */
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(1150, 660);
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 2. inactivate, resize, SCALE_150_DPI, SHOW_ZOOM, activate */
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(1150, 660);
    testutil_change_dpi(SCALE_150_DPI);
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 3. inactivate, resize, activate */
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(1150, 660);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1144, 640, 14, 24, 81, 24));
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 4. inactivate, resize, SCALE_150_DPI, activate */
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(1150, 660);
    testutil_change_dpi(SCALE_150_DPI);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1716, 960, 21, 36, 81, 24));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 5. SHOW_ZOOM, inactivate, SHOW_RESTORE, resize, activate */
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, new_session_index);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(1150, 660);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1144, 640, 14, 24, 81, 24));
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 6. SHOW_ZOOM, inactivate, SHOW_RESTORE, resize, SCALE_150_DPI, activate */
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, new_session_index);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(1150, 660);
    testutil_change_dpi(SCALE_150_DPI);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1716, 960, 21, 36, 81, 24));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 7. resize+alt, SHOW_ZOOM, inactivate, SHOW_RESTORE, resize, activate */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, new_session_index);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(900, 500);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(892, 496, 17, 31, 51, 13));
    testutil_show_frame(SHOW_ZOOM);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 8. resize+alt, SHOW_ZOOM, inactivate, SHOW_RESTORE, resize, SCALE_150_DPI, activate */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, new_session_index);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(900, 500);
    testutil_change_dpi(SCALE_150_DPI);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1338, 744, 21, 36, 63, 18));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 9. resize+alt, inactivate, resize, SHOW_ZOOM, activate, restore */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(900, 500);
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(63, 18, 14, 24));
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 10. resize+alt, inactivate, resize, SHOW_ZOOM, activate, restore+alt */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(900, 500);
    testutil_show_frame(SHOW_ZOOM);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_show_frame(SHOW_RESTORE);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 13, 22));
    testutil_show_frame(SHOW_ZOOM);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 11. resize+alt, inactivate, resize, SHOW_ZOOM, SCALE_150_DPI, activate, restore+alt */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_activate_session(pane, new_session_index);
    testutil_resize_frame(900, 500);
    testutil_show_frame(SHOW_ZOOM);
    testutil_change_dpi(SCALE_150_DPI);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 67, 19));
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_show_frame(SHOW_RESTORE);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 19, 35));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_show_frame(SHOW_ZOOM);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    /* A 12. resize+alt, SHOW_ZOOM, SCALE_150_DPI, inactivate, SHOW_RESTORE, resize, activate */
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(1150, 660);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_show_frame(SHOW_ZOOM);
    testutil_change_dpi(SCALE_150_DPI);
    testutil_activate_session(pane, new_session_index);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(1350, 900);
    testutil_activate_session(pane, 0);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1333, 868, 21, 36, 63, 22));
    testutil_change_dpi(SCALE_100_DPI);
    testutil_show_frame(SHOW_ZOOM);
    testutil_show_frame(SHOW_RESTORE);
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(67, 19, 14, 24));

    testutil_uninit_suite();
}
