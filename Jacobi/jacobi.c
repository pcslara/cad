#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITER 1000
#define TOL 1e-6

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <n>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    double **u, **u_new;
    double error = 1.0;
    int iter = 0;
    clock_t start, end;
    u     = (double **) malloc(n * sizeof(double *));
    u_new = (double **) malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        u[i]     = (double *) calloc(n, sizeof(double));
        u_new[i] = (double *) calloc(n, sizeof(double));
    }

    // Condições de contorno: bordas valem 1.0
    for (int i = 0; i < n; i++) {
        u[0][i] = 1.0;        // topo
        u[n-1][i] = 1.0;      // base
        u[i][0] = 1.0;        // esquerda
        u[i][n-1] = 1.0;      // direita

        u_new[0][i] = 1.0;
        u_new[n-1][i] = 1.0;
        u_new[i][0] = 1.0;
        u_new[i][n-1] = 1.0;
    }

    start = clock();

    while (error > TOL && iter < MAX_ITER) {
        error = 0.0;

        for (int i = 1; i < n-1; i++) {
            for (int j = 1; j < n-1; j++) {
                u_new[i][j] = 0.25 * (u[i-1][j] + u[i+1][j] +
                                      u[i][j-1] + u[i][j+1]);
                double diff = fabs(u_new[i][j] - u[i][j]);
                if (diff > error) {
                    error = diff;
                }
            }
        }
        double **tmp = u;
        u = u_new;
        u_new = tmp;

        iter++;
    }

    end = clock();

    printf("Iterações: %d, Erro final = %e\n", iter, error);
    printf("Tempo = %.2f segundos\n", (double)(end - start) / CLOCKS_PER_SEC);

    for (int i = 0; i < n; i++) {
        free(u[i]);
        free(u_new[i]);
    }
    free(u);
    free(u_new);

    return 0;
}

