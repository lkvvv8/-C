#include <stdio.h>

#define NMAX 10

int input(int *a, int *n, int *c);
void output(int *a, int n);
void cycle_shift(int *a, int n, int c);

int main() {
    int n = 0;
    int c = 0;
    int a[NMAX];

    int ok = input(a, &n, &c);

    if (!ok) {
        printf("n/a");
    } else {
        cycle_shift(a, n, c);
        output(a, n);
    }

    return 0;
}

int input(int *a, int *n, int *c) {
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

    if (ok == 1) {
        if (scanf("%d", c) != 1) {
            ok = 0;
        }
    }

    return ok;
}

void cycle_shift(int *a, int n, int c) {
    if (n > 0) {
        c = c % n;
        if (c < 0) c = n + c;

        for (int k = 0; k < c; k++) {
            int temp = a[0];
            for (int i = 0; i < n - 1; i++) a[i] = a[i + 1];
            a[n - 1] = temp;
        }
    }
}

void output(int *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
}
