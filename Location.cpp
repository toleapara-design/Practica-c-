#include "Location.h"
#include <iostream>

// Добавление новой локации
void addLocation(vector<Location>& locations, const Location& location) {  // Добавление новой локации в список locations с помощью функции addLocation
    locations.push_back(location);  // locations.push_back(location) - добавляем новую локацию в конец вектора locations
}

// Удаление локации по названию
bool removeLocation(vector<Location>& locations, const string& name) {  // Удаление локации из списка locations по названию с помощью функции removeLocation и возвращаем true, если удаление прошло успешно, иначе возвращаем false
    for (auto it = locations.begin(); it != locations.end(); ++it) {  // Проходим по списку locations с помощью итератора и если название локации совпало с введенным пользователем, удаляем эту локацию из списка и возвращаем true
        if (it->name == name) {  // Если название локации совпало с введенным пользователем, удаляем эту локацию из списка и возвращаем true
            locations.erase(it);  // locations.erase(it) - удаляем элемент, на который указывает итератор it, из вектора locations
            return true;  // Возвращаем true, если удаление прошло успешно
        }
    }
    return false;  // Возвращаем false, если локация с таким названием не найдена в списке
}

// Поиск индекса локации по названию
int findLocationIndex(const vector<Location>& locations, const string& name) {  // Поиск индекса локации в списке locations по названию с помощью функции findLocationIndex и возвращаем индекс, если локация найдена, иначе возвращаем -1
    for (size_t i = 0; i < locations.size(); ++i) {  // Проходим по списку locations и если название локации совпало с введенным пользователем, возвращаем индекс этой локации в списке
        if (locations[i].name == name) {  // Если название локации совпало с введенным пользователем, возвращаем индекс этой локации в списке
            return static_cast<int>(i);  // Возвращаем индекс этой локации в списке, приводя его к типу int с помощью static_cast<int>(i)
        }
    }
    return -1; // Если не найдено
}

// Вывод списка локаций
void printLocations(const vector<Location>& locations) {  // Вывод списка локаций из вектора locations с помощью функции printLocations
    for (const auto& loc : locations) {  // Проходим по списку locations с помощью цикла for-each и выводим информацию о каждой локации
        cout << "Код: " << loc.code << ", Название: " << loc.name  // Выводим код, название, тип и регион для каждой локации в списке locations
            << ", Тип: " << loc.type << ", Регион: " << loc.region << endl;  // cout - выводим информацию о каждой локации в списке locations в формате "Код: [код], Название: [название], Тип: [тип], Регион: [регион]"
    }
}
