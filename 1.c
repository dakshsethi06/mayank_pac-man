#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define R 15
#define C 30
#define G 4

int rowMove[4] = {-1, 1, 0, 0};
int colMove[4] = {0, 0, -1, 1};

void clearScreen()
{
    system("cls");
}

int inPart(int g, int r, int c)
{
    if (g == 0) return (r < 7 && c < 15);
    if (g == 1) return (r < 7 && c >= 15);
    if (g == 2) return (r >= 7 && c < 15);
    return (r >= 7 && c >= 15);
}

int main()
{
    srand(time(NULL));

    char board[R][C+1] = {
        "##############################",
        "#............##..............#",
        "#.####.######..######.####...#",
        "#o....#................#....o#",
        "#.####.#.####.##.####.#.####.#",
        "#......#......##......#......#",
        "######.######.##.######.######",
        "#............P...............#",
        "######.######.##.######.######",
        "#......#......##......#......#",
        "#.#####.####..##..####.#####.#",
        "#o....#................#....o#",
        "#.####.######..######.####...#",
        "#.............##.............#",
        "##############################"
    };

    int px = 7, py = 14;
    int pdir = -1;
    int score = 0;

    int leftDots = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (board[i][j] == '.' || board[i][j] == 'o')
                leftDots++;

    int gx[G] = {3, 3, 10, 10};
    int gy[G] = {5, 24, 5, 24};
    int gdir[G] = {3, 2, 3, 2};
    char under[G];

    for (int i = 0; i < G; i++)
        under[i] = ' ';

    int pStep = 0;
    int gStep = 0;

    while (1)
    {
        clearScreen();

        for (int i = 0; i < R; i++)
            printf("%s\n", board[i]);

        printf("Score: %d\n", score);

        if (_kbhit())  // Non-blocking input
        {
            char ch = _getch();  // Get key input without waiting for Enter key
            if (ch == 'w') pdir = 0;
            else if (ch == 's') pdir = 1;
            else if (ch == 'a') pdir = 2;
            else if (ch == 'd') pdir = 3;
            else if (ch == 'q') return 0;
        }

        pStep++;
        if (pStep >= 2)
        {
            pStep = 0;
            if (pdir != -1)
            {
                int nx = px + rowMove[pdir];
                int ny = py + colMove[pdir];

                if (nx >= 0 && nx < R && ny >= 0 && ny < C && board[nx][ny] != '#')
                {
                    board[px][py] = ' ';
                    px = nx;
                    py = ny;
                }
            }
        }

        if (board[px][py] == '.') {
            score += 10;
            leftDots--;
        }
        else if (board[px][py] == 'o') {
            score += 50;
            leftDots--;
        }

        if (leftDots == 0)
        {
            clearScreen();
            printf("YOU WIN!\nScore: %d\n", score);
            return 0;
        }

        board[px][py] = 'P';

        gStep++;

        if (gStep >= 3)
        {
            gStep = 0;

            for (int gID = 0; gID < G; gID++)
            {
                board[gx[gID]][gy[gID]] = under[gID];

                int nx = gx[gID] + rowMove[gdir[gID]];
                int ny = gy[gID] + colMove[gdir[gID]];

                if (nx < 0 || nx >= R || ny < 0 || ny >= C || board[nx][ny] == '#' || !inPart(gID, nx, ny))
                {
                    int ok = 0;
                    while (!ok)
                    {
                        int nd = rand() % 4;
                        int tx = gx[gID] + rowMove[nd];
                        int ty = gy[gID] + colMove[nd];

                        if (tx >= 0 && tx < R && ty >= 0 && ty < C && board[tx][ty] != '#' && inPart(gID, tx, ty))
                        {
                            gdir[gID] = nd;
                            nx = tx;
                            ny = ty;
                            ok = 1;
                        }
                    }
                }

                gx[gID] = nx;
                gy[gID] = ny;

                char tile = board[gx[gID]][gy[gID]];
                if (tile == 'G') tile = ' ';
                under[gID] = tile;

                if (gx[gID] == px && gy[gID] == py)
                {
                    printf("GAME OVER!\n");
                    return 0;
                }

                board[gx[gID]][gy[gID]] = 'G';
            }
        }

        Sleep(85);  // Sleep for 85ms
    }

    return 0;
}
