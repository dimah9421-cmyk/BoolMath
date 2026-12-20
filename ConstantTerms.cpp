#include <stdio.h>
#include <vector>
#include <cmath>

#include "BoollFunction.h"

int main(){

    puts("Минимизация функции метод свободных коэффициентов:");

    int n; // Количество переменных

    printf("Введите количество переменных (2-6): ");
    scanf("%d", &n);   

    int variations = pow(2, n); // Количество строк в БФ (и количество исходов)

    if (n < 2 || n > 6){
        printf("Ошибка! Допустимо от 2 до 6.\n");
        return 0;
    }

    std::vector<int> f; // Исходы БФ

    puts("Введите поочередно значения функции:");

    fillFunction(f, n); // Заполняем массив 
    // Проверка на тождественность
    if (identity(f, n))
        return 0; 

    std::vector<std::vector<int>> x1;   // Переменная для строк где f == 1
    std::vector<std::vector<int>> x0;   // Переменная для строк где f == 0
    
    for (int i = 0; i < variations; i++){
        std::vector<int> row(n);    // Переменная для считывания строки
        for (int j = 0; j < n; j++){
            row[j] = (i >> (n - j - 1)) & 1;    // Считывание строки
        }
        if (f[i] == 0) x0.push_back(row);   
        else if (f[i] == 1) x1.push_back(row);
    }


    std :: vector<std::vector<int>> result; // Переменная хранящая результаты

    std :: vector<bool> covered(x1.size(), false);  // Переменная хранящая метки уже пройденных термов

    // Перебираем количество переменных учавствующих в проверке
    for (int rank = 1; rank <= n; rank++){

        // Пробегаем длину массива хранящего МДНФ
        for (int i = 0; i < x1.size(); i++){
            
            // Если такой терм уже был использован - заходи с i++
            if (covered[i]) continue;

            // Перебираем все комбинации переменных
            for (int mask = 1; mask < variations; mask++){

                // Считаем количество переменных равных 1 в строке j
                int count = 0;

                for (int j = 0; j < n; j++){
                    if (mask & (1 << j)){ // Проверка сколько битов равны 1
                        count++;
                    }
                }

                // Если не срвпадает заходим в цикл заново
                if (count != rank) continue;

                // Проверяем, есть ли совпадение с нулевыми наборами
                bool found = true;
                
                // Идем по строкам x0
                for (int k = 0; k < x0.size(); k++){

                    bool same = true;
                    // Идем по переменным x0 
                    for (int j = 0; j < n; j++){

                        if ((mask & (1 << j)) &&
                            x1[i][j] != x0[k][j]){
                            // Если совпадейний нет
                            same = false;   
                            break;
                        }
                    }
                    // Иначе если совпадения были 
                    if (same){
                        found = false;
                        break;
                    }
                }

                // Если совпадений нет, создаём терм
                if (found){
                    /* Создаем терм заполненный "-1" 
                        *(переменная не использелся)*/
                    std::vector<int> term(n, -1);

                    for (int j = 0; j < n; j++){
                        if (mask & (1 << j)){ // Это пюитовое сравнение 
                            // (если в mask бите сожержиться 1)
                            term[j] = x1[i][j]; // То записываем элемент в term 
                        }
                    }

                    // Сравнение терма с уже записаными
                    bool absorbed = true;

                    // Пробегаем по результатам
                    for (const std::vector<int> prev : result){

                        bool same = true;

                        for (int j = 0; j < n; j++){
                            if (prev[j] != -1 && // Если предыдущие не имеют -1
                                prev[j] != term[j]){   // и если не == term
                                same = false;
                                break;
                            }
                        }
                        // То завершуем проверку и выходим
                        if (same){
                            absorbed = false;
                            break;
                        }
                    }

                    // Иначе проверяем и записываем результат в result
                    if (absorbed){
                        // Записывем в результат найденный терм 
                        result.push_back(term);

                        // Проход по x1
                        for (int k = 0; k < x1.size(); k++){

                            bool covers = true;

                            for (int j = 0; j < n; j++){
                                // Если элемент терма участвует (либо 0, либо 1)   
                                if (term[j] != -1 &&    
                                    term[j] != x1[k][j]){ // и элеементы равны x1
                                    covers = false;
                                    break;
                                }
                            }
                            // Тогда ставим метку на строку k
                            if (covers){
                                covered[k] = true;
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Вывод
    printBF(result, n);
    return 0;
}