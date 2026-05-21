#include "Location.h"
#include "Weather.h"
#include "FileHandler.h"
#include <iostream>
#include <limits>

int main() {
    vector<Location> locations; // вектор для хранения данных о локациях
    vector<Weather> weatherData; // вектор для хранения данных о погоде

    cout << "Zagruzka lokacij..." << endl; // сообщение загрузки о локациях из файла
    loadLocations("Location.txt", locations); // загрузка данных о городах из файла

    cout << "Zagruzka dannih o pogode..." << endl; // проверяем, что данные были загружены успешно
    loadWeather("Weather.txt", weatherData); // если данные не были загружены, выводим сообщение об ошибке и завершаем программу

    if (locations.empty() || weatherData.empty()) { // проверяем, что данные были загружены успешно
        cerr << "Oshibka: fajli ne zagruzeni ili pusty!" << endl; // если данные не были загружены, выводим сообщение об ошибке и завершаем программу
        return 1;
    }

    int choice = -1; // переменная для хранения выбора пользователя в меню
    do {
        cout << "\n========== MENU ==========" << endl;  // вывод меню для пользователя
        cout << "1. Pokazat lokacii\n";
        cout << "2. Pokazat pogodu\n";
        cout << "3. Dobavit lokaciju\n";
        cout << "4. Udalit lokaciju\n";
        cout << "5. Sortirovat pogodu po temperature\n";
        cout << "6. Najti maksimalnye osadki\n";
        cout << "7. Najti minimalnye osadki\n";
        cout << "8. Rasschitat srednyuyu vlazhnost (osadki = 0)\n";
        cout << "9. Sohranit dannie v Meteo.txt\n";
        cout << "0. Vihod\n";
        cout << "=========================" << endl;
        cout << "Viberite opciyu: ";
        if (!(cin >> choice)) { // проверка, что пользователь ввел число для выбора пункта в меню
            cout << "Nevernyy vvod. Vvedite chislo.\n"; // если пользователь ввел не число, выводим сообщение об ошибке и предлагаем ввод снова
            choice = -1;  // присвоение выбора на -1, чтобы продолжить цикл
            cin.clear();  // очистка флага ошибки ввода
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // игнорируем оставшуюся часть строки ввода
            continue;  // переход в начало цикла меню
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // очистка буфера после ввода числа, чтобы избежать проблем с последующим вводом строк

        switch (choice) { // обработка выбора пользователя в меню
        case 1:  // если пользователь выбрал 1, выводим список городов
            cout << "\n--- Lokacii ---" << endl;  // вывод заголовка списка
            printLocations(locations);  // вывод списка городов с помощью функции printLocations
            break;  // выход из блока case 1
        case 2:  // если пользователь выбрал 2, выводим данные о погоде
            cout << "\n--- Pogoda ---" << endl;  // вывод заголовка о погоде
            printWeather(weatherData);  // вывод данных о погоде с помощью функции printWeather
            break;
        case 3: {  // если пользователь выбрал 3, запрашиваем данные для нового города и добавляем его в вектор
            Location loc;  // создание объекта Location для хранения данных нового города
            cout << "Vvedite kod: ";  // запрос кода города
            cin >> loc.code;
            cin.ignore();
            cout << "Vvedite nazvanie: ";
            getline(cin, loc.name);  // запрос названия нового города
            cout << "Vvedite tip (gorod/selo): ";
            getline(cin, loc.type);  // запрос типа нового города (город или село)
            cout << "Vvedite region: ";
            getline(cin, loc.region);  // запрос региона нового города
            addLocation(locations, loc);  // добавление нового города в вектор с помощью функции addLocation
            cout << "Lokacija dobavlena!\n";
            break;
        }
        case 4: {  // если пользователь выбрал 4, запрашиваем название города для удаления и удаляем его из списка
            string name;  // создание строки для хранения названия города, которое пользователь хочет удалить
            cout << "Vvedite nazvanie lokacii dlya udaleniya: ";  // запрос названия города для удаления
            getline(cin, name);  // считывание названия города для удаления

            string codeToDelete;  // создание строки для хранения кода локации, которую нужно удалить из данных о погоде
            for (size_t i = 0; i < locations.size(); ++i) {  // проход по списку локаций, чтобы найти ту локацию, которую нужно удалить из данных о погоде
                if (locations[i].name == name) {  // если название локации совпало с введенным пользователем, сохраняем ее код в переменную codeToDelete и выходим из цикла
                    codeToDelete = locations[i].code;  // codeToDelete - индикатор для удаления, который нужно удалить из данных о погоде
                    break;   // выходим из цикла после нахождения нужной локации, чтобы не продолжать лишние итерации в случае
                }
            }

            if (removeLocation(locations, name)) {  // удаляем локацию из списка с помощью функции removeLocation и если удаление прошло успешно, удаляем все данные о погоде для этой локации из вектора weatherData
                for (auto it = weatherData.begin(); it != weatherData.end();) {  // проходим по вектору weatherData и удаляем элементы с кодом локации codeToDelete, которая была удалена из городов
                    if (it->locationCode == codeToDelete) {  // если код локации совпал с codeToDelete, удаляем этот элемент из вектора
                        it = weatherData.erase(it);  // weatherData.erase(it) - удаляет элемент, на который указывает итератор it, и возвращает итератор на следующий элемент после удаленного
                    }
                    else {  // если код локации не совпал с codeToDelete, просто переходим к следующему элементу
                        ++it;  // переход к следующему элементу вектора, если код локации не совпал с codeToDelete
                    }
                }
                cout << "Lokacija udalena.\n";   // вывод сообщения об успешном удалении города
            }
            else {  // если удаление города не прошло успешно (например, города с таким названием не найдено), выводим сообщение об ошибке
                cout << "Lokacija ne najdena.\n";  // вывод сообщения об ошибке, если локация с таким названием не найдена в списке
            }
            break;
        }
        case 5:  // если пользователь выбрал 5, сортируем данные о погоде по температуре с помощью функции sortWeatherByTemperature и выводим сообщение об успешной сортировке
            sortWeatherByTemperature(weatherData);  // сортируем данные о погоде по температуре с помощью функции sortWeatherByTemperature и выводим сообщение об успешной сортировке
            cout << "Pogoda sortirovana po temperature.\n";  // вывод сообщения об успешной сортировке данных о погоде по температуре
            break;
        case 6: {  // если пользователь выбрал 6, находим данные с максимальным значением осадков с помощью функции findMaxPrecipitation и выводим информацию на экран
            if (!weatherData.empty()) {  // проверка, что данные о погоде не пусты, чтобы избежать ошибок при поиске максимального значения
                Weather maxPrecip = findMaxPrecipitation(weatherData);  // находим данные с максимальным значением осадков с помощью функции findMaxPrecipitation и выводим информацию на экран
                cout << "Maksimalnye osadki: " << maxPrecip.precip << " mm v lokacii s kodom " << maxPrecip.locationCode << endl;  // вывод информации о погоде с максимальным значением осадков
            }
            break;
        }
        case 7: {  // если пользователь выбрал 7, находим данные с минимальным значением осадков с помощью функции findMinPrecipitation и выводим информацию на экран
            if (!weatherData.empty()) {  // проверка, что данные о погоде не пусты, чтобы избежать ошибок при поиске минимального значения
                Weather minPrecip = findMinPrecipitation(weatherData);  // находим данные с минимальным значением осадков с помощью функции findMinPrecipitation и выводим информацию на экран
                cout << "Minimalnye osadki: " << minPrecip.precip << " mm v lokacii s kodom " << minPrecip.locationCode << endl;  // вывод информации о погоде с минимальным значением осадков
            }
            break;
        }
        case 8: {  // если пользователь выбрал 8, рассчитываем среднюю влажность для дней с осадками = 0 с помощью функции calculateAverageHumidity и выводим результат
            double avgHumidity = calculateAverageHumidity(weatherData);  // рассчитываем среднюю влажность для дней с осадками = 0 с помощью функции calculateAverageHumidity и выводим результат
            cout << "Srednyaya vlazhnost (osadki = 0): " << avgHumidity << "%\n";  // вывод значения средней влажности для дней с осадками = 0 в процентах
            break;
        }
        case 9:  // если пользователь выбрал 9, сохраняем данные о городах и погоде в файл Meteo.txt с помощью функции saveMeteoData и выводим сообщение об успешном сохранении
            saveMeteoData("Meteo.txt", locations, weatherData);  // сохраняем данные о городах и погоде в файл Meteo.txt с помощью функции saveMeteoData и выводим сообщение об успешном сохранении
            cout << "Dannie sohraneny v Meteo.txt.\n";  // вывод сообщения об успешном сохранении данных в файл Meteo.txt
            break;
        case 0:  // если пользователь выбрал 0, выводим сообщение о выходе из программы
            cout << "Vihod iz programmy.\n";  // вывод сообщения о выходе из программы
            break;
        default:  // если пользователь ввел любое другое число, которое не представлено ни одним из пунктов в меню, выводим сообщение об ошибке и возвращаемся назад в меню
            cout << "Nevernyy vybor. Poprobujte snova.\n";  // вывод сообщения об ошибке, если пользователь ввел число, которое не соответствует ни одному из пунктов в меню
        }
    } while (choice != 0);  // выполнение программы до тех пор пока пользователь не введет 0 для выхода из программы

    return 0;   