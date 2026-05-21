#pragma once
#include <string>
#include <vector>
using namespace std;

// Структура для хранения информации о погоде
struct Weather {
    string locationCode; // Код локации
    string state;      // Состояние погоды (ясно, дождь и т.д.)
    double tMin;       // Минимальная температура
    double tMax;       // Максимальная температура
    int pressure;      // Давление
    double windSpeed;  // Скорость ветра
    string windDir;    // Направление ветра
    int humidity;      // Влажность
    double precip;     // Осадки
};

// Прототипы функций для работы с погодой
void sortWeatherByTemperature(vector<Weather>& weatherData); // Сортировка данных о погоде по tMin (если равны, то по tMax)
Weather findMaxPrecipitation(const vector<Weather>& weatherData); // Поиск локации с максимальными осадками
Weather findMinPrecipitation(const vector<Weather>& weatherData); // Поиск локации с минимальными осадками
double calculateAverageHumidity(const vector<Weather>& weatherData); // Расчет средней влажности для мест с осадками = 0
void printWeather(const vector<Weather>& weatherData); // Вывод данных о погоде
