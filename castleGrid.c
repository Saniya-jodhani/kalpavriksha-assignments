int minimumMoves(int grid_count, char** grid, int startX, int startY, int goalX, int goalY) {
     int n = grid_count;

    int visited[n][n];
    int dist[n][n];

    memset(visited, 0, sizeof(visited));
    memset(dist, 0, sizeof(dist));

    int qx[n * n];
    int qy[n * n];

    int front = 0, rear = 0;

    qx[rear] = startX;
    qy[rear] = startY;
    rear++;

    visited[startX][startY] = 1;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (front < rear) {

        int x = qx[front];
        int y = qy[front];
        front++;

        if (x == goalX && y == goalY)
            return dist[x][y];

        for (int d = 0; d < 4; d++) {

            int nx = x + dx[d];
            int ny = y + dy[d];

            while (nx >= 0 && nx < n &&
                   ny >= 0 && ny < n &&
                   grid[nx][ny] == '.') {

                if (!visited[nx][ny]) {

                    visited[nx][ny] = 1;
                    dist[nx][ny] = dist[x][y] + 1;

                    qx[rear] = nx;
                    qy[rear] = ny;
                    rear++;
                }

                nx += dx[d];
                ny += dy[d];
            }
        }
    }

    return -1;
}