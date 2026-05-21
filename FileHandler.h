#pragma once
#include "Location.h"
#include "Weather.h"
#include <string>
using namespace std;

// Прототипы функций для работы с файлами
void loadLocations(const string& filename, vector<Location>& locations); // Загрузка данных о локациях из файла
void loadWeather(const string& filename, vector<Weather>& weatherData);  // Загрузка данных о погоде из файла
void saveMeteoData(const string& filename, const vector<Location>& locations, const vector<Weather>& weatherData);  // Сохранение данных о локациях и погоде в файл