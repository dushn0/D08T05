#include <stdio.h>
#include <stdlib.h>
#define NMAX 100

int input(int* mode, int* n, int* m);
int mode1(int n, int m);
int mode2(int n, int m);
int mode3(int n, int m);
int mode4(int n, int m);
int input_matrix(int** matrix, int n, int m);
int input_static(int matrix[NMAX][NMAX], int n, int m);
void output(int** matrix, int n, int m);
void output_static(int matrix[NMAX][NMAX], int n, int m);
int min_max(int** matrix, int n, int m);
void output_nums(int* arr, int length);
int min_max_static(int matrix[NMAX][NMAX], int n, int m);

int main() {
    int mode, n, m, error;
    input(&mode, &n, &m);
    if (mode < 0) {
        printf("n/a");
        return -1;
    }
    if (mode == 1) {
        error = mode1(n, m);
    } else if (mode == 2) {
        error = mode2(n, m);
    } else if (mode == 3) {
        error = mode3(n, m);
    } else if (mode == 4) {
        error = mode4(n, m);
    } else {
        printf("n/a");
        return -1;
    }
    if (error == -1) {
        printf("n/a");
        return -1;
    }
    return 0;
}

int input(int* mode, int* n, int* m) {
    char c;
    scanf("%d%c", mode, &c);
    if ((c != '\n') || (*mode <= 0) || (*mode > 4)) return *mode = -1;
    scanf("%d%d%c", n, m, &c);
    if ((c != '\n') || (*n <= 0) || (*m <= 0)) return *mode = -1;
    return 0;
}

int mode1(int n, int m) {
    int matrix[NMAX][NMAX];
    int error;
    if (input_static(matrix, n, m) == -1) return -1;
    output_static(matrix, n, m);
    error = min_max_static(matrix, n, m);
    if (error == -1) return -1;
    return 0;
}

int mode2(int n, int m) {
    int error;
    int** line = malloc(n * m * sizeof(int) + n * sizeof(int*));
    if (line == NULL) return -1;
    int* col = (int*)(line + n);
    for (int i = 0; i < n; i++) {
        line[i] = col + i * m;
    }
    error = input_matrix(line, n, m);
    if (error == -1) {
        free(line);
        return -1;
    }
    output(line, n, m);
    error = min_max(line, n, m);
    if (error == -1) {
        free(line);
        return -1;
    }
    free(line);
    return 0;
}

void free_matrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) free(matrix[i]);

    free(matrix);
}

int mode3(int n, int m) {
    int error;
    int** line = malloc(n * sizeof(int*));
    if (line == NULL) return -1;
    for (int i = 0; i < n; i++) {
        line[i] = malloc(m * sizeof(int));
        if (line[i] == NULL) {
            free_matrix(line, i);
            return -1;
        }
    }
    error = input_matrix(line, n, m);
    if (error == -1) {
        free_matrix(line, n);
        return -1;
    }
    output(line, n, m);
    error = min_max(line, n, m);
    if (error == -1) {
        free_matrix(line, n);
        return -1;
    }
    free_matrix(line, n);
    return 0;
}
int mode4(int n, int m) {
    int error;
    int** line = malloc(n * sizeof(int*));
    if (line == NULL) return -1;
    int* col = malloc(m * n * sizeof(int));
    if (col == NULL) {
        free(line);
        return -1;
    }

    for (int i = 0; i < n; i++) {
        line[i] = col + i * m;
    }
    error = input_matrix(line, n, m);
    if (error == -1) {
        free(col);
        free(line);
        return -1;
    }
    output(line, n, m);
    error = min_max(line, n, m);
    if (error == -1) {
        free(col);
        free(line);
        return -1;
    }
    free(col);
    free(line);
    return 0;
}

int input_matrix(int** matrix, int n, int m) {
    for (int** i = matrix; i - matrix < n; i++) {
        for (int* j = *i; j - *i < m; j++) {
            if ((scanf("%d", j) != 1)) return -1;
        }
        if (getchar() != '\n') return -1;
    }
    return 0;
}

int input_static(int matrix[NMAX][NMAX], int n, int m) {
    if ((n > NMAX) || (m > NMAX)) return -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if ((scanf("%d", &matrix[i][j]) != 1)) return -1;
        }
        if (getchar() != '\n') return -1;
    }
    return 0;
}

void output(int** matrix, int n, int m) {
    for (int** i = matrix; i - matrix < n; i++) {
        for (int* j = *i; j - *i < m; j++) {
            printf("%d", *j);
            if (j - *i != m - 1) printf(" ");
        }
        printf("\n");
    }
}

void output_static(int matrix[NMAX][NMAX], int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%d", matrix[i][j]);
            if (j != m - 1) printf(" ");
        }
        printf("\n");
    }
}

int min_max(int** matrix, int n, int m) {
    int i, j;
    int* max_l = malloc(n * sizeof(int));
    if (max_l == NULL) return -1;
    int* min_c = malloc(m * sizeof(int));
    if (min_c == NULL) {
        free(max_l);
        return -1;
    }
    for (i = 0; i < m; i++) {
        min_c[i] = matrix[0][i];
    }
    for (i = 0; i < n; i++) {
        max_l[i] = matrix[i][0];
        for (j = 0; j < m; j++) {
            if (matrix[i][j] > max_l[i]) {
                max_l[i] = matrix[i][j];
            }
            if (matrix[i][j] < min_c[j]) {
                min_c[j] = matrix[i][j];
            }
        }
    }
    output_nums(max_l, n);
    output_nums(min_c, m);
    free(max_l);
    free(min_c);
    return 0;
}

void output_nums(int* arr, int length) {
    for (int* p = arr; p - arr < length; p++) {
        printf("%d", *p);
        if (p - arr != length - 1) printf(" ");
    }
    printf("\n");
}

int min_max_static(int matrix[NMAX][NMAX], int n, int m) {
    int i, j;
    int* max_l = malloc(n * sizeof(int));
    if (max_l == NULL) return -1;
    int* min_c = malloc(m * sizeof(int));
    if (min_c == NULL) {
        free(max_l);
        return -1;
    }
    for (i = 0; i < m; i++) {
        min_c[i] = matrix[0][i];
    }
    for (i = 0; i < n; i++) {
        max_l[i] = matrix[i][0];
        for (j = 0; j < m; j++) {
            if (matrix[i][j] > max_l[i]) {
                max_l[i] = matrix[i][j];
            }
            if (matrix[i][j] < min_c[j]) {
                min_c[j] = matrix[i][j];
            }
        }
    }
    output_nums(max_l, n);
    output_nums(min_c, m);
    free(max_l);
    free(min_c);
    return 0;
}