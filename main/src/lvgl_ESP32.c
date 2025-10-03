#include "./main/include/lvgl_ESP32.H"


/**
 * Initialize the Hardware Abstraction Layer (HAL) for the LVGL graphics
 * library
 */
lv_display_t * hal_init(int32_t w, int32_t h)
{

  lv_group_set_default(lv_group_create());

  lv_display_t * disp = lv_sdl_window_create(w, h);

  lv_indev_t * mouse = lv_sdl_mouse_create();
  lv_indev_set_group(mouse, lv_group_get_default());
  lv_indev_set_display(mouse, disp);
  lv_display_set_default(disp);

  
  LV_IMAGE_DECLARE(mouse_cursor_icon); /*Declare the image file.*/
  lv_obj_t * cursor_obj;
  cursor_obj = lv_image_create(lv_screen_active()); /*Create an image object for the cursor */
  lv_image_set_src(cursor_obj, &mouse_cursor_icon);           /*Set the image source*/
  lv_indev_set_cursor(mouse, cursor_obj);             /*Connect the image  object to the driver*/

  lv_indev_t * mousewheel = lv_sdl_mousewheel_create();
  lv_indev_set_display(mousewheel, disp);
  lv_indev_set_group(mousewheel, lv_group_get_default());

  lv_indev_t * kb = lv_sdl_keyboard_create();
  lv_indev_set_display(kb, disp);
  lv_indev_set_group(kb, lv_group_get_default());

  return disp;
}


//个人代码
void create_main_screen(AppContext* ctx) {
    ctx->main_scr = lv_obj_create(NULL);
    
    // 标题
    lv_obj_t* title = lv_label_create(ctx->main_scr);
    lv_label_set_text(title, "ZZ Laser Demo");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    
    // SD卡浏览按钮
    lv_obj_t* btn_sd = lv_btn_create(ctx->main_scr);
    lv_obj_set_size(btn_sd, 180, 60);
    lv_obj_align(btn_sd, LV_ALIGN_CENTER, 0, -50);
    lv_obj_add_event_cb(btn_sd, sd_btn_cb, LV_EVENT_CLICKED, ctx);
    
    lv_obj_t* label_sd = lv_label_create(btn_sd);
    lv_label_set_text(label_sd, "Virtual SD Browser");
    lv_obj_center(label_sd);
    
    // 绘图按钮
    lv_obj_t* btn_draw = lv_btn_create(ctx->main_scr);
    lv_obj_set_size(btn_draw, 180, 60);
    lv_obj_align(btn_draw, LV_ALIGN_CENTER, 0, 50);
    lv_obj_add_event_cb(btn_draw, draw_btn_cb, LV_EVENT_CLICKED, ctx);
    
    lv_obj_t* label_draw = lv_label_create(btn_draw);
    lv_label_set_text(label_draw, "Drawing Board");
    lv_obj_center(label_draw);
}

// SD按钮回调
 void sd_btn_cb(lv_event_t* e) {
    AppContext* ctx = (AppContext*)lv_event_get_user_data(e);
    create_file_browser(ctx);
    lv_scr_load_anim(ctx->file_scr, LV_SCR_LOAD_ANIM_MOVE_LEFT, 300, 0, false);
    ctx->state = FILE_BROWSER;
}

// 绘图按钮回调
void draw_btn_cb(lv_event_t* e) {
    AppContext* ctx = (AppContext*)lv_event_get_user_data(e);
    create_drawing_board(ctx);
    lv_scr_load_anim(ctx->draw_scr, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 300, 0, false);
    ctx->state = DRAWING_BOARD;
}

// 返回按钮回调
void back_btn_cb(lv_event_t* e) {
    AppContext* ctx = (AppContext*)lv_event_get_user_data(e);
    lv_scr_load_anim(ctx->main_scr, LV_SCR_LOAD_ANIM_FADE_IN, 300, 0, false);
    ctx->state = MAIN_MENU;
}


void create_file_browser(AppContext* ctx) {
    ctx->file_scr = lv_obj_create(NULL);
    
    // 标题
    lv_obj_t* title = lv_label_create(ctx->file_scr);
    lv_label_set_text(title, "Virtual SD Card Browser");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    
    // 文件列表容器
    lv_obj_t* list = lv_list_create(ctx->file_scr);
    lv_obj_set_size(list, 400, 300);
    lv_obj_align(list, LV_ALIGN_CENTER, 0, 0);
    
    // 添加虚拟文件项
    for(int i = 0; i < VIRTUAL_FILE_COUNT; i++) {
        const char* icon = virtual_files[i].is_dir ? LV_SYMBOL_DIRECTORY : LV_SYMBOL_FILE;
        
        // 创建带大小的文本
        char buf[128];
        if(virtual_files[i].is_dir) {
            snprintf(buf, sizeof(buf), "%s %s", icon, virtual_files[i].name);
        } else {
            // 格式化文件大小
            char size_str[16];
            if(virtual_files[i].size > 1024 * 1024) {
                snprintf(size_str, sizeof(size_str), "%.1fMB", virtual_files[i].size/(1024.0f*1024));
            } else {
                snprintf(size_str, sizeof(size_str), "%.1fKB", virtual_files[i].size/1024.0f);
            }
            snprintf(buf, sizeof(buf), "%s %s (%s)", icon, virtual_files[i].name, size_str);
        }
        
        lv_obj_t* btn = lv_list_add_btn(list, NULL, buf);
        lv_obj_add_event_cb(btn, virtual_file_select_cb, LV_EVENT_CLICKED, (void*)(intptr_t)i);
    }
    
    // 返回按钮
    lv_obj_t* btn_back = lv_btn_create(ctx->file_scr);
    lv_obj_set_size(btn_back, 120, 40);
    lv_obj_align(btn_back, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_add_event_cb(btn_back, back_btn_cb, LV_EVENT_CLICKED, ctx);
    
    lv_obj_t* lbl_back = lv_label_create(btn_back);
    lv_label_set_text(lbl_back, "Back");
    lv_obj_center(lbl_back);
}

void msgbox_close_event_cb(lv_event_t * e) {
    lv_obj_t * btn = lv_event_get_target(e);
    lv_obj_t * mbox = lv_obj_get_parent(btn);
    lv_obj_del(mbox);
}

void virtual_file_select_cb(lv_event_t* e) {
    uint32_t index = (uint32_t)(intptr_t)lv_event_get_user_data(e);
    const VirtualFile* file = &virtual_files[index];
    
    char info[128];
    if(file->is_dir) {
        snprintf(info, sizeof(info), "Directory: %s", file->name);
    } else {
        snprintf(info, sizeof(info), "File: %s\nSize: %u bytes", file->name, file->size);
    }
    
    // 创建简单的消息框容器
    lv_obj_t * mbox = lv_obj_create(lv_scr_act());
    lv_obj_set_size(mbox, 300, 150);
    lv_obj_center(mbox);
    lv_obj_set_style_bg_color(mbox, lv_color_white(), 0);
    lv_obj_set_style_border_width(mbox, 2, 0);
    
    // 添加标题
    lv_obj_t * title = lv_label_create(mbox);
    lv_label_set_text(title, "File Selected");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    
    // 添加内容
    lv_obj_t * content = lv_label_create(mbox);
    lv_label_set_text(content, info);
    lv_label_set_long_mode(content, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(content, 250);
    lv_obj_align(content, LV_ALIGN_TOP_MID, 0, 40);
    
    // 添加关闭按钮
    lv_obj_t * close_btn = lv_btn_create(mbox);
    lv_obj_set_size(close_btn, 80, 30);
    lv_obj_align(close_btn, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_t * btn_label = lv_label_create(close_btn);
    lv_label_set_text(btn_label, "Close");
    lv_obj_center(btn_label);
    
    // 添加关闭事件
    lv_obj_add_event_cb(close_btn, msgbox_close_event_cb, LV_EVENT_CLICKED, mbox);
}

// 绘图板实现
void create_drawing_board(AppContext* ctx) {
    ctx->draw_scr = lv_obj_create(NULL);
    
    // 标题
    lv_obj_t* title = lv_label_create(ctx->draw_scr);
    lv_label_set_text(title, "Drawing Board - Click and Drag to Draw");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    
    // 创建画布
    static lv_color_t cbuf[800 * 480];  // 适配窗口大小
    lv_obj_t* canvas = lv_canvas_create(ctx->draw_scr);
    lv_canvas_set_buffer(canvas, cbuf, 700, 350, LV_COLOR_FORMAT_ARGB8888);
    lv_obj_align(canvas, LV_ALIGN_CENTER, 0, 20);
    
    // 初始化白色背景
    lv_canvas_fill_bg(canvas, lv_color_white(), LV_OPA_COVER);
    
    // 触摸事件处理
    lv_obj_add_event_cb(canvas, draw_event_cb, LV_EVENT_ALL, canvas);
    
    // 返回按钮
    lv_obj_t* btn_back = lv_btn_create(ctx->draw_scr);
    lv_obj_set_size(btn_back, 120, 40);
    lv_obj_align(btn_back, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_add_event_cb(btn_back, back_btn_cb, LV_EVENT_CLICKED, ctx);
    
    lv_obj_t* lbl_back = lv_label_create(btn_back);
    lv_label_set_text(lbl_back, "Back");
    lv_obj_center(lbl_back);
}

void draw_event_cb(lv_event_t* e) {
    lv_obj_t* canvas = lv_event_get_target(e);
    lv_indev_t* indev = lv_indev_get_act();

    if(indev == NULL) return;
    
    lv_point_t point;
    lv_indev_get_point(indev, &point);
    
    // 将屏幕坐标转换为画布本地坐标
    lv_point_t canvas_point_int = point; // 创建副本
    lv_obj_transform_point(canvas, &canvas_point_int, LV_OBJ_POINT_TRANSFORM_FLAG_RECURSIVE);
    
    // 使用 lv_point_precise_t 替代 lv_point_t
    static lv_point_precise_t prev_point = {0.0f, 0.0f};
    lv_point_precise_t canvas_point_precise;
    canvas_point_precise.x = (float)canvas_point_int.x;
    canvas_point_precise.y = (float)canvas_point_int.y;
    
    switch(lv_event_get_code(e)) {
    case LV_EVENT_PRESSED:
        prev_point.x = canvas_point_precise.x;
        prev_point.y = canvas_point_precise.y;
        break;
        
    case LV_EVENT_PRESSING: {
        // 初始化绘图层
        lv_layer_t layer;
        lv_canvas_init_layer(canvas, &layer);
        
        // 初始化线条描述符
        lv_draw_line_dsc_t line_dsc;
        lv_draw_line_dsc_init(&line_dsc);
        line_dsc.color = lv_color_black();
        line_dsc.width = 3;
        
        // 使用 lv_point_precise_t 设置起点和终点
        line_dsc.p1 = prev_point;           // 起点
        line_dsc.p2 = canvas_point_precise; // 终点
        
        // 绘制线段
        lv_draw_line(&layer, &line_dsc);
        
        // 完成图层绘制
        lv_canvas_finish_layer(canvas, &layer);
        
        prev_point.x = canvas_point_precise.x;
        prev_point.y = canvas_point_precise.y;
        lv_obj_invalidate(canvas);
        break;
    }
        
    default:
        break;
    }
}