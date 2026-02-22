#include <stdio.h>
#define NMAX 10

int input(int *a, int *n);
void output(int *a, int n);
void squaring(int *a, int n);

int main() {
    int n, data[NMAX];
    int status = input(data, &n);

    if (status == 1) {
        squaring(data, n);
        output(data, n);
    } else {
        printf("n/a");
    }

    return 0;
}

int input(int *a, int *n) {
    int status = 1;

    if (scanf("%d", n) != 1 || *n <= 0 || *n > NMAX)
        status = 0;
    else {
        for (int *p = a; p - a < *n && status == 1; p++) {
            if (scanf("%d", p) != 1)
                status = 0;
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
}

void squaring(int *a, int n) {
    for (int *p = a; p - a < n; p++) {
        *p = (*p) * (*p);
    }
}
