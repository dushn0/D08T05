#include <stdio.h>
#include <stdlib.h>

int input(int*** matrix, int* n, int* m);
void output(int** matrix, int n, int m);
int sum(int** matrix_first, int n_first, int m_first, int** matrix_second, int n_second, int m_second,
        int*** matrix_result, int* n_result, int* m_result);
int transpose(int** matrix, int n, int m, int*** matrix_result);
int mul(int** matrix_first, int n_first, int m_first, int** matrix_second, int n_second, int m_second,
        int*** matrix_result, int* n_result, int* m_result);

int main() {
    char c;
    int n_first = 0, m_first = 0, mode = 0, error = 0, n_result = 0, m_result = 0, n_second = 0, m_second = 0;
    int **matrix_first = NULL, **matrix_second = NULL, **matrix_result = NULL;
    scanf("%d%c", &mode, &c);
    if (!((mode == 1) || (mode == 2) || (mode == 3))) {
        error = -1;
    }
    if (error != -1) {
        error = input(&matrix_first, &n_first, &m_first);
    }
    if ((mode != 3) && (error != -1)) {
        error = input(&matrix_second, &n_second, &m_second);
    }
    if ((mode == 1) && (error != -1) && (c == '\n')) {
        error = sum(matrix_first, n_first, m_first, matrix_second, n_second, m_second, &matrix_result,
                    &n_result, &m_result);
    } else if ((mode == 2) && (error != -1) && (c == '\n')) {
        error = mul(matrix_first, n_first, m_first, matrix_second, n_second, m_second, &matrix_result,
                    &n_result, &m_result);
    } else if ((mode == 3) && (error != -1) && (c == '\n')) {
        error = transpose(matrix_first, n_first, m_first, &matrix_result);
        n_result = m_first;
        m_result = n_first;
    } else {
        error = -1;
    }
    if (error == -1) {
        printf("n/a");
    }
    output(matrix_result, n_result, m_result);
    free(matrix_first);
    free(matrix_second);
    free(matrix_result);
    return 0;
}

int input(int*** matrix, int* n, int* m) {
    char c;
    scanf("%d%d%c", n, m, &c);
    if ((c != '\n') || (*n <= 0) || (*m <= 0)) {
        return -1;
    }
    *matrix = malloc(*n * *m * sizeof(int) + *n * sizeof(int*));
    if (*matrix == NULL) return -1;
    int* col = (int*)(*matrix + *n);
    for (int i = 0; i < *n; i++) {
        (*matrix)[i] = col + i * *m;
    }
    for (int i = 0; i < *n; i++) {
        for (int j = 0; j < *m; j++) {
            if ((scanf("%d", &(*matrix)[i][j]) != 1)) return -1;
        }
        if (getchar() != '\n') return -1;
    }
    return 0;
}

int sum(int** matrix_first, int n_first, int m_first, int** matrix_second, int n_second, int m_second,
        int*** matrix_result, int* n_result, int* m_result) {
    if ((n_first != n_second) || (m_first != m_second)) return -1;
    *matrix_result = malloc(n_first * sizeof(int*) + n_first * m_first * sizeof(int));
    if (*matrix_result == NULL) {
        return -1;
    }
    int* col = (int*)(*matrix_result + n_first);
    for (int i = 0; i < n_first; i++) {
        (*matrix_result)[i] = col + i * m_first;
    }
    *n_result = n_first;
    *m_result = m_first;
    for (int i = 0; i < n_first; i++) {
        for (int j = 0; j < m_first; j++) {
            (*matrix_result)[i][j] = matrix_first[i][j] + matrix_second[i][j];
        }
    }
    return 0;
}

int transpose(int** matrix, int n, int m, int*** matrix_result) {
    *matrix_result = malloc(m * sizeof(int*) + n * m * sizeof(int));
    if (*matrix_result == NULL) {
        return -1;
    }
    int* col = (int*)(*matrix_result + m);
    for (int i = 0; i < m; i++) {
        (*matrix_result)[i] = col + i * n;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            (*matrix_result)[j][i] = matrix[i][j];
        }
    }
    return 0;
}

int mul(int** matrix_first, int n_first, int m_first, int** matrix_second, int n_second, int m_second,
        int*** matrix_result, int* n_result, int* m_result) {
    if (m_first != n_second) return -1;
    *matrix_result = malloc(n_first * sizeof(int*) + n_first * m_second * sizeof(int));
    if (*matrix_result == NULL) {
        return -1;
    }
    int* col = (int*)(*matrix_result + n_first);
    for (int i = 0; i < n_first; i++) {
        (*matrix_result)[i] = col + i * m_second;
    }
    *n_result = n_first;
    *m_result = m_second;
    for (int i = 0; i < n_first; ++i) {
        for (int j = 0; j < m_second; j++) {
            int sum = 0;
            for (int k = 0; k < m_first; k++) {
                sum += (matrix_first[i][k] * matrix_second[k][j]);
            }
            (*matrix_result)[i][j] = sum;
        }
    }
    return 0;
}

void output(int** matrix, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%d", matrix[i][j]);
            if (j != m - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}