#include <stdio.h>
#include <stdlib.h>
#define NMAX 10

int input(int** a, int* n);
void output(int* a, int);
void sort(int* a, int);

int main() {
    int n, *data = NULL;
    if (input(&data, &n) == -1) {
        printf("n/a");
        free(data);
        return -1;
    }
    sort(data, n);
    output(data, n);
    free(data);

    return 0;
}

int input(int** a, int* n) {
    char c;
    scanf("%d%c", n, &c);
    if ((c != '\n') || (*n < 0) || (*n > NMAX)) return *n = -1;
    *a = calloc(*n, sizeof(int));
    if (*a == NULL) {
        return *n = -1;
    }
    for (int* p = *a; p - *a < NMAX; p++) {
        if (scanf("%d", p) != 1) return -1;
    }
    if (getchar() != '\n') return -1;
    return 0;
}

void output(int* a, int n) {
    for (int* p = a; p - a < n; p++) {
        printf("%d", *p);
        if (p - a != n - 1) {
            printf(" ");
        }
    }
}

void sort(int* a, int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}