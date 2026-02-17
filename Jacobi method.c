#include <stdio.h>
#include <math.h>

#define N 5
#define EPS 1e-10
#define MAX_ITER 1000
//G法
int main(void) {
    // 行列Aとベクトルb
    double a[N][N] = {
        {10, 3, 1, 2, 1},
        {1, 19, 2, -1, 5},
        {-1, 1, 30, 1, 10},
        {-2, 0, 1, 20, 5},
        {-3, 5, 1, -2, 25}
    };

    double b[N] = {-22, 27, 89, -73, 22};
    double x[N] = {0};   // 現在の近似値
    double y[N] = {0};   // 新しい近似値

    for (int k = 0; k < MAX_ITER; k++) {
        // 新しい値の計算
        for (int i = 0; i < N; i++) {
            double sum = b[i];
            for (int j = 0; j < N; j++) {
                if (i != j)
                    sum -= a[i][j] * x[j];
            }
            y[i] = sum / a[i][i];
        }

        // 収束判定
        double error = 0.0;
        for (int i = 0; i < N; i++) {
            error += fabs(y[i] - x[i]);
            x[i] = y[i];  // 次の反復に備えて更新
        }

        if (error < EPS) {
            printf("収束しました（%d 回目）\n", k + 1);
            break;
        }
    }

    // 結果の出力
    printf("解ベクトル:\n");
    for (int i = 0; i < N; i++) {
        printf("x[%d] = %.6f\n", i, x[i]);
    }

    return 0;
}
