#include "testutil.h"
#include "testassert.h"
#include "stubterminal.h"

static const Conf initial_conf = {RESIZE_TERM, 80, 24, false, false, {12, ""}, 0, false, false, false, PROT_SSH, "b"};
static const Conf initial_conf2 = {RESIZE_EITHER, 80, 24, false, false, {12, ""}, 0, false, false, false, PROT_SSH, "b"};

static bool change_font_size(Conf *conf) {
    FontSpec fontspec = *conf_get_fontspec(conf, CONF_font);
    fontspec.height = 14;
    conf_set_fontspec(conf, CONF_font, &fontspec);
    return true;
}

static bool change_font_size_and_resize_font(Conf *conf) {
    change_font_size(conf);
    conf_set_int(conf, CONF_resize_action, RESIZE_FONT);
    return true;
}

static bool revert_font_size(Conf *conf) {
    FontSpec fontspec = *conf_get_fontspec(conf, CONF_font);
    fontspec.height = 12;
    conf_set_fontspec(conf, CONF_font, &fontspec);
    return true;
}

static bool revert_font_size_and_resize_either(Conf *conf) {
    revert_font_size(conf);
    conf_set_int(conf, CONF_resize_action, RESIZE_EITHER);
    return true;
}

static bool change_resize_action_term(Conf *conf) {
    conf_set_int(conf, CONF_resize_action, RESIZE_TERM);
    return true;
}

static bool change_resize_action_font(Conf *conf) {
    conf_set_int(conf, CONF_resize_action, RESIZE_FONT);
    return true;
}

static bool change_resize_action_either(Conf *conf) {
    conf_set_int(conf, CONF_resize_action, RESIZE_EITHER);
    return true;
}

static bool cancel_reconfig(Conf *) {
    return false;
}

void testsuite_reconfig() {
    Pane *pane = testutil_init_suite(&initial_conf);
    testutil_reconfigure_term(cancel_reconfig);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24)); //1130X640

    // term -> font, normal
    testutil_reconfigure_term(change_font_size_and_resize_font);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 16, 27)); //1290X712
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 11, 19)); //890X520

    // font -> term, normal
    testutil_reconfigure_term(change_resize_action_term);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 16, 27)); //1290X712

    // term -> either, normal
    testutil_reconfigure_term(revert_font_size_and_resize_either);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24)); //1130X640
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(960, 540);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 11, 19));

    // either -> term, normal
    testutil_reconfigure_term(change_resize_action_term);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 80, 24));

    // term -> either, maximized
    testutil_reconfigure_term(change_resize_action_either);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 80, 24));

    // either -> term, maximized
    testutil_reconfigure_term(change_resize_action_term);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 80, 24));

    // term -> font, maximized
    testutil_reconfigure_term(change_resize_action_font);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 80, 24));

    // font -> term, maximized
    testutil_reconfigure_term(change_resize_action_term);
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_font(1920, 1080, 14, 24, 80, 24));
    testutil_show_frame(SHOW_RESTORE);

    testutil_reconfigure_term(change_resize_action_font);
    int new_session_index = testutil_new_session(pane, &initial_conf);
    Pane *new_pane = testutil_self_split_session(pane, new_session_index);

    // term -> font, multi pane
    testutil_reconfigure_term(change_resize_action_font);
    ASSERT_TRUE(testutil_check_session_layout(pane, 80, 24, 6, 24));
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 80, 24, 6, 24));
    testutil_resize_frame(960, 540);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 80, 24, 5, 19));

    // font -> term, multi panne
    testutil_reconfigure_term(change_resize_action_term);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 33, 19, 14, 24));
    testutil_set_focused_pane(pane);

    // font -> either, multi pane
    testutil_reconfigure_term(change_resize_action_either);
    ASSERT_TRUE(testutil_check_session_layout(new_pane, 33, 19, 14, 24));

    testutil_uninit_suite();
}

void testsuite_reconfig_either() {
    testutil_init_suite(&initial_conf2);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24)); //1130X640

    testutil_reconfigure_term(change_resize_action_font);
    testutil_show_frame(SHOW_ZOOM);
    testutil_reconfigure_term(change_font_size);
    testutil_reconfigure_term(change_resize_action_either);
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(70, 21, 16, 27)); //1290X712

    testutil_reconfigure_term(revert_font_size);
    testutil_resize_frame(1130, 640);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));
    testutil_hold_modifier_key(MODIFIER_KEY_ALT);
    testutil_resize_frame(960, 540);
    testutil_hold_modifier_key(MODIFIER_KEY_NONE);
    testutil_reconfigure_term(change_font_size);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 16, 27));
    testutil_reconfigure_term(revert_font_size);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_uninit_suite();
}