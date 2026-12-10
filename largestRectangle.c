
long largestRectangle(int h_count, int* h) {

    int stack[h_count + 1];
    int top = -1;

    long maxArea = 0;

    for (int i = 0; i <= h_count; i++) {

        int current;

        if (i == h_count)
            current = 0;
        else
            current = h[i];

        while (top != -1 && h[stack[top]] > current) {

            int height = h[stack[top]];
            top--;

            int width;

            if (top == -1)
                width = i;
            else
                width = i - stack[top] - 1;

            long area = (long)height * width;

            if (area > maxArea)
                maxArea = area;
        }

        stack[++top] = i;
    }

    return maxArea;
}
