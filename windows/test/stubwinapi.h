#ifndef STUBAPI_H
#define STUBAPI_H

#define STUBWINAPI_WINDOW_BORDER 5
#define STUBWINAPI_WINDOW_TITLE 30
#define STUBWINAPI_WINDOW_VSCROLL 10
#define STUBWINAPI_WINDOW_HSCROLL 10
#define STUBWINAPI_WINDOW_EDGE 2

void stubwinapi_resource_add_icon(int id);
void stubwinapi_resource_add_bitmap(int id, int cx, int cy);

void stubwinapi_update_windows();
void stubwinapi_set_message_box_result(int result);
int stubwinapi_set_monitor_dpi(int dpi);

void stubwinapi_set_key_down(int vk);
void stubwinapi_set_key_up(int vk);

#endif
