#include "com_head.h"
#include <easyx.h>
#include <tchar.h>
#include <stdio.h>


// 数字格子背景色（不同数值对应不同颜色）
COLORREF cellColors[] = {
    RGB(238, 228, 218),  // 0（空格子，实际不绘制）
    RGB(238, 228, 218),  // 2
    RGB(237, 224, 200),  // 4
    RGB(242, 177, 121),  // 8
    RGB(245, 149, 99),   // 16
    RGB(246, 124, 95),   // 32
    RGB(246, 94, 59),    // 64
    RGB(237, 207, 114),  // 128
    RGB(237, 204, 97),   // 256
    RGB(237, 200, 80),   // 512
    RGB(237, 197, 63),   // 1024
    RGB(237, 194, 46),   // 2048
    RGB(237, 191, 29),   // 4096
    RGB(237, 188, 12)    // 8192
};

/*
*参数：无 
*作用：初始化图形窗口（EasyX）
*/
void initGraphics() {
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
}

/*
*参数：无 
*作用：关闭图形窗口（EasyX）
*/
void closeGraphics() {
    closegraph();
}

/*
* 参数：无
*作用：绘制棋盘背景
*/
void drawBoard() {
    // 绘制外边框
    setfillcolor(RGB(187, 173, 160));                 //灰色边框
    solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // 绘制内部格子
    setfillcolor(RGB(205, 193, 180));                 //米色格子
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int x = CELL_SPACE + i * (CELL_WIDTH + CELL_SPACE);   //计算格子位置
            int y = CELL_SPACE + j * (CELL_WIDTH + CELL_SPACE);
            solidrectangle(x, y, x + CELL_WIDTH, y + CELL_WIDTH);
        }
    }
    int score = 0;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            score += a[row][col];
        }
    }
    TCHAR text[20];
    _stprintf_s(text, _T("%d"), score);
    settextcolor(RGB(0, 0, 0));
    settextstyle(30, 0, _T("Arial"));

    int textWidth = textwidth(text);
    int textHeight = textheight(text);
    setbkmode(TRANSPARENT);              //取消文字自带的背景
    outtextxy(WINDOW_WIDTH/2, (WINDOW_HEIGHT+WINDOW_WIDTH)/2 - textHeight, text);
}

/*
*参数：格子对应方块的数值vaule，，格子的行row和列col；
*作用：绘制单个数字格子
*/
static void drawCell(int value, int row, int col) {
    if (value == 0) return; // 空格子不绘制

    // 计算 value 对应的 2 的幂次
    int colorIndex = 0;
    int temp = value;
    // 仅处理 2 的幂（非2幂默认按8192处理，对应 colorIndex=13）
    if ((temp & (temp - 1)) != 0) {
        temp = 8192;
    }
    // 计算 log2(temp)，得到 colorIndex
    while (temp > 1) {
        temp >>= 1; // 等价于 temp /= 2
        colorIndex++;
    }

    // 强制限制 colorIndex 在 cellColors 有效范围内（规避越界）
    int maxColorIdx = sizeof(cellColors) / sizeof(COLORREF) - 1;
    if (colorIndex < 0) colorIndex = 0;
    if (colorIndex > maxColorIdx) colorIndex = maxColorIdx;

    // 计算当前格子的坐标（根据行、列索引）
    int x = CELL_SPACE + row * (CELL_WIDTH + CELL_SPACE);
    int y = CELL_SPACE + col * (CELL_WIDTH + CELL_SPACE);

    // 绘制格子背景
    setfillcolor(cellColors[colorIndex]);
    solidrectangle(x, y, x + CELL_WIDTH, y + CELL_WIDTH);

    TCHAR text[20];
    _stprintf_s(text, _T("%d"), value);
    settextcolor(RGB(0, 0, 0));
    settextstyle(30, 0, _T("Arial"));

    int textWidth = textwidth(text);
    int textHeight = textheight(text);
    setbkmode(TRANSPARENT);              //取消文字自带的背景
    outtextxy(x + (CELL_WIDTH - textWidth) / 2, y + (CELL_WIDTH - textHeight) / 2, text);
}

/*
*传入参数：表示格子的数组；
*作用：批量绘制所有数字格子（调用 drawCell 绘制单个格子）
*/
void drawAllCells(int a[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            drawCell(a[row][col], row, col); // 传递“行、列索引”，确保格子对应
        }
    }
}

/*
*传入参数：表示格子的数组；
*作用：判断是否获胜；
*/
void victoryVal() {
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 5; col++) {
            if (a[row][col] == 2048 && V_val == 0) {
                // 绘制半透明遮罩
                setfillcolor(RGB(255, 255, 255, 128));  // 半透明白色
                solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
                // 绘制提示文字
                settextcolor(RGB(255, 0, 0));
                settextstyle(40, 0, _T("Arial"));
                outtextxy(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2 - 250, _T("恭喜胜利！"));
                outtextxy(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2-200, _T("按C继续，ESC退出"));
                V_val = 1;
                while (1) {                   //这里不用循环会导致被主循环干扰
                    if (_kbhit()) {
                        char key = _getch();  // 读取按键并消耗
                        if (key == 27) {      // ESC退出
                            closeGraphics();
                            exit(0);
                        }
                        else if (key == 'c' || key == 'C') {  // C继续
                            V_val = 1;        // 标记已继续
                                              //  清屏并重绘（覆盖胜利提示）
                            drawBoard();
                            drawAllCells(a);
                            return;           // 退出胜利处理，回到主循环
                        }
                    }
                    Sleep(50);                // 降低CPU占用
                }
            }
        }
    }
}

/*
*参数：无传入传出的局部变量
*作用：在mainOperation中结合未移动操作判断是否失败
*/
void defeatVal() {
    int pre_a[BOARD_SIZE][BOARD_SIZE];
    int row, col;
    int defeat_val = 1;
    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            pre_a[row][col] = a[row][col];
        }
    }
    for (int i = 1; i <= 4; i++) {
        goOperation(i);
        for (row = 0; row < BOARD_SIZE; row++) {
            for (col = 0; col < BOARD_SIZE; col++) {
                if (pre_a[row][col] != a[row][col]) {
                    defeat_val = 0;
                    goto end_check;
                }
            }
        }
        end_check:
        for (row = 0; row < BOARD_SIZE; row++) {
            for (col = 0; col < BOARD_SIZE; col++) {
                a[row][col] = pre_a[row][col];
            }
        }
    }

    if (defeat_val==1) {           //失败判断逻辑
        //绘制半透明遮罩
        setfillcolor(RGB(255, 255, 255, 128));  // 半透明白色
        solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
        // 绘制提示文字
        settextcolor(RGB(255, 0, 0));
        settextstyle(40, 0, _T("Arial"));
        outtextxy(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2 -250, _T("很遗憾！游戏失败"));
        outtextxy(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2-200, _T("按R重新开始，ESC退出"));
        while (1) {                   //这里不用循环会导致被主循环干扰
            if (_kbhit()) {
                char key = _getch();  // 读取按键并消耗
                if (key == 27) {      // ESC退出
                    closeGraphics();
                    exit(0);
                }
                else if (key == 'r' || key == 'R') {  // C继续
                    isFull = 0;
                    for (int i = 0; i < BOARD_SIZE; i++) {
                        for (int j = 0; j < BOARD_SIZE; j++) a[i][j] = 0;
                    }
                    randomLaunch();
                    //  清屏并重绘（覆盖失败提示）
                    drawBoard();
                    drawAllCells(a);
                    return;           // 退出失败处理，回到主循环
                }
            }
            Sleep(50);
        }
    }
}