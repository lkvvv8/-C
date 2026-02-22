#include <math.h>
#include <stdio.h>

#define NMAX 30

int input(int *a, int *n);
double mean(const int *a, int n);
double variance(const int *a, int n);
int is_good(int x, double m, double sigma);
int find_first(const int *a, int n, double m, double sigma);

int main() {
    int n = 0;
    int data[NMAX];

    int status = input(data, &n);
    if (!status) {
        printf("n/a");
    } else {
        double m = mean(data, n);
        double v = variance(data, n);
        double sigma = sqrt(v);

        int found = find_first(data, n, m, sigma);
        printf("%d", found);
    }

    return 0;
}

int input(int *a, int *n) {
    int ok = 1;

    if (scanf("%d", n) != 1 || *n <= 0 || *n > NMAX) {
        ok = 0;
    } else {
        for (int i = 0; i < *n && ok == 1; i++) {
            if (scanf("%d", &a[i]) != 1) {
                ok = 0;
            }
        }
    }

    return ok;
}

double mean(const int *a, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum / n;
}

double variance(const int *a, int n) {
    double m = mean(a, n);
    double sum_sq = 0.0;

    for (int i = 0; i < n; i++) {
        double diff = a[i] - m;
        sum_sq += diff * diff;
    }

    return sum_sq / n;
}

int is_good(int x, double m, double sigma) {
    int ok = 1;

    if (x == 0) ok = 0;
    if (ok == 1 && x % 2 != 0) ok = 0;
    if (ok == 1 && (double)x < m) ok = 0;
    if (ok == 1 && (double)x > m + 3.0 * sigma) ok = 0;

    return ok;
}

int find_first(const int *a, int n, double m, double sigma) {
    int result = 0;

    for (int i = 0; i < n && result == 0; i++) {
        if (is_good(a[i], m, sigma)) {
            result = a[i];
        }
    }

    return result;
}
