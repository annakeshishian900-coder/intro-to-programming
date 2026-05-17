#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLUE  "\033[34m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

typedef struct { int x, y; } Node;

/* maze gen */

void carveMaze(int x, int y, int width, int height, char maze[height][width]) {
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};

    maze[y][x] = ' ';

    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tx = dx[i], ty = dy[i];
        dx[i] = dx[r]; dy[i] = dy[r];
        dx[r] = tx;    dy[r] = ty;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i] * 2;
        int ny = y + dy[i] * 2;
        if (nx > 0 && nx < width - 1 && ny > 0 && ny < height - 1) {
            if (maze[ny][nx] == '#') {
                maze[y + dy[i]][x + dx[i]] = ' ';
                maze[ny][nx] = ' ';
                carveMaze(nx, ny, width, height, maze);
            }
        }
    }
}

/* bfs — returns number of cells explored */

int bfs(int sx, int sy, int ex, int ey,
        int width, int height,
        char maze[height][width],
        int visited[height][width],
        int px[height][width],
        int py[height][width]) {

    Node q[height * width];
    int front = 0, back = 0;
    int explored = 0;

    q[back++] = (Node){sx, sy};
    visited[sy][sx] = 1;

    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};

    while (front < back) {
        Node cur = q[front++];
        explored++;

        if (cur.x == ex && cur.y == ey)
            return explored;

        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];
            if (nx >= 0 && nx < width &&
                ny >= 0 && ny < height &&
                !visited[ny][nx] &&
                maze[ny][nx] != '#') {

                visited[ny][nx] = 1;
                px[ny][nx] = cur.x;
                py[ny][nx] = cur.y;
                q[back++] = (Node){nx, ny};
            }
        }
    }
    return explored;
}

/* dfs — returns number of cells explored */

int dfs(int x, int y, int ex, int ey,
        int width, int height,
        char maze[height][width],
        int visited[height][width],
        int px[height][width],
        int py[height][width],
        int *explored) {

    if (x == ex && y == ey)
        return 1;

    visited[y][x] = 1;
    (*explored)++;

    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (nx >= 0 && nx < width &&
            ny >= 0 && ny < height &&
            !visited[ny][nx] &&
            maze[ny][nx] != '#') {

            px[ny][nx] = x;
            py[ny][nx] = y;

            if (dfs(nx, ny, ex, ey, width, height, maze, visited, px, py, explored))
                return 1;
        }
    }
    return 0;
}

/* trace path, returns path length */

int buildPath(int sx, int sy, int ex, int ey,
              int width, int height,
              char maze[height][width],
              int px[height][width],
              int py[height][width]) {

    int x = ex, y = ey, len = 0;
    while (!(x == sx && y == sy)) {
        maze[y][x] = '.';
        int tx = px[y][x];
        int ty = py[y][x];
        x = tx; y = ty;
        len++;
    }
    return len;
}

/* print */

void printMaze(int width, int height, char maze[height][width], int mode) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (maze[y][x] == '#')
                printf("██");
            else if (maze[y][x] == '.')
                printf("%s██%s", mode == 1 ? BLUE : GREEN, RESET);
            else
                printf("  ");
        }
        printf("\n");
    }
}

/* wipe path dots off maze */

void clearPath(int width, int height, char maze[height][width]) {
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            if (maze[y][x] == '.')
                maze[y][x] = ' ';
}

/* reset visited/parent arrays */

void resetArrays(int width, int height,
                 int visited[height][width],
                 int px[height][width],
                 int py[height][width]) {
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) {
            visited[y][x] = 0;
            px[y][x] = -1;
            py[y][x] = -1;
        }
}

/* main */

int main() {
    int width, height;

    printf("Enter width: ");
    scanf("%d", &width);
    printf("Enter height: ");
    scanf("%d", &height);

    if (width  % 2 == 0) width++;
    if (height % 2 == 0) height++;

    char maze[height][width];

    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            maze[y][x] = '#';

    srand(time(NULL));
    carveMaze(1, 1, width, height, maze);
    for (int i = 0; i < width*height / 10; i++) {
	    int x = rand() % width;
	    int y = rand() % height;
	    if (maze[y][x] == '#')
		    maze[y][x] = ' ';
    }
   

    int sx = 1,         sy = 0;
    int ex = width - 2, ey = height - 1;
    maze[sy][sx] = ' ';
    maze[ey][ex] = ' ';

    printf("\n--- UNSOLVED ---\n");
    printMaze(width, height, maze, 0);

    int bfsVisited[height][width], bfsPx[height][width], bfsPy[height][width];
    resetArrays(width, height, bfsVisited, bfsPx, bfsPy);
    int bfsExplored = bfs(sx, sy, ex, ey, width, height, maze, bfsVisited, bfsPx, bfsPy);

    int dfsVisited[height][width], dfsPx[height][width], dfsPy[height][width];
    resetArrays(width, height, dfsVisited, dfsPx, dfsPy);
    int dfsExplored = 0;
    dfs(sx, sy, ex, ey, width, height, maze, dfsVisited, dfsPx, dfsPy, &dfsExplored);

    int choice;
    printf("\nsolve with: 1 = BFS  |  2 = DFS\n");
    scanf("%d", &choice);

    int shown = choice;
    for (int round = 0; round < 2; round++) {
        if (shown == 1) {
            int len = buildPath(sx, sy, ex, ey, width, height, maze, bfsPx, bfsPy);
            printf("\n--- BFS(shortest path guaranteed) ---\n");
            printf("cells explored: %d  |  path length: %d\n", bfsExplored, len);
            printMaze(width, height, maze, 1);
            clearPath(width, height, maze);
        } else {
            int len = buildPath(sx, sy, ex, ey, width, height, maze, dfsPx, dfsPy);
            printf("\n--- DFS(explores deep, not guaranteed shortest) ---\n");
            printf("cells explored: %d  |  path length: %d\n", dfsExplored, len);
            printMaze(width, height, maze, 2);
            clearPath(width, height, maze);
        }

        if (round == 0) {
            int other;
            printf("\nalso show %s? 1 = yes  |  0 = no\n", shown == 1 ? "DFS" : "BFS");
            scanf("%d", &other);
            if (!other) break;
            shown = (shown == 1) ? 2 : 1;
        }
    }

    return 0;
}
