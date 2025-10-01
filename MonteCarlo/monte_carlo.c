#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Gera número aleatório entre [0,1)
double urand() {
    return rand() / (double)RAND_MAX;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Uso: %s <n_pontos> <n_bins>\n", argv[0]);
        return 1;
    }

    long long N = atoll(argv[1]);   // número de pontos de Monte Carlo
    int bins = atoi(argv[2]);       // número de intervalos no histograma
    int *hist = calloc(bins, sizeof(int));

    long long inside = 0;           // pontos dentro do círculo
    double step = 1.0 / bins;
    clock_t start, end;

    srand(time(NULL));

    start = clock();

    for (long long i = 0; i < N; i++) {
        double x = urand();
        double y = urand();
        double d = sqrt(x*x + y*y);

        // parte 1: estimativa de π
        if (d <= 1.0) {
            inside++;
        }

        // parte 2: histograma de distâncias
        int bin = (int)(d / step);
        if (bin >= bins) bin = bins - 1;
        hist[bin]++;
    }

    end = clock();

    double pi_est = 4.0 * (double)inside / N;

    printf("Estimativa de pi = %.8f\n", pi_est);
    printf("Tempo = %.2f segundos\n", (double)(end - start) / CLOCKS_PER_SEC);

    // imprime histograma (primeiros 10 bins)
    printf("Histograma (primeiros 10 bins):\n");
    for (int i = 0; i < bins && i < 10; i++) {
        printf("bin %d: %d\n", i, hist[i]);
    }

    free(hist);
    return 0;
}

