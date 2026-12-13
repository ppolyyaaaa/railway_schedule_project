#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <windows.h>

using namespace std;

// Структура для хранения информации о поезде
struct Train {
    int number;
    string departureCity;
    string arrivalCity;
    string departureTime;
    string arrivalTime;
    double ticketPrice;
};

// Класс для управления расписанием поездов
class RailwaySchedule {
private:
    Train* trains;
    int count;
    int capacity;

    // Увеличение размера массива
    void expandArray() {
        capacity *= 2;

        Train* newTrains = new Train[capacity];

        for (int i = 0; i < count; i++) {
            newTrains[i] = trains[i];
        }

        delete[] trains;
        trains = newTrains;
    }

public:
    // Конструктор
    RailwaySchedule() {
        count = 0;
        capacity = 10;
        trains = new Train[capacity];
    }

    // Деструктор
    ~RailwaySchedule() {
        delete[] trains;
    }

    // Проверка наличия номера поезда
    bool numberExists(int number) const {
        for (int i = 0; i < count; i++) {
            if (trains[i].number == number) {
                return true;
            }
        }

        return false;
    }

    // Добавление поезда
    void addTrain() {
        Train train;

        cout << "\n=== ДОБАВЛЕНИЕ ПОЕЗДА ===\n";

        cout << "Введите номер поезда: ";
        if (!(cin >> train.number) || train.number <= 0) {
            cout << "Ошибка: номер должен быть положительным числом.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (numberExists(train.number)) {
            cout << "Поезд с таким номером уже существует.\n";
            return;
        }

        cout << "Введите город отправления: ";
        getline(cin, train.departureCity);

        cout << "Введите город прибытия: ";
        getline(cin, train.arrivalCity);

        cout << "Введите время отправления: ";
        getline(cin, train.departureTime);

        cout << "Введите время прибытия: ";
        getline(cin, train.arrivalTime);

        cout << "Введите стоимость билета: ";

        if (!(cin >> train.ticketPrice) || train.ticketPrice < 0) {
            cout << "Ошибка: неверная стоимость билета.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (train.departureCity.empty() ||
            train.arrivalCity.empty() ||
            train.departureTime.empty() ||
            train.arrivalTime.empty()) {
            cout << "Ошибка: поля не должны быть пустыми.\n";
            return;
        }

        if (count == capacity) {
            expandArray();
        }

        trains[count] = train;
        count++;

        cout << "\nПоезд успешно добавлен!\n";
    }

    // Вывод расписания
    void showSchedule() const {
        cout << "\n========== РАСПИСАНИЕ ПОЕЗДОВ ==========\n";

        if (count == 0) {
            cout << "Расписание пустое.\n";
            return;
        }

        cout << left
             << setw(10) << "Номер"
             << setw(22) << "Отправление"
             << setw(22) << "Прибытие"
             << setw(15) << "Время отпр."
             << setw(15) << "Время приб."
             << setw(12) << "Цена" << "\n";

        cout << string(96, '-') << "\n";

        for (int i = 0; i < count; i++) {
            cout << left
                 << setw(10) << trains[i].number
                 << setw(22) << trains[i].departureCity
                 << setw(22) << trains[i].arrivalCity
                 << setw(15) << trains[i].departureTime
                 << setw(15) << trains[i].arrivalTime
                 << fixed << setprecision(2)
                 << trains[i].ticketPrice << "\n";
        }

        cout << "\nВсего поездов: " << count << "\n";
    }

    // Удаление поезда
    void removeTrain() {
        int number;

        cout << "\nВведите номер поезда для удаления: ";

        if (!(cin >> number)) {
            cout << "Ошибка ввода.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < count; i++) {
            if (trains[i].number == number) {
                for (int j = i; j < count - 1; j++) {
                    trains[j] = trains[j + 1];
                }

                count--;

                cout << "Поезд успешно удалён.\n";
                return;
            }
        }

        cout << "Поезд с таким номером не найден.\n";
    }

    // Поиск по номеру поезда
    void searchByNumber() const {
        int number;

        cout << "\nВведите номер поезда: ";

        if (!(cin >> number)) {
            cout << "Ошибка ввода.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < count; i++) {
            if (trains[i].number == number) {
                cout << "\nПоезд найден:\n";
                cout << "Номер: " << trains[i].number << "\n";
                cout << "Город отправления: "
                     << trains[i].departureCity << "\n";
                cout << "Город прибытия: "
                     << trains[i].arrivalCity << "\n";
                cout << "Время отправления: "
                     << trains[i].departureTime << "\n";
                cout << "Время прибытия: "
                     << trains[i].arrivalTime << "\n";
                cout << "Стоимость билета: "
                     << fixed << setprecision(2)
                     << trains[i].ticketPrice << "\n";
                return;
            }
        }

        cout << "Поезд не найден.\n";
    }

    // Поиск по маршруту
    void searchByRoute() const {
        string departure;
        string arrival;

        cout << "\nВведите город отправления: ";
        getline(cin, departure);

        cout << "Введите город прибытия: ";
        getline(cin, arrival);

        bool found = false;

        cout << "\nРезультаты поиска:\n";

        for (int i = 0; i < count; i++) {
            if (trains[i].departureCity == departure &&
                trains[i].arrivalCity == arrival) {

                cout << "Поезд № " << trains[i].number
                     << " | " << trains[i].departureCity
                     << " - " << trains[i].arrivalCity
                     << " | Отправление: " << trains[i].departureTime
                     << " | Прибытие: " << trains[i].arrivalTime
                     << " | Цена: " << trains[i].ticketPrice << "\n";

                found = true;
            }
        }

        if (!found) {
            cout << "Поезда по указанному маршруту не найдены.\n";
        }
    }

    // Сохранение расписания в файл
    bool saveToFile() const {
        ofstream file("trains.txt");

        if (!file.is_open()) {
            cout << "Не удалось открыть файл для сохранения.\n";
            return false;
        }

        for (int i = 0; i < count; i++) {
            file << trains[i].number << "|"
                 << trains[i].departureCity << "|"
                 << trains[i].arrivalCity << "|"
                 << trains[i].departureTime << "|"
                 << trains[i].arrivalTime << "|"
                 << trains[i].ticketPrice << "\n";
        }

        file.close();

        cout << "Данные успешно сохранены в trains.txt.\n";
        return true;
    }

    // Загрузка расписания из файла
    void loadFromFile() {
        ifstream file("trains.txt");

        if (!file.is_open()) {
            cout << "Файл trains.txt не найден.\n";
            return;
        }

        count = 0;

        string line;

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            Train train;
            string numberText;
            string priceText;

            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            size_t p4 = line.find('|', p3 + 1);
            size_t p5 = line.find('|', p4 + 1);

            if (p1 == string::npos ||
                p2 == string::npos ||
                p3 == string::npos ||
                p4 == string::npos ||
                p5 == string::npos) {
                continue;
            }

            try {
                numberText = line.substr(0, p1);
                train.number = stoi(numberText);

                train.departureCity =
                    line.substr(p1 + 1, p2 - p1 - 1);

                train.arrivalCity =
                    line.substr(p2 + 1, p3 - p2 - 1);

                train.departureTime =
                    line.substr(p3 + 1, p4 - p3 - 1);

                train.arrivalTime =
                    line.substr(p4 + 1, p5 - p4 - 1);

                priceText = line.substr(p5 + 1);
                train.ticketPrice = stod(priceText);

                if (train.number <= 0 ||
                    train.ticketPrice < 0 ||
                    numberExists(train.number)) {
                    continue;
                }

                if (count == capacity) {
                    expandArray();
                }

                trains[count] = train;
                count++;
            }
            catch (...) {
                continue;
            }
        }

        file.close();

        cout << "Загружено поездов: " << count << "\n";
    }

    // Создание текстового отчёта
    void createReport() const {
        ofstream file("schedule_report.txt");

        if (!file.is_open()) {
            cout << "Не удалось создать отчёт.\n";
            return;
        }

        file << "ОТЧЁТ О РАСПИСАНИИ ПОЕЗДОВ\n";
        file << "========================================\n\n";

        file << left
             << setw(10) << "Номер"
             << setw(22) << "Отправление"
             << setw(22) << "Прибытие"
             << setw(15) << "Время отпр."
             << setw(15) << "Время приб."
             << "Цена\n";

        file << string(90, '-') << "\n";

        for (int i = 0; i < count; i++) {
            file << left
                 << setw(10) << trains[i].number
                 << setw(22) << trains[i].departureCity
                 << setw(22) << trains[i].arrivalCity
                 << setw(15) << trains[i].departureTime
                 << setw(15) << trains[i].arrivalTime
                 << fixed << setprecision(2)
                 << trains[i].ticketPrice << "\n";
        }

        file << "\nВсего поездов: " << count << "\n";

        file.close();

        cout << "Отчёт создан: schedule_report.txt\n";
    }
};

// Главное меню программы
int main() {
    // Настройка кодировки консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    RailwaySchedule schedule;

    int choice;
    bool running = true;

    // Автоматическая загрузка данных
    schedule.loadFromFile();

    while (running) {
        cout << "\n";
        cout << "============================================\n";
        cout << "          РАСПИСАНИЕ ПОЕЗДОВ\n";
        cout << "============================================\n";
        cout << "1. Показать расписание\n";
        cout << "2. Добавить поезд\n";
        cout << "3. Удалить поезд\n";
        cout << "4. Найти поезд по номеру\n";
        cout << "5. Найти поезд по маршруту\n";
        cout << "6. Загрузить данные из файла\n";
        cout << "7. Создать текстовый отчёт\n";
        cout << "8. Сохранить расписание\n";
        cout << "0. Выход\n";
        cout << "============================================\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            cout << "Ошибка: введите номер пункта меню.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                schedule.showSchedule();
                break;

            case 2:
                schedule.addTrain();
                break;

            case 3:
                schedule.removeTrain();
                break;

            case 4:
                schedule.searchByNumber();
                break;

            case 5:
                schedule.searchByRoute();
                break;

            case 6:
                schedule.loadFromFile();
                break;

            case 7:
                schedule.createReport();
                break;

            case 8:
                schedule.saveToFile();
                break;

            case 0:
                schedule.saveToFile();
                running = false;
                cout << "Программа завершена.\n";
                break;

            default:
                cout << "Такого пункта меню нет. Попробуйте ещё раз.\n";
                break;
        }
    }

    return 0;
}
