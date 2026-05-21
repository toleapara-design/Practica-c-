#include "Weather.h"
#include <algorithm>
#include <iostream>

// Сортировка данных о погоде по tMin (если равны, то по tMax)
void sortWeatherByTemperature(vector<Weather>& weatherData) { // Используем пузырьковую сортировку для простоты
    for (size_t i = 0; i < weatherData.size(); ++i) { // Проходим по всем элементам
        for (size_t j = 0; j < weatherData.size() - i - 1; ++j) { // Сравниваем соседние элементы
            if (weatherData[j].tMin > weatherData[j + 1].tMin // Сортируем по tMin
            (weatherData[j].tMin == weatherData[j + 1].tMin && weatherData[j].tMax > weatherData[j + 1].tMax)) { // weatherData[j].tMin == weatherData[j + 1].tMin - если tMin равны, сортируем по tMax
                swap(weatherData[j], weatherData[j + 1]); // WeatherData[j] и weatherData[j + 1] - меняем местами
            }
        }
    }
}

// Поиск локации с максимальными осадками
Weather findMaxPrecipitation(const vector<Weather>& weatherData) { // Инициализируем maxPrecip первым элементом вектора findMaxPrecipitation - функция для поиска локации с максимальными осадками 
    Weather maxPrecip = weatherData[0]; // Проходим по всем элементам вектора weatherData и сравниваем значение осадков с текущим максимальным значением maxPrecip.precip
    for (const auto& weather : weatherData) { // Если текущий элемент weather имеет значение осадков больше, чем maxPrecip.precip, то обновляем maxPrecip
        if (weather.precip > maxPrecip.precip) { // Если текущий элемент weather имеет значение осадков больше, чем maxPrecip.precip, то обновляем maxPrecip
            maxPrecip = weather; // maxPrecip - обновляем maxPrecip текущим элементом weather
        }
    }
    return maxPrecip; // Возвращаем локацию с максимальными осадками
}

// Поиск локации с минимальными осадками
Weather findMinPrecipitation(const vector<Weather>& weatherData) { // Инициализируем minPrecip первым элементом вектора findMinPrecipitation - функция для поиска локации с минимальными осадками
    Weather minPrecip = weatherData[0]; // Проходим по всем элементам вектора weatherData и сравниваем значение осадков с текущим минимальным значением minPrecip.precip
    for (const auto& weather : weatherData) { // Если текущий элемент weather имеет значение осадков меньше, чем minPrecip.precip, то обновляем minPrecip
        if (weather.precip < minPrecip.precip) { // Если текущий элемент weather имеет значение осадков меньше, чем minPrecip.precip, то обновляем minPrecip
            minPrecip = weather; // minPrecip - обновляем minPrecip текущим элементом weather // Возвращаем локацию с минимальными осадками
        }
    }
    return minPrecip;
}

// Расчет средней влажности для мест с осадками = 0
double calculateAverageHumidity(const vector<Weather>& weatherData) { // Инициализируем totalHumidity и count для подсчета общей влажности и количества мест с осадками = 0
    double totalHumidity = 0; // Проходим по всем элементам вектора weatherData и если осадки равны 0, то добавляем влажность к totalHumidity и увеличиваем count на 1
    int count = 0; // Если count больше 0, то возвращаем среднюю влажность, иначе возвращаем 0
    for (const auto& weather : weatherData) { // Если осадки равны 0, то добавляем влажность к totalHumidity и увеличиваем count на 1
        if (weather.precip == 0) { // Если осадки равны 0, то добавляем влажность к totalHumidity и увеличиваем count на 1
            totalHumidity += weather.humidity; // totalHumidity - добавляем влажность текущего элемента weather к totalHumidity
            ++count; // count - увеличиваем count на 1
        }
    }
    return count > 0 ? totalHumidity / count : 0; // Если count больше 0, то возвращаем среднюю влажность, иначе возвращаем 0
}

// Вывод данных о погоде
void printWeather(const vector<Weather>& weatherData) { // Проходим по всем элементам вектора weatherData и выводим информацию о каждом элементе
    for (const auto& weather : weatherData) { // Выводим информацию о каждом элементе weather
        cout << "Код локации: " << weather.locationCode // Выводим код локации, состояние погоды, минимальную и максимальную температуру, давление, скорость ветра, направление ветра, влажность и осадки для каждого элемента weather
            << ", Состояние: " << weather.state
            << ", tMin: " << weather.tMin
            << ", tMax: " << weather.tMax
            << ", Давление: " << weather.pressure
            << ", Скорость ветра: " << weather.windSpeed
            << ", Направление ветра: " << weather.windDir
            << ", Влажность: " << weather.humidity
            << ", Осадки: " << weather.precip << endl; // Выводим информацию о каждом элементе weather в формате "Код локации: [код], Состояние: [состояние], tMin: [tMin], tMax: [tMax], Давление: [давление], Скорость ветра: [скорость ветра], Направление ветра: [направление ветра], Влажность: [влажность], Осадки: [осадки]"
    }
} // Выводим информацию о каждом элементе weather в формате "Код локации: [код], Состояние: [состояние], tMin: [tMin], tMax: [tMax], Давление: [давление], Скорость ветра: [скорость ветра], Направление ветра: [направление ветра], Влажность: [влажность], Осадки: [осадки]"
