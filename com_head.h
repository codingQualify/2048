#ifndef GAME_H
#define GAME_H

#include <windows.h> 
#include "conio.h"
#include <stdio.h>

// 棋盘大小宏定义（核心可配置参数）
#define BOARD_SIZE 4
#define CELL_WIDTH 100    // 每个格子宽度（像素）
#define CELL_SPACE 10     // 格子间距（像素）
// 窗口大小自动计算
#define WINDOW_WIDTH (BOARD_SIZE * CELL_WIDTH + (BOARD_SIZE + 1) * CELL_SPACE)
#define WINDOW_HEIGHT WINDOW_WIDTH+50

// 全局游戏数据（逻辑层需要访问）
extern int a[BOARD_SIZE][BOARD_SIZE];
extern int pre[BOARD_SIZE][BOARD_SIZE];
extern int isFull;
extern int V_val;

// 图形层函数声明（逻辑层调用）
void initGraphics();
void closeGraphics();
void drawBoard();
void drawAllCells(int a[BOARD_SIZE][BOARD_SIZE]);
void victoryVal();
void defeatVal();

// 逻辑层函数声明（主函数调用）
int getKeyboard();
void randomLaunch();
void goOperation(int x);

#endif
