/*------------------------------------
       Здравствуй, человек!
       Чтобы получить ключ,
       поработай с комментариями.
-------------------------------------*/

#include <stdio.h>

#define NMAX 10

void input(int *buffer, int *length);
void output(int *buffer, int length);
int sum_numbers(int *buffer, int length);
int find_numbers(int *buffer, int length, int number, int *numbers);

/*------------------------------------
       Функция получает массив данных
       через stdin.
       Выдает в stdout особую сумму
       и сформированный массив
       специальных элементов
       (выбранных с помощью найденной суммы):
       это и будет частью ключа.
-------------------------------------*/
int main() {
    int length = 0;
    int buffer[NMAX];
    int numbers[NMAX];

    input(buffer, &length);

    if (length == 0) {
        printf("n/a");
    } else {
        int sum = sum_numbers(buffer, length);

        if (sum == 0) {
            printf("n/a");
        } else {
            int new_len = find_numbers(buffer, length, sum, numbers);

            if (new_len == 0) {
                printf("n/a");
            } else {
                printf("%d\n", sum);
                output(numbers, new_len);
            }
        }
    }

    return 0;
}

/*------------------------------------
       Функция должна находить
       сумму четных элементов
       с 0-й позиции.
-------------------------------------*/
int sum_numbers(int *buffer, int length) {
    int sum = 0;

    for (int i = 0; i < length; i++) {
        int x = buffer[i];

        if (x != 0 && x % 2 == 0) {
            sum = sum + x;
        }
    }

    return sum;
}

/*------------------------------------
       Функция должна находить
       все элементы, на которые нацело
       делится переданное число, и
       записывать их в выходной массив.
-------------------------------------*/
int find_numbers(int *buffer, int length, int number, int *numbers) {
    int count = 0;

    for (int i = 0; i < length; i++) {
        int x = buffer[i];

        if (x != 0 && number % x == 0) {
            numbers[count] = x;
            count++;
        }
    }

    return count;
}

void input(int *buffer, int *length) {
    int ok = 1;

    if (scanf("%d", length) != 1 || *length <= 0 || *length > NMAX) {
        ok = 0;
    } else {
        for (int i = 0; i < *length && ok == 1; i++) {
            if (scanf("%d", &buffer[i]) != 1) {
                ok = 0;
            }
        }
    }

    if (!ok) {
        *length = 0;
    }
}

void output(int *buffer, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d", buffer[i]);
        if (i < length - 1) {
            printf(" ");
        }
    }
}
