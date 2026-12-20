#include "BoollFunction.h"

/// @brief Функция для заполнения результатов БФ
/// @param f - переменная хранящая результаты БФ
/// @param n - количество переменных БФ
void fillFunction(std :: vector <int> & f, int n){
    int total = pow(2, n);  // Количество строк в БФ 
    for (int i = 0; i < total; i++) {
        printf("f(");   
        for (int j = n - 1; j >= 0; j--)
            printf("%d", (i >> j) & 1);
        printf(") = ");

        int s;  // Переменная для считывания
        scanf("%d", &s);

        if (s != 0 && s != 1) {
            puts("Ошибка: значения должны быть 0 или 1");
            i--;
        }

        f.push_back(s); // Записываем в f считанное значение от пользователя
    }
}

/// @brief Функция вывода результата
/// @param result - рещультат (МИНФ записанное в массиве)
/// @param n - количество переменных
void printBF(std :: vector<std :: vector<int>> result, int n){
    printf("МДНФ: F = ");
    for (int i = 0; i < result.size(); i++) {
        if (i > 0) printf(" v ");
        for (int j = 0; j < n; j++) {
            if (result[i][j] == 0) printf("!x%d", j + 1);
            else if (result[i][j] == 1) printf("x%d", j + 1);
        }
    }
}

bool identity(std :: vector<int> f, int n){
    int count = 0;
    int variations = pow(n, 2);
    for (int i = 0; i < variations; i++){
        if (f[i] == 1)  count ++;
        else count --;
    }
    if (count == variations){
        puts("Функция тождественна истина");
        return true;
    }
    else if (count == -variations){
        puts("Функция тождественна ложно");
        return true;
    }
    return false;
}

int countD(std :: vector <int> x, int d){
    int count = 0;
    for (int i = 0; i < x.size(); i++)
        if (x[i] == d)
            count ++;
    return count;
}