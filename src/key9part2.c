#include <stdio.h>

#define LEN 100
#define LINEBUF 1024

void sum(int *buff1, int len1, int *buff2, int len2, int *result, int *result_length);
void sub(int *buff1, int len1, int *buff2, int len2, int *result, int *result_length);

int read_number(int *buff, int *len);
void output_number(const int *buff, int len);
int compare_numbers(const int *a, int len_a, const int *b, int len_b);
void trim_leading_zeros(int *buff, int *len);

/*
    Беззнаковая целочисленная длинная арифметика
    с использованием массивов.
    Ввод:
     * 2 длинных числа в виде массивов до 100 элементов.
     * В один элемент массива нельзя вводить число > 9.
    Вывод:
     * Результат сложения и разности чисел-массивов.
    Пример:
     * 1 9 4 4 6 7 4 4 0 7 3 7 0 9 5 5 1 6 1
       2 9

       1 9 4 4 6 7 4 4 0 7 3 7 0 9 5 5 1 9 0
       1 9 4 4 6 7 4 4 0 7 3 7 0 9 5 5 1 3 2
*/
int main() {
    int a[LEN], b[LEN];
    int len_a = 0, len_b = 0;

    int ok1 = read_number(a, &len_a);
    int ok2 = read_number(b, &len_b);

    if (!ok1 || !ok2) {
        printf("n/a");
    } else {
        int res_sum[LEN + 1];
        int res_sub[LEN];
        int len_sum = 0;
        int len_sub = 0;

        sum(a, len_a, b, len_b, res_sum, &len_sum);
        output_number(res_sum, len_sum);
        printf("\n");

        sub(a, len_a, b, len_b, res_sub, &len_sub);
        if (len_sub == 0) {
            printf("n/a");
        } else {
            output_number(res_sub, len_sub);
        }
    }

    return 0;
}

int read_number(int *buff, int *len) {
    char line[LINEBUF];
    int ok = 1;

    *len = 0;

    if (fgets(line, LINEBUF, stdin) == NULL) {
        ok = 0;
    } else {
        int i = 0;

        while (line[i] != '\0' && ok == 1) {
            while (line[i] == ' ' || line[i] == '\t') i++;

            if (line[i] == '\n' || line[i] == '\0') break;

            if (line[i] == '-') {
                ok = 0;
            } else {
                int val = 0;
                int has_digit = 0;

                while (line[i] >= '0' && line[i] <= '9') {
                    has_digit = 1;
                    val = val * 10 + (line[i] - '0');
                    i++;
                }

                if (!has_digit || val > 9) {
                    ok = 0;
                } else {
                    if (*len >= LEN) {
                        ok = 0;
                    } else {
                        buff[*len] = val;
                        (*len)++;
                    }

                    if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n' && line[i] != '\0') {
                        ok = 0;
                    }
                }
            }
        }

        if (ok == 1 && *len == 0) ok = 0;  // пустое число — ошибка
    }

    return ok;
}

void output_number(const int *buff, int len) {
    for (int i = 0; i < len; i++) {
        printf("%d", buff[i]);
        if (i < len - 1) printf(" ");
    }
}

int compare_numbers(const int *a, int len_a, const int *b, int len_b) {
    int cmp = 0;

    if (len_a > len_b) {
        cmp = 1;
    } else if (len_a < len_b) {
        cmp = -1;
    } else {
        int i = 0;
        while (i < len_a && cmp == 0) {
            if (a[i] > b[i])
                cmp = 1;
            else if (a[i] < b[i])
                cmp = -1;
            i++;
        }
    }

    return cmp;
}

void trim_leading_zeros(int *buff, int *len) {
    int i = 0;
    while (i < *len - 1 && buff[i] == 0) i++;

    if (i > 0) {
        int j = 0;
        while (i + j < *len) {
            buff[j] = buff[i + j];
            j++;
        }
        *len = *len - i;
    }
}

void sum(int *buff1, int len1, int *buff2, int len2, int *result, int *result_length) {
    int i = len1 - 1;
    int j = len2 - 1;
    int k = 0;
    int carry = 0;

    int temp[LEN + 1];

    while (i >= 0 || j >= 0 || carry != 0) {
        int x = (i >= 0) ? buff1[i] : 0;
        int y = (j >= 0) ? buff2[j] : 0;

        int s = x + y + carry;
        carry = s / 10;
        temp[k] = s % 10;

        k++;
        i--;
        j--;
    }

    *result_length = k;

    for (int t = 0; t < k; t++) {
        result[t] = temp[k - 1 - t];
    }

    trim_leading_zeros(result, result_length);
}

void sub(int *buff1, int len1, int *buff2, int len2, int *result, int *result_length) {
    int cmp = compare_numbers(buff1, len1, buff2, len2);

    if (cmp < 0) {
        *result_length = 0;  // сигнал: n/a
    } else {
        int i = len1 - 1;
        int j = len2 - 1;
        int k = 0;
        int borrow = 0;

        int temp[LEN];

        while (i >= 0) {
            int x = buff1[i] - borrow;
            int y = (j >= 0) ? buff2[j] : 0;

            if (x < y) {
                x += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }

            temp[k] = x - y;

            k++;
            i--;
            j--;
        }

        *result_length = k;

        for (int t = 0; t < k; t++) {
            result[t] = temp[k - 1 - t];
        }

        trim_leading_zeros(result, result_length);
    }
}
