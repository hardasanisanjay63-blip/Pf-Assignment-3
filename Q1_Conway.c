#include <stdio.h>
#include <stdlib.h>

/* Allocate an N x N grid. */
        int **makeGrid(int n) {
            int **a = malloc(n * sizeof(int *));
            if (a == NULL) return NULL;
            for (int i = 0; i < n; i++) {
                a[i] = malloc(n * sizeof(int));
                if (a[i] == NULL) {
                    for (int j = 0; j < i; j++) free(a[j]);
            free(a);
            return NULL;
        }
    }
    return a;
    }
    void freeGrid(int **a, int n) {
        if (a == NULL) return;
        for (int i = 0; i < n; i++) free(a[i]);
        free(a);
    }
    int neighbours(int **a, int n, int r, int c) {
        int count = 0;
        for (int i = r - 1; i <= r + 1; i++)
            for (int j = c - 1; j <= c + 1; j++)
            if ((i != r || j != c) && i >= 0 && i < n && j >= 0 && j < n)
                count += a[i][j];
    return count;
}
void showGrid(int **a, int n) {
    for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) printf("%d ", a[i][j]);
    printf("\n");
}
}
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }
            FILE *fp = fopen(argv[1], "r");
            if (!fp) { printf("Could not open input file.\n"); return 1; }
        
            int n, generations;
            if (fscanf(fp, "%d%d", &n, &generations) != 2 || n <= 0 || generations < 0) {
                printf("Invalid dimensions or generation count.\n");
                fclose(fp); return 1;
            }
            int **current = makeGrid(n), **next = makeGrid(n);
            if (!current || !next) {
                printf("Memory allocation failed.\n");
                freeGrid(current, n); freeGrid(next, n); fclose(fp); return 1;
            }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (fscanf(fp, "%d", &current[i][j]) != 1 ||
                (current[i][j] != 0 && current[i][j] != 1)) {
    printf("Invalid or incomplete grid data.\n");
    fclose(fp); freeGrid(current, n); freeGrid(next, n); return 1;
}
fclose(fp);

printf("Initial grid:\n"); showGrid(current, n);
for (int g = 1; g <= generations; g++) {
for (int i = 0; i < n; i++)
for (int j = 0; j < n; j++) {
    int around = neighbours(current, n, i, j);
            if (current[i][j] == 1)
                next[i][j] = (around == 2 || around == 3) ? 1 : 0;
                        else
                            next[i][j] = (around == 3) ? 1 : 0;
                    }
                int **temp = current; current = next; next = temp;
                printf("\nGeneration %d:\n", g); showGrid(current, n);
            }
            freeGrid(current, n); freeGrid(next, n);
            return 0;
        }
