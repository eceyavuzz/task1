#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define K 3

int main() {
    double x[N], y[N];
    int cluster[N];

    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        x[i] = rand() % 101;
        y[i] = rand() % 101;
        cluster[i] = 0;
    }

    double centerX[K], centerY[K];
    for (int j = 0; j < K; j++) {
        int randomIndex = rand() % N;
        centerX[j] = x[randomIndex];
        centerY[j] = y[randomIndex];
    }

    double sumX = 0, sumY = 0;
    for (int i = 0; i < N; i++) {
        sumX += x[i];
        sumY += y[i];
    }

    double meanX = sumX / N;
    double meanY = sumY / N;

    double varyansX = 0, varyansY = 0;
    for (int i = 0; i < N; i++) {
        varyansX += (x[i] - meanX) * (x[i] - meanX);
        varyansY += (y[i] - meanY) * (y[i] - meanY);
    }

    double stdX = sqrt(varyansX / N);
    double stdY = sqrt(varyansY / N);

    printf("Ortalama X = %.2f\n", meanX);
    printf("Ortalama Y = %.2f\n", meanY);
    printf("Standart Sapma X = %.2f\n", stdX);
    printf("Standart Sapma Y = %.2f\n", stdY);

    for (int iterasyon = 0; iterasyon < 10; iterasyon++) {

        for (int i = 0; i < N; i++) {
            double bestDist = 1e9;
            int bestCluster = 0;

            for (int j = 0; j < K; j++) {
                double distanceX = x[i] - centerX[j];
                double distanceY = y[i] - centerY[j];
                double dist = distanceX * distanceX + distanceY * distanceY;

                if (dist < bestDist) {
                    bestDist = dist;
                    bestCluster = j;
                }
            }

            cluster[i] = bestCluster;
        }

        for (int j = 0; j < K; j++) {
            double clusterSumX  = 0, clusterSumY = 0;
            int count = 0;

            for (int i = 0; i < N; i++) {
                if (cluster[i] == j) {
                    clusterSumX += x[i];
                    clusterSumY += y[i];
                    count++;
                }
            }

            if (count > 0) {
                centerX[j] = clusterSumX / count;
                centerY[j] = clusterSumY / count;
            }
        }
    }

    printf("\nK-Means merkezleri:\n");
    for (int j = 0; j < K; j++) {
        printf("Kume %d: (%.2f, %.2f)\n", j, centerX[j], centerY[j]);
    }

    FILE *f = fopen("points.csv", "w");
    fprintf(f, "x,y,cluster\n");

    for (int i = 0; i < N; i++) {
        fprintf(f, "%.2f,%.2f,%d\n", x[i], y[i], cluster[i]);
    }

    fclose(f);

    printf("\npoints.csv olusturuldu.\n");

    return 0;
}