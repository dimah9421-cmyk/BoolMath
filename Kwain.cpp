#include <stdio.h>
#include <vector>

#include "BoollFunction.h"

int main(){
    puts("Минимизация БФ методом Квайна");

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

    std :: vector <std :: vector<int>> x1;  // Элементы при f == 1

    for (int i = 0; i < (1 << n); i++){ 
        std :: vector <int> real(n);
        for (int j = 0; j < n; j++){
            real[j] = (i >> (n - j - 1)) & 1;   // Запить таблици остиности
        }
        if (f[i] == 1)
            x1.push_back(real);
    }
     
    std :: vector<std::vector<int>> result; // Переменная хранящая результаты

    for (int i = 0; i < x1.size(); i++){   // Идем по всем строкам x1
        for (int q = i + 1; q < x1.size(); q++){   
            std::vector<int> line(n);   // Массив элементов k строки при f == 1
            int differences = 0;    // Количество отличающихся элементов 

            for (int k = 0; k < n; k++){
                if (x1[i][k] != x1[q][k]){ // Если элементы строк отличаются  
                    line[k] = -1;   // То записываем -1
                    differences++;  // И прибовляем +1 к счетчику 
                }
                else {  // Иначе просто записываем элементы в массив 
                    line[k] = x1[i][k];
                }

            }

            // Если отличается ровно одна переменная
            if (differences == 1){

                bool exists = true;
                // Проверка (если такой ментерн уже был запичан в результат)
                for (int l = 0; l < result.size(); l++){
                    if (result[l] == line){
                        exists = false;
                        break;
                    }
                } // То заканчиваем данную итерацию  
                
                // Если же такого результат еще не было - записываем
                if (exists){    
                    result.push_back(line);
                }
            }
        }
    }
    // Вывод результата
    printBF(result, n);

    return 0;
    
}