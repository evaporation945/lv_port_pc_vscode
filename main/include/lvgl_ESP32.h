#ifndef __lvgl_ESP32_H__   // 检查是否已定义过该宏
#define __lvgl_ESP32_H__   // 若未定义，则定义该宏

// 头文件内容（函数声明、宏定义、结构体等）
/*********************
 *      DEFINES
 *********************/
#include <stdlib.h>
#include <stdio.h>
#ifdef _MSC_VER
  #include <Windows.h>
#else
  #include <unistd.h>
  #include <pthread.h>
#endif

#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"

// 系统状态机
typedef enum {
    MAIN_MENU,
    FILE_BROWSER,
    DRAWING_BOARD
} AppState_t;

// 全局结构体
typedef struct {
    AppState_t state;
    lv_obj_t* main_scr;
    lv_obj_t* file_scr;
    lv_obj_t* draw_scr;
} AppContext;

// 虚拟文件系统结构
typedef struct {
    const char* name;
    uint32_t size;
    bool is_dir;
} VirtualFile;

// 虚拟文件列表
static const VirtualFile virtual_files[] = {
    {"Documents/", 0, true},
    {"image1.jpg", 102400, false},
    {"report.pdf", 512000, false},
    {"Music/", 0, true},
    {"data_log.csv", 25600, false},
    {"config.ini", 1200, false},
    {"backup.zip", 2048000, false},
};
#define VIRTUAL_FILE_COUNT (sizeof(virtual_files)/sizeof(virtual_files[0]))

// 函数声明
void create_main_screen(AppContext* ctx);
void create_file_browser(AppContext* ctx);
void create_drawing_board(AppContext* ctx);
void sd_btn_cb(lv_event_t* e);
void draw_btn_cb(lv_event_t* e);
void back_btn_cb(lv_event_t* e);
void virtual_file_select_cb(lv_event_t* e);
void draw_event_cb(lv_event_t* e);
lv_display_t * hal_init(int32_t w, int32_t h);
void msgbox_close_event_cb(lv_event_t * e);
#endif // __lvgl_ESP32_H__