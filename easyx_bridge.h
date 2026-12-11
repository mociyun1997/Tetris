#ifndef EASYX_BRIDGE_H // 防止该头文件被重复包含。
#define EASYX_BRIDGE_H // 定义头文件唯一包含保护宏。

#ifdef __cplusplus // 仅在 C++ 编译环境下进入兼容声明处理。
extern "C" { // 声明后续函数使用 C 语言链接方式，供 C 程序调用。
#endif // 结束条件编译或头文件包含保护。

void easyx_init(int width, int height, const char *title); // 声明供 C 主程序调用的 EasyX 图形桥接函数。
void easyx_clear(unsigned int color); // 声明供 C 主程序调用的 EasyX 图形桥接函数。
void easyx_fill_rect(int x, int y, int width, int height, // 声明供 C 主程序调用的 EasyX 图形桥接函数。
                     unsigned int fill_color, unsigned int line_color); // 声明桥接接口参数或结束接口作用域。
void easyx_text(int x, int y, const char *text, int height, // 声明供 C 主程序调用的 EasyX 图形桥接函数。
                unsigned int color); // 声明桥接接口参数或结束接口作用域。
void easyx_present(void); // 声明供 C 主程序调用的 EasyX 图形桥接函数。
void easyx_close(void); // 声明供 C 主程序调用的 EasyX 图形桥接函数。

#ifdef __cplusplus // 仅在 C++ 编译环境下进入兼容声明处理。
} // 开始或结束 C/C++ 兼容声明作用域。
#endif // 结束条件编译或头文件包含保护。

#endif // 结束条件编译或头文件包含保护。
