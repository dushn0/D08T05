#include <stdio.h>
#define N 15
#define M 13

void transform(int* buf, int** matr, int n, int m);
void make_picture(int** picture, int n, int m);
void reset_picture(int** picture, int n, int m);
void make_tree(int** picture, int* tree_foliage, int* tree_trunk);
void print_pic(int** picture, int n, int m);

int main() {
    int picture_data[N][M];
    int* picture[N];
    transform((int*)picture_data, picture, N, M);

    make_picture(picture, N, M);
    print_pic(picture, N, M);
    return 0;
}

void make_picture(int** picture, int n, int m) {
    int frame_w[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    int frame_h[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    int tree_trunk[] = {7, 7, 7, 7};
    int tree_foliage[] = {3, 3, 3, 3};
    int sun_data[6][5] = {{0, 6, 6, 6, 6}, {0, 0, 6, 6, 6}, {0, 0, 6, 6, 6},
                          {0, 6, 0, 0, 6}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}};

    reset_picture(picture, n, m);
    for (int j = 0; j < m; j++) {
        picture[0][j] = frame_w[j];
        picture[n / 2][j] = frame_w[j];
        picture[n - 1][j] = frame_w[j];
    }
    for (int i = 0; i < n; i++) {
        picture[i][0] = frame_h[i];
        picture[i][m - 1] = frame_h[i];
    }
    for (int i = 0; i < n; i++) {
        picture[i][6] = 1;
    }
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 5; j++) {
            picture[i + 1][j + 7] = sun_data[i][j];
        }
    }
    make_tree(picture, tree_foliage, tree_trunk);
}

void reset_picture(int** picture, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            picture[i][j] = 0;
        }
    }
}

void transform(int* buf, int** matr, int n, int m) {
    for (int i = 0; i < n; i++) {
        matr[i] = buf + i * m;
    }
}

void make_tree(int** picture, int* tree_foliage, int* tree_trunk) {
    for (int i = 2; i < 6; i++) {
        for (int j = 2; j < 6; j++) {
            if (!((i == 2 || i == 5) && (j == 2 || j == 5))) {
                picture[i][j] = tree_foliage[j - 2];
            }
        }
        for (int i = 6; i < 11; i++) {
            for (int j = 2; j < 6; j++) {
                if ((i == 6 || i == 8 || i == 9) && (j == 3 || j == 4)) {
                    picture[i][j] = tree_trunk[j - 2];
                }

                if (i == 10) {
                    picture[i][j] = tree_trunk[j - 2];
                }
            }
        }
    }
}

void print_pic(int** picture, int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%d", picture[i][j]);
            if (j != m - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}