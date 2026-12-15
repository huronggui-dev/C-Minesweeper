#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX_SIZE 35
int ROWS, COLS, MINES;
int mine[MAX_SIZE][MAX_SIZE];
char show[MAX_SIZE ][MAX_SIZE ];
void openCell(int r, int c, int* opened)
{
	if (r < 0 || r >= ROWS || c < 0 || c >= COLS)return;
	if (show[r][c] != '#')return;
	if (mine[r][c] == 1)return;
	int count = 0;
	for (int dr = -1;dr <= 1;dr++)
	{
		for (int dc = -1;dc <= 1;dc++)
		{
			if (dc == 0 && dr == 0)continue;
			int nr = r + dr;
			int nc = c + dc;
			if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && mine[nr][nc] == 1)
				count++;
		}
	}
	show[r][c] = '0' + count;
	(*opened)++;
	if (count == 0)
	{
		for (int dr = -1;dr <= 1;dr++)
		{
			for (int dc = -1;dc <= 1;dc++)
			{
				if (dr == 0 && dc == 0)continue;
				openCell(r + dr, c + dc, opened);
			}
		}
	}
}
int main()
{
	while (1)
	{
		int choice;
		printf("\n===欢迎游玩扫雷小游戏===\n");
		printf("1.开启新的对局\n");
		printf("0,退出\n");
		printf("请选择：");
		scanf("%d", &choice);
		if (choice == 1)
		{
			int level;
			int found = 0;
			while (1)
			{
				printf("===扫雷难度选择===\n");
				printf("1.简单（9*9，10雷）\n");
				printf("2.困难（16*16，40雷）\n");
				printf("3.地狱（20*20，80雷）\n");
				printf("4.自定义(为了您的体验，最大仅支持35*35）\n");
				printf("0.返回主菜单\n");
				printf("请选择：");
				scanf("%d", &level);
				if (level == 1)
				{
					ROWS = 9;COLS = 9;MINES = 10;
					break;
				}
				else if (level == 2)
				{
					ROWS = 16;COLS = 16;MINES = 40;
					break;
				}
				else if (level == 3)
				{
					ROWS = 20;COLS = 20;MINES = 80;
					break;
				}
				else if (level == 4)
				{
					printf("请输入行数：");
					scanf("%d", &ROWS);
					printf("请输入列数：");
					scanf("%d", &COLS);
					printf("请输入地雷数：");
					scanf("%d", &MINES);
					if (ROWS <= 0 || ROWS > MAX_SIZE)
					{
						printf("已超出最大限制，已自动调整为 %d*%d\n", MAX_SIZE, MAX_SIZE);
						ROWS = MAX_SIZE;
					}
					if (COLS <= 0 || COLS > MAX_SIZE)COLS = MAX_SIZE;
					if (MINES >= ROWS * COLS)MINES = ROWS * COLS / 2;
					break;
				}
				else if (level == 0)
				{
					found = 1;
					break;
				}
				else
				{
					printf("输入错误！请重新输入\n");
					while (getchar() != '\n');
					continue;
				}
			}
			if (found == 1)
			{
				continue;
			}
			srand((unsigned int)time(NULL));
			int placed = 0;
			while (placed < MINES)
			{
				int r = rand() % ROWS;
				int c = rand() % COLS;
				if (mine[r][c] == 0)
				{
					mine[r][c] = 1;
					placed++;
				}
			}
			for (int i = 0;i < ROWS;i++)
			{
				for (int j = 0;j < COLS;j++)
				{
					show[i][j] = '#';
				}
			}
			int opened = 0;
			int totalSafe = ROWS * COLS - MINES;
			while (1)
			{
				printf("  ");
				for (int i = 0;i < COLS;i++)
				{
					printf("%2d ", i);
				}
				printf("\n");
				for (int i = 0;i < ROWS;i++)
				{
					printf("%2d ", i);
					for (int j = 0;j < COLS;j++)
					{
						printf("%2c ", show[i][j]);
					}
					printf("\n");
				}
				int r, c;
				printf("请输入要翻开的行和列（0~%d,空格隔开）：", ROWS - 1);
				int ret=scanf("%d %d", &r, &c);
				if (ret != 2)
				{
					printf("输入错误！请重新输入");
					while (getchar() != '\n' && getchar()!=EOF);
					continue;
				}

				if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
				{
					printf("坐标越界，请重新输入！");
					continue;
				}
				if (show[r][c] != '#')
				{
					printf("这个格子已经翻开过了，请重新输入！");
					continue;
				}
				if (mine[r][c] == 1)
				{
					printf("\n哎呀！踩到雷了！游戏结束！\n");
					for (int i = 0;i < ROWS;i++)
					{
						for (int j = 0;j < COLS;j++)
						{
							if (mine[i][j] == 1)
							{
								printf("* ");
							}
							else
							{
								printf(". ");
							}
						}
						printf("\n");
					}
					break;
				}
				else
				{
					/*int count = 0;
					for (int dr = -1;dr <= 1;dr++)
					{
						for (int dc = -1;dc <= 1;dc++)
						{
							if (dr == 0 && dc == 0)continue;
							int nr = r + dr;
							int nc = c + dc;
							if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
							{
								if (mine[nr][nc] == 1)
								{
									count++;
								}
							}
						}
					}
					show[r][c] = '0' + count;*/
					openCell(r, c, &opened);
					if (opened == totalSafe)
					{
						printf("\n  ");
						for (int j = 0;j < COLS;j++)
						{
							printf("%2d ", j);
						}
							printf("\n");
							for (int i = 0;i < ROWS;i++)
							{
								printf("%2d ", i);
								for (int j = 0;j < COLS;j++)
								{
									printf("%2c ", show[i][j]);
								}
								printf("\n");
							}
								printf("\n恭喜你,所有安全格都翻开了，游戏结束！");
								break;
					}
				}
			}
		}
		else if (choice == 0)
		{
			break;
		}
		else
		{
			printf("输入错误！");
			while (getchar() != '\n');
			continue;
			}
	}
	return 0;
}