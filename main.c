#include <stdbool.h>//提供bool,true,false等函数的定义；
#include <stdlib.h>//标准库函数，提供srand(void)函数的定义，rand()函数的定义；
#include <string.h>//字符串处理函数,提供memset(),memcpy()函数的定义；
#include <stdio.h>//标准输入输出函数，提供snprintf()函数的定义；
#include <time.h>//时间函数，获取当前时间作为随机数种子，保证每次生成的随机数不同；
#include <windows.h>//Windows API函数，包含一些Windows特定的函数；
#include "easyx_bridge.h"//编写的easyx_bridge.h头文件，提供了EasyX图形库的封装函数。

#define BOARD_WIDTH 13//定义游戏棋盘的宽度为13个单元格；
#define BOARD_HEIGHT 21//定义游戏棋盘的高度为21个单元格；
#define CELL_SIZE 30//定义每个单元格的大小为30像素；
#define WINDOW_WIDTH 560//定义游戏窗口的宽度为560像素；
#define WINDOW_HEIGHT 674//定义游戏窗口的高度为674像素；
#define BOARD_LEFT 24//定义游戏棋盘的左边界为24像素；
#define BOARD_TOP 20//定义游戏棋盘的上边界为20像素；
#define LINES_PER_LEVEL 10//每消除10行提升一个等级；
#define INITIAL_GRAVITY_INTERVAL 650//定义初始自动下降间隔，单位为毫秒；
#define GRAVITY_INTERVAL_STEP 50//每提升一个等级缩短的自动下降间隔；
#define MIN_GRAVITY_INTERVAL 100//定义自动下降间隔下限，单位为毫秒；

#define GAME_BACKGROUND 0xFF9800//定义游戏窗口背景颜色为蓝色；
#define BOARD_BACKGROUND 0xB54A00//定义棋盘空格背景颜色为深蓝色；
#define COLOR_PANEL 0xFF9800//定义游戏面板颜色为蓝色；
#define COLOR_GRID 0xFFFFFF//定义游戏棋盘网格颜色为白色；
#define COLOR_TEXT 0xE8EDF7//定义游戏文本颜色；
#define COLOR_ACCENT 0x55D6BE//定义游戏强调颜色；

typedef struct { // 定义保存游戏运行状态的结构体类型。
    int board[BOARD_HEIGHT][BOARD_WIDTH];//定义游戏棋盘的二维数组，存储每个单元格的状态；
    int current_piece;//定义当前下落的方块类型；
    int rotation;//定义方块的旋转状态；
    int piece_x;//定义方块的X坐标；
    int piece_y;//定义方块的Y坐标；
    unsigned long long score;//记录当前对局的累计分数；
    int lines_cleared;//记录当前对局累计消除的行数；
    int level;//记录当前游戏等级；
    bool game_over;//定义游戏是否结束；
} Game;//定义游戏结构体，包含游戏的各种状态信息；

static const int PIECES[7][4][4] = { // 定义七种方块的基础二维形状数据。
    { // 开始一个新的代码作用域。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {1, 1, 1, 1}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    }, // 执行当前游戏逻辑或更新运行状态。
    { // 开始一个新的代码作用域。
        {1, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {1, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    }, // 执行当前游戏逻辑或更新运行状态。
    { // 开始一个新的代码作用域。
        {0, 0, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {1, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    }, // 执行当前游戏逻辑或更新运行状态。
    { // 开始一个新的代码作用域。
        {0, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    }, // 执行当前游戏逻辑或更新运行状态。
    { // 开始一个新的代码作用域。
        {0, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {1, 1, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    }, // 执行当前游戏逻辑或更新运行状态。
    { // 开始一个新的代码作用域。
        {0, 1, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {1, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    }, // 执行当前游戏逻辑或更新运行状态。
    { // 开始一个新的代码作用域。
        {1, 1, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 1, 1, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0}, // 执行当前游戏逻辑或更新运行状态。
        {0, 0, 0, 0} // 执行当前游戏逻辑或更新运行状态。
    } // 结束当前代码块。
};//定义七种不同类型的方块，每种方块由一个4x4的二维数组表示，1表示方块占据的位置，0表示空白位置。

static const unsigned int PIECE_COLORS[7] = { // 定义七种方块对应的显示颜色。
    0x42D9E8,//定义I型方块颜色；
    0x4B83F0,//定义J型方块颜色；
    0xF09A45,//定义L型方块颜色；
    0xF0D84B,//定义O型方块颜色；
    0x53D483,//定义S型方块颜色；
    0xB66DF0,//定义T型方块颜色；
    0xEF5B72//定义Z型方块颜色；
}; // 执行当前游戏逻辑或更新运行状态。

static int piece_bag[7];//定义一个数组，用于存储当前的方块袋，包含七种不同类型的方块；
static int piece_bag_index = 7;//定义一个索引，用于指示当前方块袋中下一个方块的位置，初始值为7，表示需要重新填充方块袋。

static void refill_bag(void)//定义一个函数，用于重新填充方块袋，随机打乱七种不同类型的方块的顺序
{ // 开始一个新的代码作用域。
    int i; // 声明本作用域需要使用的局部变量。

    for (i = 0; i < 7; ++i) { // 循环遍历棋盘、方块或数组中的元素。
        piece_bag[i] = i; // 更新变量、结构体成员或数组元素的值。
    }//将七种不同类型的方块的索引存储到方块袋中，索引从0到6。
    for (i = 6; i > 0; --i) { // 循环遍历棋盘、方块或数组中的元素。
        int j = rand() % (i + 1);//随机生成一个索引j，范围从0到i，用于打乱方块袋中的顺序。
        int temporary = piece_bag[i];//将当前索引i对应的方块类型存储到临时变量temporary中。
        piece_bag[i] = piece_bag[j];//将随机索引j对应的方块类型赋值给当前索引i的位置，实现交换操作。
        piece_bag[j] = temporary;//将临时变量temporary中的方块类型赋值给随机索引j的位置，实现交换操作。
    } // 结束当前代码块。
    piece_bag_index = 0;//将方块袋索引重置为0，表示下一个方块将从方块袋的开头开始获取。
} // 结束当前代码块。

static int next_piece_from_bag(void)//定义一个函数，用于从方块袋中获取下一个方块类型
{ // 开始一个新的代码作用域。
    if (piece_bag_index >= 7) { // 判断条件成立时执行对应的游戏处理。
        refill_bag(); // 执行当前游戏逻辑或更新运行状态。
    }//如果方块袋索引大于等于7，表示方块袋已经用完，需要重新填充方块袋。
    return piece_bag[piece_bag_index++];//返回当前索引对应的方块类型，并将方块袋索引加1，指向下一个方块的位置。
} // 结束当前代码块。

static int cell_at(int piece, int rotation, int x, int y)//定义一个函数，用于获取指定方块在指定旋转状态下的某个单元格的值；
{ // 开始一个新的代码作用域。
    int source_x;//定义源单元格的X坐标；
    int source_y;//定义源单元格的Y坐标；

    switch (rotation % 4) { // 根据旋转状态选择对应的坐标转换分支。
    case 1: // 处理一种方块旋转状态。
        source_x = y; // 更新变量、结构体成员或数组元素的值。
        source_y = 3 - x; // 更新变量、结构体成员或数组元素的值。
        break;//如果旋转状态为1，将源单元格的X坐标设置为y，源单元格的Y坐标设置为3-x，实现顺时针旋转90度。
    case 2: // 处理一种方块旋转状态。
        source_x = 3 - x; // 更新变量、结构体成员或数组元素的值。
        source_y = 3 - y; // 更新变量、结构体成员或数组元素的值。
        break;//如果旋转状态为2，将源单元格的X坐标设置为3-x，源单元格的Y坐标设置为3-y，实现顺时针旋转180度。
    case 3: // 处理一种方块旋转状态。
        source_x = 3 - y; // 更新变量、结构体成员或数组元素的值。
        source_y = x; // 更新变量、结构体成员或数组元素的值。
        break;//如果旋转状态为3，将源单元格的X坐标设置为3-y，源单元格的Y坐标设置为x，实现顺时针旋转270度。
    default: // 执行当前游戏逻辑或更新运行状态。
        source_x = x; // 更新变量、结构体成员或数组元素的值。
        source_y = y; // 更新变量、结构体成员或数组元素的值。
        break;//如果旋转状态为0，将源单元格的X坐标设置为x，源单元格的Y坐标设置为y，不进行旋转。
    } // 结束当前代码块。
    return PIECES[piece][source_y][source_x];//返回指定方块在指定旋转状态下的源单元格的值，1表示方块占据的位置，0表示空白位置。
} // 结束当前代码块。

static bool can_place(const Game *game, int piece, int rotation, int x, int y)//定义一个函数，用于判断指定方块在指定位置和旋转状态下是否可以放置
{ // 开始一个新的代码作用域。
    int row;//定义行变量，用于遍历方块的每一行；
    int column;//定义列变量，用于遍历方块的每一列；

    for (row = 0; row < 4; ++row) { // 循环遍历棋盘、方块或数组中的元素。
        for (column = 0; column < 4; ++column) { // 循环遍历棋盘、方块或数组中的元素。
            if (!cell_at(piece, rotation, column, row)) { // 判断条件成立时执行对应的游戏处理。
                continue;//如果当前单元格为空白位置，继续检查下一个单元格。
            } // 结束当前代码块。
            if (x + column < 0 || x + column >= BOARD_WIDTH || // 判断条件成立时执行对应的游戏处理。
                y + row >= BOARD_HEIGHT) { // 执行当前游戏逻辑或更新运行状态。
                return false;//如果当前单元格超出游戏区域，返回false。
            } // 结束当前代码块。
            if (y + row >= 0 && game->board[y + row][x + column] != 0) { // 判断条件成立时执行对应的游戏处理。
                return false;//如果当前单元格已被占据，返回false。
            } // 结束当前代码块。
        } // 结束当前代码块。
    } // 结束当前代码块。
    return true;//如果所有单元格都符合放置条件，返回true。
} // 结束当前代码块。

static void spawn_piece(Game *game)//定义一个函数，用于生成新的方块并将其放置在游戏区域的顶部
{ // 开始一个新的代码作用域。
    game->current_piece = next_piece_from_bag();//从方块袋中随机获取当前方块类型；
    game->rotation = 0;//将当前方块的旋转状态重置为0，表示初始状态；
    game->piece_x = (BOARD_WIDTH - 4) / 2;//将新方块放置在棋盘水平居中的位置；
    game->piece_y = 0;//将当前方块的Y坐标设置为0，表示方块的上边界位于游戏区域的顶部。
    if (!can_place(game, game->current_piece, game->rotation, // 判断条件成立时执行对应的游戏处理。
                   game->piece_x, game->piece_y)) { // 执行当前游戏逻辑或更新运行状态。
        game->game_over = true;//如果当前方块无法放置在初始位置，表示游戏结束，将游戏状态设置为game_over。
    } // 结束当前代码块。
} // 结束当前代码块。

static void start_game(Game *game) // 声明模块内部使用的静态变量或函数。
{ // 开始一个新的代码作用域。
    memset(game, 0, sizeof(*game));//将游戏结构体的所有成员初始化为0，表示游戏开始时的初始状态；
    game->level = 1;//将游戏等级初始化为1；
    piece_bag_index = 7;//将方块袋索引设置为7，表示需要重新填充方块袋；
    spawn_piece(game);//调用spawn_piece函数生成新的方块并将其放置在游戏区域的顶部。
} // 结束当前代码块。

static int clear_full_lines(Game *game)//定义一个函数，用于检查游戏区域中是否有完整的行，并将其清除
{ // 开始一个新的代码作用域。
    int row; // 声明本作用域需要使用的局部变量。
    int column; // 声明本作用域需要使用的局部变量。
    int cleared_lines = 0;//记录本次清除的行数；

    for (row = BOARD_HEIGHT - 1; row >= 0;) { // 循环遍历棋盘、方块或数组中的元素。
        bool full = true;//定义一个布尔变量full，初始值为true，表示当前行是否完整；
        for (column = 0; column < BOARD_WIDTH; ++column) { // 循环遍历棋盘、方块或数组中的元素。
            if (game->board[row][column] == 0) { // 判断条件成立时执行对应的游戏处理。
                full = false;//如果当前行中有空白单元格，将full设置为false，表示当前行不完整；
                break; // 结束当前 switch 分支并跳出选择结构。
            } // 结束当前代码块。
        } // 结束当前代码块。
        if (!full) { // 判断条件成立时执行对应的游戏处理。
            --row;//如果当前行不完整，继续检查上一行，row减1；
            continue; // 执行当前游戏逻辑或更新运行状态。
        } // 结束当前代码块。

        for (int move_row = row; move_row > 0; --move_row) { // 循环遍历棋盘、方块或数组中的元素。
            memcpy(game->board[move_row], game->board[move_row - 1], // 复制棋盘行或数组中的数据。
                   sizeof(game->board[move_row]));//将当前行的内容替换为上一行的内容，实现行的下移；
        } // 结束当前代码块。
        memset(game->board[0], 0, sizeof(game->board[0]));//将最上面的一行清空，设置为全零，表示该行为空白。
        ++cleared_lines;//当前完整行已被清除，累计行数加一；
    } // 结束当前代码块。

    return cleared_lines;//返回本次消除的总行数；
} // 结束当前代码块。

static void lock_piece(Game *game)//定义一个函数，用于将当前方块固定在游戏区域中，并检查是否有完整的行需要清除
{ // 开始一个新的代码作用域。
    int row; // 声明本作用域需要使用的局部变量。
    int column; // 声明本作用域需要使用的局部变量。
    int cleared_lines;//记录本次消除的行数；

    for (row = 0; row < 4; ++row) { // 循环遍历棋盘、方块或数组中的元素。
        for (column = 0; column < 4; ++column) { // 循环遍历棋盘、方块或数组中的元素。
            if (!cell_at(game->current_piece, game->rotation, column, row)) { // 判断条件成立时执行对应的游戏处理。
                continue;//如果当前单元格为空白位置，继续检查下一个单元格。
            } // 结束当前代码块。
            if (game->piece_y + row < 0) { // 判断条件成立时执行对应的游戏处理。
                game->game_over = true; // 更新变量、结构体成员或数组元素的值。
                return;//如果当前方块的Y坐标加上行索引小于0，表示方块已经超出游戏区域的顶部，游戏结束，将游戏状态设置为game_over并返回。
            } // 结束当前代码块。
            game->board[game->piece_y + row][game->piece_x + column] = // 执行当前游戏逻辑或更新运行状态。
                game->current_piece + 1;//将当前方块的类型存储到游戏区域的对应单元格中，表示该单元格被当前方块占据，类型值为current_piece加1，因为0表示空白单元格。
        } // 结束当前代码块。
    } // 结束当前代码块。

    cleared_lines = clear_full_lines(game);//清除完整行并记录本次消除的行数；
    game->score += 100ULL * (unsigned int)cleared_lines;//每消除一行增加100分；
    game->lines_cleared += cleared_lines;//累计本次消除的行数；
    game->level = game->lines_cleared / LINES_PER_LEVEL + 1;//每累计消除10行提升一个等级；
    spawn_piece(game);//调用spawn_piece函数生成新的方块并将其放置在游戏区域的顶部。
} // 结束当前代码块。

static DWORD gravity_interval(const Game *game)//定义一个函数，用于计算当前游戏等级对应的自动下降间隔
{
    int interval;//定义一个变量interval，用于存储当前等级对应的自动下降间隔；

    if (game->level >=
        (INITIAL_GRAVITY_INTERVAL - MIN_GRAVITY_INTERVAL) /
                GRAVITY_INTERVAL_STEP + 1) {
        return MIN_GRAVITY_INTERVAL;//如果当前等级大于等于最大等级，返回最小自动下降间隔；
    }
    interval = INITIAL_GRAVITY_INTERVAL -
               (game->level - 1) * GRAVITY_INTERVAL_STEP;//根据当前等级计算自动下降间隔，初始间隔减去等级乘以间隔步长；
    return (DWORD)interval;//将计算结果转换为DWORD类型并返回，表示当前等级对应的自动下降间隔。
}

static void draw_block(int x, int y, unsigned int color, int inset) // 声明模块内部使用的静态变量或函数。
{ // 开始一个新的代码作用域。
    easyx_fill_rect(x + inset, y + inset, CELL_SIZE - inset * 2, // 调用 EasyX 桥接函数完成图形或窗口操作。
                    CELL_SIZE - inset * 2, color, 0xFFFFFF);//调用easyx_fill_rect函数绘制一个方块，方块的左上角坐标为(x + inset, y + inset)，宽度和高度为CELL_SIZE减去inset的两倍，颜色为color，边框颜色为白色。
} // 结束当前代码块。

static void draw_game(const Game *game, bool paused)//定义一个函数，用于绘制游戏棋盘及暂停、结束提示
{ // 开始一个新的代码作用域。
    int row;//定义行变量，用于遍历游戏区域的每一行；
    int column;//定义列变量，用于遍历游戏区域的每一列；
    char score_text[32];//保存待绘制的分数字符串；
    char level_text[16];//保存待绘制的等级字符串；

    easyx_clear(GAME_BACKGROUND);//调用easyx_clear函数清除整个游戏窗口，并将背景颜色设置为GAME_BACKGROUND。
    easyx_fill_rect(BOARD_LEFT - 2, BOARD_TOP - 2,//绘制游戏区域的边框，左上角坐标为(BOARD_LEFT - 2, BOARD_TOP - 2)，宽度和高度为
                    BOARD_WIDTH * CELL_SIZE + 4,//宽度为游戏区域的宽度乘以单元格大小加上4个像素，表示边框的厚度；
                    BOARD_HEIGHT * CELL_SIZE + 4,//高度为游戏区域的高度乘以单元格大小加上4个像素，表示边框的厚度；
                    COLOR_GRID, 0xFFFFFF);//颜色为COLOR_GRID，边框颜色为白色。
    easyx_fill_rect(426, BOARD_TOP + 16, 120, 124, COLOR_PANEL, 0x49546A);//绘制分数和等级显示面板；
    easyx_text(438, BOARD_TOP + 26, "SCORE", 22, COLOR_ACCENT);//绘制分数标题；
    snprintf(score_text, sizeof(score_text), "%llu", game->score);//将当前分数转换为文本；
    easyx_text(438, BOARD_TOP + 54, score_text, 26, COLOR_TEXT);//绘制当前累计分数；
    easyx_text(438, BOARD_TOP + 88, "LEVEL", 22, COLOR_ACCENT);//绘制等级标题；
    snprintf(level_text, sizeof(level_text), "%d", game->level);//将当前等级转换为文本；
    easyx_text(438, BOARD_TOP + 116, level_text, 26, COLOR_TEXT);//绘制当前等级；

    for (row = 0; row < BOARD_HEIGHT; ++row) {//遍历游戏区域的每一行，绘制每个单元格的状态；
        for (column = 0; column < BOARD_WIDTH; ++column) {//遍历游戏区域的每个单元格，获取当前单元格的值，表示该单元格的状态，0表示空白，1-7表示不同类型的方块；
            int value_at_cell = game->board[row][column];//获取当前单元格的值，表示该单元格的状态，0表示空白，1-7表示不同类型的方块；
            unsigned int color = value_at_cell == 0//如果当前单元格的值为0，表示该单元格为空白，颜色设置为
                ? BOARD_BACKGROUND//如果当前单元格的值为0，表示该单元格为空白，颜色设置为棋盘深蓝色；
                : PIECE_COLORS[value_at_cell - 1];//否则，颜色设置为对应方块的颜色；
            draw_block(BOARD_LEFT + column * CELL_SIZE, // 调用绘制函数更新游戏画面中的图形元素。
                       BOARD_TOP + row * CELL_SIZE, color, 1);//调用draw_block函数绘制当前单元格，左上角坐标为(BOARD_LEFT + column * CELL_SIZE, BOARD_TOP + row * CELL_SIZE)，颜色为color，边距为1个像素。
        } // 结束当前代码块。
    } // 结束当前代码块。

    if (!game->game_over) {//如果游戏未结束，绘制当前下落的方块；
        for (row = 0; row < 4; ++row) {//遍历当前方块的每一行；
            for (column = 0; column < 4; ++column) { // 循环遍历棋盘、方块或数组中的元素。
                if (cell_at(game->current_piece, game->rotation, column, row)) {//如果当前单元格被当前方块占据，绘制该单元格；
                    draw_block(BOARD_LEFT + (game->piece_x + column) * CELL_SIZE,//调用draw_block函数绘制当前单元格，左上角坐标为(BOARD_LEFT + (game->piece_x + column) * CELL_SIZE, BOARD_TOP + (game->piece_y + row) * CELL_SIZE)，颜色为当前方块的颜色，边距为1个像素。
                               BOARD_TOP + (game->piece_y + row) * CELL_SIZE, // 执行当前游戏逻辑或更新运行状态。
                               PIECE_COLORS[game->current_piece], 1);//调用draw_block函数绘制当前单元格，左上角坐标为(BOARD_LEFT + (game->piece_x + column) * CELL_SIZE, BOARD_TOP + (game->piece_y + row) * CELL_SIZE)，颜色为当前方块的颜色，边距为1个像素。
                } // 结束当前代码块。
            } // 结束当前代码块。
        } // 结束当前代码块。
    } // 结束当前代码块。

    if (paused || game->game_over) { // 判断条件成立时执行对应的游戏处理。
        const char *message = game->game_over ? "GAME OVER" : "PAUSED"; // 更新变量、结构体成员或数组元素的值。
        const char *hint = game->game_over ? "Press R to restart" : "Press P to resume"; // 更新变量、结构体成员或数组元素的值。
        int overlay_x = BOARD_LEFT + 25; // 声明本作用域需要使用的局部变量。
        int overlay_y = BOARD_TOP + 250; // 声明本作用域需要使用的局部变量。

        easyx_fill_rect(overlay_x, overlay_y, 250, 100, // 调用 EasyX 桥接函数完成图形或窗口操作。
                        COLOR_PANEL, 0x49546A); // 执行当前游戏逻辑或更新运行状态。
        easyx_text(overlay_x + 32, overlay_y + 15, message, 24, COLOR_ACCENT); // 调用 EasyX 桥接函数完成图形或窗口操作。
        easyx_text(overlay_x + 24, overlay_y + 55, hint, 15, COLOR_TEXT); // 调用 EasyX 桥接函数完成图形或窗口操作。
    } // 结束当前代码块。

    easyx_present(); // 调用 EasyX 桥接函数完成图形或窗口操作。
} // 结束当前代码块。

static bool key_down(int key) // 声明模块内部使用的静态变量或函数。
{ // 开始一个新的代码作用域。
    return (GetAsyncKeyState(key) & 0x8000) != 0; // 将计算结果或判断结果返回给调用方。
} // 结束当前代码块。

int main(void) // 声明本作用域需要使用的局部变量。
{ // 开始一个新的代码作用域。
    Game game; // 执行当前游戏逻辑或更新运行状态。
    DWORD last_gravity; // 声明本作用域需要使用的局部变量。
    DWORD last_left = 0; // 声明本作用域需要使用的局部变量。
    DWORD last_right = 0; // 声明本作用域需要使用的局部变量。
    DWORD last_soft_drop = 0; // 声明本作用域需要使用的局部变量。
    bool paused = false; // 声明本作用域需要使用的局部变量。
    bool previous_up = false; // 声明本作用域需要使用的局部变量。
    bool previous_space = false; // 声明本作用域需要使用的局部变量。
    bool previous_pause = false; // 声明本作用域需要使用的局部变量。
    bool previous_restart = false; // 声明本作用域需要使用的局部变量。

    srand((unsigned int)time(NULL)); // 使用当前时间初始化随机数种子。
    start_game(&game); // 调用初始化逻辑准备游戏状态。
    easyx_init(WINDOW_WIDTH, WINDOW_HEIGHT, "TETRIS - C / EasyX"); // 调用 EasyX 桥接函数完成图形或窗口操作。
    last_gravity = GetTickCount(); // 更新变量、结构体成员或数组元素的值。

    while (!key_down(VK_ESCAPE)) { // 在满足循环条件期间持续执行游戏主逻辑。
        DWORD now = GetTickCount(); // 声明本作用域需要使用的局部变量。
        bool up = key_down(VK_UP); // 声明本作用域需要使用的局部变量。
        bool space = key_down(VK_SPACE); // 声明本作用域需要使用的局部变量。
        bool pause = key_down('P'); // 声明本作用域需要使用的局部变量。
        bool restart = key_down('R'); // 声明本作用域需要使用的局部变量。
        bool left = key_down(VK_LEFT); // 声明本作用域需要使用的局部变量。
        bool right = key_down(VK_RIGHT); // 声明本作用域需要使用的局部变量。
        bool down = key_down(VK_DOWN); // 声明本作用域需要使用的局部变量。
        if (restart && !previous_restart) { // 判断条件成立时执行对应的游戏处理。
            start_game(&game); // 调用初始化逻辑准备游戏状态。
            paused = false; // 更新变量、结构体成员或数组元素的值。
            last_gravity = now; // 更新变量、结构体成员或数组元素的值。
        } else if (pause && !previous_pause && !game.game_over) { // 条件不满足前一判断时继续检查并执行处理。
            paused = !paused; // 更新变量、结构体成员或数组元素的值。
            last_gravity = now; // 更新变量、结构体成员或数组元素的值。
        } // 结束当前代码块。

        if (!paused && !game.game_over) { // 判断条件成立时执行对应的游戏处理。
            if (left && now - last_left >= 115) { // 判断条件成立时执行对应的游戏处理。
                if (can_place(&game, game.current_piece, game.rotation, // 判断条件成立时执行对应的游戏处理。
                              game.piece_x - 1, game.piece_y)) { // 执行当前游戏逻辑或更新运行状态。
                    --game.piece_x; // 更新计数或坐标的数值。
                } // 结束当前代码块。
                last_left = now; // 更新变量、结构体成员或数组元素的值。
            } // 结束当前代码块。
            if (right && now - last_right >= 115) { // 判断条件成立时执行对应的游戏处理。
                if (can_place(&game, game.current_piece, game.rotation, // 判断条件成立时执行对应的游戏处理。
                              game.piece_x + 1, game.piece_y)) { // 执行当前游戏逻辑或更新运行状态。
                    ++game.piece_x; // 更新计数或坐标的数值。
                } // 结束当前代码块。
                last_right = now; // 更新变量、结构体成员或数组元素的值。
            } // 结束当前代码块。
            if (up && !previous_up && // 判断条件成立时执行对应的游戏处理。
                can_place(&game, game.current_piece, game.rotation + 1, // 执行当前游戏逻辑或更新运行状态。
                          game.piece_x, game.piece_y)) { // 执行当前游戏逻辑或更新运行状态。
                game.rotation = (game.rotation + 1) % 4; // 更新变量、结构体成员或数组元素的值。
            } // 结束当前代码块。

            if (space && !previous_space) { // 判断条件成立时执行对应的游戏处理。
                while (can_place(&game, game.current_piece, game.rotation, // 在满足循环条件期间持续执行游戏主逻辑。
                                 game.piece_x, game.piece_y + 1)) { // 执行当前游戏逻辑或更新运行状态。
                    ++game.piece_y; // 更新计数或坐标的数值。
                } // 结束当前代码块。
                lock_piece(&game); // 锁定方块并继续处理消行与生成新方块。
                last_gravity = now; // 更新变量、结构体成员或数组元素的值。
            } else { // 前面的条件均不满足时执行默认处理。
                if (down && now - last_soft_drop >= 45) { // 判断条件成立时执行对应的游戏处理。
                    if (can_place(&game, game.current_piece, game.rotation, // 判断条件成立时执行对应的游戏处理。
                                  game.piece_x, game.piece_y + 1)) { // 执行当前游戏逻辑或更新运行状态。
                        ++game.piece_y; // 更新计数或坐标的数值。
                        game.score += 10;//按下方向键加速下降一格增加10分；
                    } else { // 前面的条件均不满足时执行默认处理。
                        lock_piece(&game); // 锁定方块并继续处理消行与生成新方块。
                    } // 结束当前代码块。
                    last_soft_drop = now; // 更新变量、结构体成员或数组元素的值。
                    last_gravity = now; // 更新变量、结构体成员或数组元素的值。
                } // 结束当前代码块。

                if (now - last_gravity >= gravity_interval(&game)) { // 判断条件成立时执行对应的游戏处理。
                    if (can_place(&game, game.current_piece, game.rotation, // 判断条件成立时执行对应的游戏处理。
                                  game.piece_x, game.piece_y + 1)) { // 执行当前游戏逻辑或更新运行状态。
                        ++game.piece_y; // 更新计数或坐标的数值。
                    } else { // 前面的条件均不满足时执行默认处理。
                        lock_piece(&game); // 锁定方块并继续处理消行与生成新方块。
                    } // 结束当前代码块。
                    last_gravity = now; // 更新变量、结构体成员或数组元素的值。
                } // 结束当前代码块。
            } // 结束当前代码块。
        } // 结束当前代码块。

        draw_game(&game, paused); // 调用绘制函数更新游戏画面中的图形元素。
        previous_up = up; // 更新变量、结构体成员或数组元素的值。
        previous_space = space; // 更新变量、结构体成员或数组元素的值。
        previous_pause = pause; // 更新变量、结构体成员或数组元素的值。
        previous_restart = restart; // 更新变量、结构体成员或数组元素的值。
        Sleep(16); // 短暂暂停主循环以控制动画和输入刷新频率。
    } // 结束当前代码块。

    easyx_close(); // 调用 EasyX 桥接函数完成图形或窗口操作。
    return 0; // 将计算结果或判断结果返回给调用方。
} // 结束当前代码块。
