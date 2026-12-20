#include <stdio.h>
#include <vector>

#include "BoollFunction.h"

int gray[8] = {0, 1, 3, 2, 6, 7, 5, 4};

int main(){
    puts("Минимизация БФ методом Карно");

    int n = 0;
    puts("Введите конличство переменных");
    printf("n = ");
    scanf("%d", &n);

    if (n < 2 || n > 6){
        puts("Ошибка: n должно быть от 2 до 6");
        return 0;
    }

    std :: vector <int> f;
    fillFunction(f, n); // Заполнение исходов БФ

    if (identity(f, n)) // Проверка на тождественность
        return 1;
     
    std :: vector<std :: vector<int>> result; // Переменная хранящая результаты

    int vertically = 1 << (n / 2);
    int horizontal = 1 << (n - n / 2);
    std :: vector<std :: vector<int>> map(vertically, std :: vector<int>(horizontal));
    int rowBits = n / 2;
    int colBits = n - rowBits;

    for (int i = 0; i < vertically; i++) {
        for (int j = 0; j < horizontal; j++) {

            int index = (gray[i] << colBits) | gray[j];

            map[i][j] = f[index];
        }
    }
    for (int h = 1; h <= vertically; h *= 2){
        for (int w = 1; w <= horizontal; w *= 2){

            int size = h * w;

            for (int r = 0; r < vertically; r++){
                for (int c = 0; c < horizontal; c++){

                    bool valid = true;

                    // Проверяем все клетки группы
                    for (int i = 0; i < h; i++){
                        for (int j = 0; j < w; j++){

                            int y = (r + i) % vertically;
                            int x = (c + j) % horizontal;

                            if (map[y][x] != 1){
                                valid = false;
                                break;
                            }
                        }

                        if (!valid)
                            break;
                    }

                    if (valid){
                        // Здесь найдена группа единиц
                    }
                }
            }
        }
    }
    // Вывод результата
    printBF(result, n);

    return 0;
    
}