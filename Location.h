#pragma once
#include <string>
#include <vector>
using namespace std;

// Структура для хранения информации о локации
struct Location {
    string code;       // Код локации
    string name;       // Название
    string type;       // Тип (город/село)
    string region;     // Регион
};

// Прототипы функций для работы с локациями
void addLocation(vector<Location>& locations, const Location& location);  // Добавление новой локации
bool removeLocation(vector<Location>& locations, const string& name);  // Удаление локации по названию
int findLocationIndex(const vector<Location>& locations, const string& name);  // Поиск индекса локации по названию
void printLocations(const vector<Location>& locations);  // Вывод списка локаций
