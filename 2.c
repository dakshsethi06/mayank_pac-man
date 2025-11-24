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

int inPart(int g, int r, int c)
{
    if (g == 0) return (r < 7 && c < 15);
    if (g == 1) return (r < 7 && c >= 15);
    if (g == 2) return (r >= 7 && c < 15);
    return (r >= 7 && c >= 15);
}

int main()
{
    // Best practice for random seed
    srand((unsigned)time(NULL)); 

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

    /* initialize ghosts on board and save underlying tiles */
    for (int i = 0; i < G; i++) {
        under[i] = board[gx[i]][gy[i]];
        board[gx[i]][gy[i]] = 'G';
    }

    int pStep = 0;
    int gStep = 0;

    while (1)
    {
        system("cls");

        for (int i = 0; i < R; i++)
            printf("%s\n", board[i]);

        printf("Score: %d   (w/a/s/d to move, q to quit)\n", score);

        // --- Player Input ---
        if (_kbhit())
        {
            // Use toupper to handle both cases of w/a/s/d/q
            int ch = _getch();
            if (ch == 'w' || ch == 'W') pdir = 0;
            else if (ch == 's' || ch == 'S') pdir = 1;
            else if (ch == 'a' || ch == 'A') pdir = 2;
            else if (ch == 'd' || ch == 'D') pdir = 3;
            else if (ch == 'q' || ch == 'Q') break;
        }

        // --- Player Movement ---
        pStep++;
        if (pStep >= 2)
        {
            pStep = 0;
            
            if (pdir != -1) {
                int nx = px + rowMove[pdir];
                int ny = py + colMove[pdir];

                // Check for valid bounds (R and C) AND if it's not a wall
                if (nx >= 0 && nx < R && ny >= 0 && ny < C && board[nx][ny] != '#')
                {
                    
                    // CRITICAL FIX: Eat dot/pellet at the *new* position (nx, ny)
                    if (board[nx][ny] == '.') {
                        score += 10;
                        leftDots--;
                    }
                    else if (board[nx][ny] == 'o') {
                        score += 50;
                        leftDots--;
                    }
                    
                    // Clear the OLD position ONLY upon a successful move
                    board[px][py] = ' '; 

                    // Update coordinates to the new position
                    px = nx;
                    py = ny;
                }
            }
        }
        
        // --- Win Condition Check ---
        if (leftDots == 0)
        {
            system("cls");
            printf("YOU WIN!\nScore: %d\n", score);
            goto end; // Use goto to jump to the end label for clean exit
        }

        // Place player on the board (at current/new position)
        board[px][py] = 'P';

        // --- Ghost Movement ---
        gStep++;
        if (gStep >= 3)
        {
            gStep = 0;

            for (int gID = 0; gID < G; gID++)
            {
                /* restore the tile under the ghost */
                board[gx[gID]][gy[gID]] = under[gID];

                int nx = gx[gID] + rowMove[gdir[gID]];
                int ny = gy[gID] + colMove[gdir[gID]];

                /* if move invalid, pick a random valid direction */
                // Added boundary check to the ghost's target location
                if (!(nx >= 0 && nx < R && ny >= 0 && ny < C) || board[nx][ny] == '#' || !inPart(gID, nx, ny))
                {
                    int ok = 0;
                    // Removed the arbitrary attempts counter as the while loop condition ensures a valid move is checked
                    while (!ok) 
                    {
                        int nd = rand() % 4;
                        int tx = gx[gID] + rowMove[nd];
                        int ty = gy[gID] + colMove[nd];
                        
                        // Check random new direction for valid bounds, wall, and partition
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
                
                // Get the tile at the ghost's new location BEFORE placing 'G'
                char tile = board[gx[gID]][gy[gID]];
                if (tile == 'G') tile = ' '; // Avoid saving 'G' if multiple ghosts land on the same spot
                under[gID] = tile;

                // --- Loss Condition Check ---
                if (gx[gID] == px && gy[gID] == py)
                {
                    system("cls");
                    printf("GAME OVER!\nScore: %d\n", score);
                    goto end;
                }

                board[gx[gID]][gy[gID]] = 'G';
            }
        }

        Sleep(85); /* 85 ms delay for smooth game flow */
    }

end:
    return 0;
}