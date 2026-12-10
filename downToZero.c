
#define MAX 1000000

int downToZero(int n) {

    static int dist[MAX + 1];
    static int queue[MAX + 1];
    static int initialized = 0;

    if (!initialized) {

        for (int i = 0; i <= MAX; i++) {
            dist[i] = -1;
        }

        int front = 0;
        int rear = 0;

        dist[0] = 0;
        queue[rear++] = 0;

        while (front < rear) {
            int x = queue[front++];
            if (x + 1 <= MAX && dist[x + 1] == -1) {
                dist[x + 1] = dist[x] + 1;
                queue[rear++] = x + 1;
            }
            for (int k = 2; k <= x && k <= MAX / x; k++) {

                int num = x * k;
                if (dist[num] == -1) {
                    dist[num] = dist[x] + 1;
                    queue[rear++] = num;
                }
            }
        }

        initialized = 1;
    }

    return dist[n];
}
