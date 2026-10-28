#include "testutil.h"
#include "testassert.h"
#include "stubterminal.h"

static const Conf initial_conf = {RESIZE_TERM, 80, 24, false, true, {12, ""}, 0, false, false, false, PROT_SSH, "b"};

static bool set_term_fullscreen_scroll_bar(Conf *conf) {
    conf_set_bool(conf, CONF_scrollbar_in_fullscreen, true);
    return true;
}

static bool clear_term_fullscreen_scroll_bar(Conf *conf) {
    conf_set_bool(conf, CONF_scrollbar_in_fullscreen, false);
    return true;
}

void testsuite_fullscreen() {
    Pane *pane = testutil_init_suite(&initial_conf);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    /* 1. flip_fullscreen, flip_fullscreen */
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 44));
    ASSERT_TRUE(testutil_check_fullscreen_item_checked());
    testutil_flip_fullscreen();
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));
    ASSERT_FALSE(testutil_check_fullscreen_item_checked());

    /* 2. flip_fullscreen, SHOW_RESTORE */
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 44));
    ASSERT_TRUE(testutil_check_fullscreen_item_checked());
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));
    ASSERT_FALSE(testutil_check_fullscreen_item_checked());

    /* 3. clear_term_fullscreen_scroll_bar, flip_fullscreen, set_term_fullscreen_scroll_bar, flip_fullscreen */
    testutil_reconfigure_term(clear_term_fullscreen_scroll_bar);
    testutil_flip_fullscreen();
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 137, 44));
    testutil_reconfigure_term(set_term_fullscreen_scroll_bar);
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 44));
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    /* 4. SHOW_ZOOM, flip_fullscreen, flip_fullscreen, SHOW_RESTORE */
    testutil_show_frame(SHOW_ZOOM);
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 42));
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 44));
    testutil_flip_fullscreen();
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 42));
    testutil_show_frame(SHOW_RESTORE);
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_reconfigure_term(clear_term_fullscreen_scroll_bar);
    int new_session_index = testutil_new_session(pane, &initial_conf);

    /* 5. flip_fullscreen, activate_session(0), flip_fullscreen */
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 44));
    testutil_activate_session(pane, 0);
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 137, 44));
    testutil_flip_fullscreen();
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));
    testutil_activate_session(pane, new_session_index);

    /* 6. flip_fullscreen, self_split, merge_panes, flip_fullscreen */
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    Pane *new_pane = testutil_self_split_session(pane, new_session_index);
    ASSERT_FALSE(testutil_check_scroll_bar_visible(pane));
    ASSERT_FALSE(testutil_check_scroll_bar_visible(new_pane));
    testutil_merge_panes(pane, new_pane);
    ASSERT_TRUE(testutil_check_scroll_bar_visible(pane));
    ASSERT_TRUE(testutil_check_unsnapped_layout_by_term(1920, 1080, 136, 44));
    testutil_flip_fullscreen();
    ASSERT_TRUE(testutil_check_snapped_layout(80, 24, 14, 24));

    testutil_uninit_suite();
}
