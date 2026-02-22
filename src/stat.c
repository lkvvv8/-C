#include <stdio.h>
#define NMAX 10

int input(int *a, int *n);
void output(int *a, int n);
int max(int *a, int n);
int min(int *a, int n);
double mean(int *a, int n);
double variance(int *a, int n);

void output_result(int max_v, int min_v, double mean_v, double variance_v);

int main() {
    int n, data[NMAX];
    int status = input(data, &n);

    if (status) {
        output(data, n);
        output_result(max(data, n), min(data, n), mean(data, n), variance(data, n));
    } else {
        printf("n/a");
    }

    return 0;
}

int input(int *a, int *n) {
    int status = 1;

    if (scanf("%d", n) != 1 || *n <= 0 || *n > NMAX) {
        status = 0;
    } else {
        for (int *p = a; p - a < *n && status == 1; p++) {
            if (scanf("%d", p) != 1) {
                status = 0;
            }
        }
    }

    return status;
}

void output(int *a, int n) {
    for (int *p = a; p - a < n; p++) {
        printf("%d", *p);
        if (p - a < n - 1)
            printf(" ");
    }
    printf("\n");
}

int max(int *a, int n) {
    int max_v = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] > max_v)
            max_v = a[i];
    }
    return max_v;
}

int min(int *a, int n) {
    int min_v = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] < min_v)
            min_v = a[i];
    }
    return min_v;
}

double mean(int *a, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += a[i];
    }
    return sum / n;
}

double variance(int *a, int n) {
    double m = mean(a, n);
    double sum_sq = 0.0;

    for (int i = 0; i < n; i++) {
        double diff = a[i] - m;
        sum_sq += diff * diff;
    }

    return sum_sq / n;
}

void output_result(int max_v, int min_v, double mean_v, double variance_v) {
    printf("%d %d %.6f %.6f", max_v, min_v, mean_v, variance_v);
}
