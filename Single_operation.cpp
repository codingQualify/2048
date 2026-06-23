#include "com_head.h"
#include "string.h"
#include "time.h"
#include <stdlib.h>

/*函数分别执行以下功能：
1. randomLaunch,用于先检查棋盘是否填满，再生成随机的2或4 ；
2. goOperation，用于处理识别到的键盘位置，进行最核心的操作运算；
3. draw相关函数，绘制棋盘和数字；（已分离到图形文件）
4. victoryVal,defeatVal,分别判断胜负；（需要图形，已移至图形文件）
5. mainOperation主要的合成及显示操作
6. getKeyboard获取键盘并整合上述函数进行总操作；
*/

// 全局变量定义
int a[BOARD_SIZE][BOARD_SIZE];
int ans;  //ans用于表示键盘操作 
short random_index1;   //随机生成两个下标
short random_index2;
int isFull = 1;  //判断是否填满
int V_val = 0;
int wro_val = 1;

void alloperation(char key);//声明最后的alloperation函数

/*
*参数：无
*作用：先检查棋盘是否填满，再生成随机的2或4 ；
*/
void randomLaunch()
{
    isFull = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (a[i][j] == 0) {
                isFull = 0;
                break;
            }
        }
        if (!isFull) break;
    }
    if (isFull) return;  //满了退出

    while (1) {
        random_index1 = rand() % BOARD_SIZE;
        random_index2 = rand() % BOARD_SIZE;
        if (a[random_index1][random_index2] == 0) {                      //只有在找到空位置后，才能跳出循环，否则重新生成
            if (rand() %10 == 0) a[random_index1][random_index2] = 4; //控制2：4=9：1的生成比例 
            else a[random_index1][random_index2] = 2;

            break;
        }
    }
}

/*
1.参数：根据alloperation函数将wasd以及ESC等按键转成的1234
2.根据不同的输入进行方块移动和合并操作
*/
void goOperation(int x)
{
    int dp[BOARD_SIZE][BOARD_SIZE] = { 0 };  //dp表示状态，1代表已经合成过了，0代表未合成过 
    int i, j, cnt;      //ij分别表示第i列，第j行,这里的cnt用于在循环判断使方块贴近时要改变i/j的量，最后还原使用 
    if (x == 1) {
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE - 1; j++) {
                if (a[i][j + 1] == 0) {
                    a[i][j + 1] = a[i][j];       //0即为没有数，其他数移到这里
                    a[i][j] = 0;
                }
                else if (a[i][j + 1] == a[i][j] && dp[i][j] == 0) {
                    a[i][j + 1] *= 2;          //数相同合并，先反方向循环以便于正确合成，之后再正方向贴近
                    a[i][j] = 0;
                    dp[i][j + 1] = 1;
                }
            }
            for (cnt = 0; cnt < BOARD_SIZE - 1; cnt++) {
                for (j = BOARD_SIZE - 1; j > 0; j--) {
                    if (a[i][j - 1] == 0) {
                        a[i][j - 1] = a[i][j];  //0即为没有数，其他数移到这里
                        a[i][j] = 0;
                    }
                }
            }
        }
    }
    if (x == 2) {
        for (j = 0; j < BOARD_SIZE; j++) {
            for (i = 0; i < BOARD_SIZE - 1; i++) {
                if (a[i + 1][j] == 0) {
                    a[i + 1][j] = a[i][j];
                    a[i][j] = 0;
                }
                else if (a[i + 1][j] == a[i][j] && dp[i][j] == 0) {
                    a[i + 1][j] *= 2;
                    a[i][j] = 0;
                    dp[i + 1][j] = 1;
                }
            }
            for (cnt = 0; cnt < BOARD_SIZE - 1; cnt++) {
                for (i = BOARD_SIZE - 1; i > 0; i--) {
                    if (a[i - 1][j] == 0) {
                        a[i - 1][j] = a[i][j];
                        a[i][j] = 0;
                    }
                }
            }
        }
    }
    if (x == 3) {
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = BOARD_SIZE - 1; j > 0; j--) {
                if (a[i][j - 1] == 0) {
                    a[i][j - 1] = a[i][j];
                    a[i][j] = 0;
                }
                else if (a[i][j - 1] == a[i][j] && dp[i][j] == 0) {
                    a[i][j - 1] *= 2;
                    a[i][j] = 0;
                    dp[i][j - 1] = 1;
                }
            }
            for (cnt = 0; cnt < BOARD_SIZE - 1; cnt++) {
                for (j = 0; j < BOARD_SIZE - 1; j++) {
                    if (a[i][j + 1] == 0) {
                        a[i][j + 1] = a[i][j];
                        a[i][j] = 0;
                    }
                }
            }
        }
    }
    if (x == 4) {
        for (j = 0; j < BOARD_SIZE; j++) {
            for (i = BOARD_SIZE - 1; i > 0; i--) {
                if (a[i - 1][j] == 0) {
                    a[i - 1][j] = a[i][j];
                    a[i][j] = 0;
                }
                else if (a[i - 1][j] == a[i][j] && dp[i][j] == 0) {
                    a[i - 1][j] *= 2;
                    a[i][j] = 0;
                    dp[i - 1][j] = 1;
                }
            }
            for (cnt = 0; cnt < BOARD_SIZE - 1; cnt++) {
                for (i = 0; i < BOARD_SIZE - 1; i++) {
                    if (a[i + 1][j] == 0) {
                        a[i + 1][j] = a[i][j];
                        a[i][j] = 0;
                    }
                }
            }
        }
    }
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) dp[i][j] = 0;//还原dp
    }
    
}

/*
* 参数：无
*作用：主要的合成及显示操作
*/
void mainOperation() {
    char key;
    int row, col;
    while (1) {
        if (_kbhit()) {
            key = _getch();
            int pre_a[BOARD_SIZE][BOARD_SIZE];
            for (row = 0; row < BOARD_SIZE; row++) {
                for (col = 0; col < BOARD_SIZE; col++) {
                    pre_a[row][col] = a[row][col];
                }
            }

            alloperation(key);
            wro_val = 1;
            for (row = 0; row < BOARD_SIZE; row++) {
                for (col = 0; col < BOARD_SIZE; col++) {
                    if (pre_a[row][col] != a[row][col]) {
                        wro_val = 0;
                        break;
                    }
                }
            }
            if (wro_val == 1) {
                system("cls");
                printf("请进行有效操作");
                defeatVal();

            }else {
                randomLaunch();// 先清背景再画数字，避免重叠
                drawBoard();
                drawAllCells(a);
            }
            if (V_val == 0) {
                victoryVal();
            }
            Sleep(50); // 降低CPU占用
        }
    }
}

/*
* 传出参数：0，仅用于判断执行进程
* 作用：获取键盘的操作, 1234分别代表上左下右
*/
int getKeyboard()
{
    int row = 0, col = 0;     //row,col是行，列；V_val是当玩家游戏胜利时继续游戏取消胜利判断的验证器                          
    int equal_val = 0;
    randomLaunch();
    drawBoard(); // 先绘制棋盘背景，再画数字
    drawAllCells(a);
    char key;
    mainOperation();
    while (1) {
        if (_kbhit()) {
            key = _getch();
            if (key == '27')return 0;
        }
    }
}

int main()
{
    srand((unsigned int)time(NULL));//确保种子的随机性
    memset(a, 0, sizeof(a));
    initGraphics(); // 初始化图形窗口（调用图形层函数）
    getKeyboard();
    closeGraphics(); // 关闭图形窗口（调用图形层函数）
    return 0;
}

/*
*传入参数：获取到的键盘按键对应的字符 
*作用：识别不同按键并调用goOperation
*/
void alloperation(char key) {
    switch (key) {
    case 'w':
    case 'W': // 支持大小写W
        ans = 1;
        goOperation(ans);
        break;
    case 'a':
    case 'A': // 支持大小写A
        ans = 2;
        goOperation(ans);
        break;
    case 's':
    case 'S': // 支持大小写S
        ans = 3;
        goOperation(ans);
        break;
    case 'd':
    case 'D': // 支持大小写D
        ans = 4;
        goOperation(ans);
        break;
    case 27:
        exit (0);  // ESC直接退出
        break;
    default:
        printf("识别错误，请输入WASD控制方向或ESC\n");
    }
}