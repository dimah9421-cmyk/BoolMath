#include <stdio.h>
#include <vector>

#include "BoollFunction.h"

int main(){
    puts("Минимизация БФ методом Мкласки");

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
     
    std :: vector<std :: vector<std :: vector<int>>> groups(n + 1);
    
    for (int i = 0; i < x1.size(); i++){
        int count = countD(x1[i], 1);
        groups[count].push_back(x1[i]);
    }

    
    std::vector<std::vector<int>> result;   // Строки с результатами

    // Повторные проходы объединения
    while (true){
        // Элементы группы после groups
        std::vector<std::vector<std::vector<int>>> nextGroups(n + 1);
        // Метки пройденных элесментов группы   
        std::vector<std::vector<bool>> used(n + 1);
        // Задаем: ни одна метка не пройдены
        for (int i = 0; i <= n; i++){
            used[i].resize(groups[i].size(), false);
        }
        // 
        bool combined = false;
        // Проверка соседних групп
        for (int i = 0; i < n; i++){    // Цикл - проход по группая (количества 1 в строке)
            for (int j = 0; j < groups[i].size(); j++){ // Цикл прохода по строкам
                for (int q = 0; q < groups[i + 1].size(); q++){ // Цикл прохода по элементам
                    std::vector<int> line(n);   // Элементы строки (000|001|..)
                    int differences = 0;    // Количество схожих элементов
                    for (int k = 0; k < n; k++){    // Проход по элементам строки
                        if (groups[i][j][k] != groups[i + 1][q][k]){    // Если эмпликант не равен следующему группы
                            if (groups[i][j][k] == -1 ||    // Имеются ли вычеркнутые элементы 
                                groups[i + 1][q][k] == -1){ 
                                differences = 2;    
                                break;
                            }
                            line[k] = -1;   // Элементы не совпадают (в одной группе 0, в другой 1)
                            differences++;  
                        }
                        else {  // Иначе просто присваиваем элемент в line
                            line[k] = groups[i][j][k];
                        }
                    }
                    if (differences == 1){  // Если импоиканты склуились
                        combined = true;    // Склеилось
                        used[i][j] = true;  // Ставим метку на импликант i,j
                        used[i + 1][q] = true;  // И на импликант что был склеин
                        int count = countD(line, 1);    // Количество 1 в line
                        bool exists = true;     
                        // Проверка имеется ли в nextGroups 
                        for (int l = 0; l < nextGroups[count].size(); l++){
                            if (nextGroups[count][l] == line){
                                exists = false; // Если такой импликант уже был, то заканчиваем проверку
                                break;
                            }
                        }
                        if (exists) // Если не было то добовляем
                            nextGroups[count].push_back(line);
                    }
                }
            }
        }
        // Сохраняем необъединённые импликанты
        for (int i = 0; i <= n; i++){   // Цикл прохода по группам импликнтов 
            for (int j = 0; j < groups[i].size(); j++){ // Перебор имликантов внутри группы
                if (!used[i][j]){   // Если 
                    bool exists = false;
                    for (int l = 0; l < result.size(); l++){    
                        if (result[l] == groups[i][j]){ // Если в результатах уже был такой импликант
                            exists = true;  // То выходим
                            break;
                        }
                    }
                    if (!exists){   // Если жу не не было, то добовляем 
                        result.push_back(groups[i][j]);
                    }
                }
            }
        }

        if (!combined){  // Если не склеилос, то завершаем цикл whule
            break;
        }

        // Переход к следующему проходу
        groups = nextGroups;
    }
    // Вывод результата
    printBF(result, n);

    return 0;
    
}