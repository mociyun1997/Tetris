#include <easyx.h> // 包含 EasyX 图形库的核心声明和绘图接口。
#include <tchar.h> // 包含宽字符宏，用于适配 EasyX 的字符类型。

#include "easyx_bridge.h" // 引入桥接接口声明，使 C 代码能够调用 C++ 实现的图形函数。

extern "C" void easyx_init(int width, int height, const char *title) // 以 C 语言接口初始化 EasyX 窗口并开启批量绘图。
{ // 开始或结束当前函数的代码作用域。
    initgraph(width, height); // 创建指定宽高的 EasyX 图形窗口。
    SetWindowTextA(GetHWnd(), title); // 使用传入标题设置 Windows 窗口标题。
    setbkmode(TRANSPARENT); // 设置文字为透明背景模式。
    BeginBatchDraw(); // 开始批量绘图，减少画面闪烁，将图形绘制操作缓存到内存中，直到调用 FlushBatchDraw() 才显示到窗口。
} // 开始或结束当前函数的代码作用域.

extern "C" void easyx_clear(unsigned int color) // 以 C 语言接口清空画面并设置背景色。
{ // 开始或结束当前函数的代码作用域。
    setbkcolor(static_cast<COLORREF>(color)); // 将 EasyX 背景颜色转换为窗口颜色格式。
    cleardevice(); // 清除窗口中的所有绘图内容。
} // 开始或结束当前函数的代码作用域.把这个窗口清理干净，并将背景颜色设置为指定的颜色。

extern "C" void easyx_fill_rect(int x, int y, int width, int height, // 以 C 语言接口绘制带边框的实心矩形。
                                 unsigned int fill_color, // 执行 EasyX 桥接函数中的相应图形操作。
                                 unsigned int line_color) // 执行 EasyX 桥接函数中的相应图形操作。
{ // 开始或结束当前函数的代码作用域。
    setlinecolor(static_cast<COLORREF>(line_color)); // 设置矩形边框颜色。
    setfillcolor(static_cast<COLORREF>(fill_color)); // 设置矩形内部填充颜色。
    solidrectangle(x, y, x + width, y + height); // 绘制一个实心矩形及其边框。
} // 开始或结束当前函数的代码作用域.

extern "C" void easyx_text(int x, int y, const char *text, int height, // 以 C 语言接口设置字体和文字颜色并绘制文本。
                            unsigned int color) // 执行 EasyX 桥接函数中的相应图形操作。
{ // 开始或结束当前函数的代码作用域。
    settextcolor(static_cast<COLORREF>(color)); // 设置后续绘制文字的颜色。
    settextstyle(height, 0, _T("Consolas")); // 设置 Consolas 字体及文字高度。
    outtextxy(x, y, text); // 在指定坐标绘制传入的文本。
} // 开始或结束当前函数的代码作用域。

extern "C" void easyx_present(void) // 以 C 语言接口刷新批量绘图缓冲区到窗口。
{ // 开始或结束当前函数的代码作用域。
    FlushBatchDraw(); // 将缓存中的全部图形一次性刷新到窗口。
} // 开始或结束当前函数的代码作用域。

extern "C" void easyx_close(void) // 以 C 语言接口结束批量绘图并关闭图形窗口。
{ // 开始或结束当前函数的代码作用域。
    EndBatchDraw(); // 结束批量绘图并释放相关绘图状态。
    closegraph(); // 关闭 EasyX 图形窗口。
} // 开始或结束当前函数的代码作用域。
