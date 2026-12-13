
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cctype>
#include <clocale>

using namespace std;

// Структура для хранения информации о поезде
struct Train {
    int number;
    string departureStation;
    string arrivalStation;
    string departureTime;
    string arrivalTime;
    double price;
};

// Класс для управления расписанием поездов
class RailwaySchedule {
private:
    Train* trains;
    int count;
    int capacity;
    string fileName;

    // Увеличение размера динамического массива
    void resizeStorage() {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;

        Train* temp = new Train[newCapacity];

        for (int i = 0; i < count; i++) {
            temp[i] = trains[i];
        }

        delete[] trains;
        trains = temp;
        capacity = newCapacity;
    }

    // Проверка правильности формата времени
    bool validTime(const string& time) const {
        if (time.length() != 5 || time[2] != ':') {
            return false;
        }

        for (int i = 0; i < 5; i++) {
            if (i != 2 &&
                !isdigit(static_cast<unsigned char>(time[i]))) {
                return false;
            }
        }

        int hours = (time[0] - '0') * 10 + (time[1] - '0');
        int minutes = (time[3] - '0') * 10 + (time[4] - '0');

        return hours >= 0 && hours <= 23 &&
               minutes >= 0 && minutes <= 59;
    }

    // Поиск поезда по номеру
    int findIndex(int number) const {
        for (int i = 0; i < count; i++) {
            if (trains[i].number == number) {
                return i;
            }
        }

        return -1;
    }

public:
    // Конструктор класса
    RailwaySchedule(const string& file)
        : trains(nullptr), count(0), capacity(0), fileName(file) {
        load();
    }

    // Деструктор освобождает динамическую память
    ~RailwaySchedule() {
        delete[] trains;
    }

    // Запрещаем копирование объекта с динамическим массивом
    RailwaySchedule(const RailwaySchedule&) = delete;
    RailwaySchedule& operator=(const RailwaySchedule&) = delete;

    // Добавление нового поезда
    bool add(const Train& train) {
        if (train.number <= 0 ||
            train.price < 0 ||
            train.departureStation.empty() ||
            train.arrivalStation.empty() ||
            train.departureStation.find('|') != string::npos ||
            train.arrivalStation.find('|') != string::npos ||
            !validTime(train.departureTime) ||
            !validTime(train.arrivalTime) ||
            findIndex(train.number) != -1) {
            return false;
        }

        if (count == capacity) {
            resizeStorage();
        }

        trains[count] = train;
        count++;

        return true;
    }

    // Удаление поезда по номеру
    bool remove(int number) {
        int index = findIndex(number);

        if (index == -1) {
            return false;
        }

        for (int i = index; i < count - 1; i++) {
            trains[i] = trains[i + 1];
        }

        count--;

        return true;
    }

    // Вывод расписания
    void show() const {
        if (count == 0) {
            cout << "Расписание пусто.\n";
            return;
        }

        cout << "\n========== РАСПИСАНИЕ ПОЕЗДОВ ==========\n";

        cout << left
             << setw(10) << "Номер"
             << setw(22) << "Отправление"
             << setw(22) << "Прибытие"
             << setw(12) << "Отпр."
             << setw(12) << "Приб."
             << "Цена\n";

        cout << string(78, '-') << "\n";

        for (int i = 0; i < count; i++) {
            cout << left
                 << setw(10) << trains[i].number
                 << setw(22) << trains[i].departureStation
                 << setw(22) << trains[i].arrivalStation
                 << setw(12) << trains[i].departureTime
                 << setw(12) << trains[i].arrivalTime
                 << fixed << setprecision(2)
                 << trains[i].price << "\n";
        }
    }

    // Поиск по номеру поезда
    void searchNumber(int number) const {
        int index = findIndex(number);

        if (index == -1) {
            cout << "Поезд не найден.\n";
            return;
        }

        const Train& train = trains[index];

        cout << "\nНайден поезд:\n";
        cout << "Номер: " << train.number << "\n";
        cout << "Станция отправления: "
             << train.departureStation << "\n";
        cout << "Станция прибытия: "
             << train.arrivalStation << "\n";
        cout << "Время отправления: "
             << train.departureTime << "\n";
        cout << "Время прибытия: "
             << train.arrivalTime << "\n";
        cout << "Стоимость: "
             << train.price << "\n";
    }

    // Поиск поездов по маршруту
    void searchRoute(const string& from, const string& to) const {
        bool found = false;

        for (int i = 0; i < count; i++) {
            if (trains[i].departureStation == from &&
                trains[i].arrivalStation == to) {

                cout << "\nПоезд №" << trains[i].number << "\n";
                cout << "Отправление: "
                     << trains[i].departureTime << "\n";
                cout << "Прибытие: "
                     << trains[i].arrivalTime << "\n";
                cout << "Стоимость: "
                     << trains[i].price << "\n";

                found = true;
            }
        }

        if (!found) {
            cout << "Поезда по указанному маршруту не найдены.\n";
        }
    }

    // Сохранение расписания в файл
    bool save() const {
        ofstream out(fileName);

        if (!out.is_open()) {
            return false;
        }

        for (int i = 0; i < count; i++) {
            out << trains[i].number << "|"
                << trains[i].departureStation << "|"
                << trains[i].arrivalStation << "|"
                << trains[i].departureTime << "|"
                << trains[i].arrivalTime << "|"
                << fixed << setprecision(2)
                << trains[i].price << "\n";
        }

        return out.good();
    }

    // Загрузка расписания из файла
    void load() {
        ifstream in(fileName);

        if (!in.is_open()) {
            return;
        }

        string line;

        while (getline(in, line)) {
            stringstream ss(line);

            string number;
            string from;
            string to;
            string departure;
            string arrival;
            string price;
            string extra;

            if (!getline(ss, number, '|') ||
                !getline(ss, from, '|') ||
                !getline(ss, to, '|') ||
                !getline(ss, departure, '|') ||
                !getline(ss, arrival, '|') ||
                !getline(ss, price, '|') ||
                getline(ss, extra, '|')) {
                continue;
            }

            Train train{};

            stringstream numberStream(number);
            stringstream priceStream(price);

            numberStream >> train.number;
            priceStream >> train.price;

            if (numberStream.fail() || priceStream.fail()) {
                continue;
            }

            train.departureStation = from;
            train.arrivalStation = to;
            train.departureTime = departure;
            train.arrivalTime = arrival;

            add(train);
        }
    }

    // Экспорт расписания в отдельный текстовый отчет
    bool exportReport() const {
        ofstream out("schedule_report.txt");

        if (!out.is_open()) {
            return false;
        }

        out << "РАСПИСАНИЕ ПОЕЗДОВ\n\n";

        for (int i = 0; i < count; i++) {
            out << "Номер поезда: " << trains[i].number << "\n";
            out << "Отправление: "
                << trains[i].departureStation << "\n";
            out << "Прибытие: "
                << trains[i].arrivalStation << "\n";
            out << "Время отправления: "
                << trains[i].departureTime << "\n";
            out << "Время прибытия: "
                << trains[i].arrivalTime << "\n";
            out << "Стоимость: "
                << trains[i].price << "\n";
            out << "--------------------------\n";
        }

        return out.good();
    }
};

// Функция безопасного ввода строки
string readText(const string& message) {
    cout << message;

    string value;
    getline(cin, value);

    return value;
}

// Функция ввода целого числа
int readInt(const string& message) {
    while (true) {
        string value = readText(message);

        stringstream ss(value);
        int number;
        char extra;

        if ((ss >> number) && !(ss >> extra)) {
            return number;
        }

        cout << "Ошибка! Введите целое число.\n";
    }
}

// Функция ввода стоимости
double readDouble(const string& message) {
    while (true) {
        string value = readText(message);

        // Разрешаем вводить стоимость через запятую
        for (char& c : value) {
            if (c == ',') {
                c = '.';
            }
        }

        stringstream ss(value);
        double number;
        char extra;

        if ((ss >> number) && !(ss >> extra) && number >= 0) {
            return number;
        }

        cout << "Ошибка! Введите неотрицательную стоимость.\n";
    }
}

// Вывод меню программы
void menu() {
    cout << "\n========== РАСПИСАНИЕ ПОЕЗДОВ ==========\n";
    cout << "1. Показать расписание\n";
    cout << "2. Добавить поезд\n";
    cout << "3. Удалить поезд\n";
    cout << "4. Найти поезд по номеру\n";
    cout << "5. Найти по маршруту\n";
    cout << "6. Сохранить расписание\n";
    cout << "7. Экспортировать отчет TXT\n";
    cout << "8. Помощь\n";
    cout << "0. Выход\n";
    cout << "========================================\n";
}

// Справка по программе
void help() {
    cout << "\nСПРАВКА ПО ПРОГРАММЕ\n";
    cout << "1 — просмотр всех поездов.\n";
    cout << "2 — добавление нового поезда.\n";
    cout << "3 — удаление поезда по номеру.\n";
    cout << "4 — поиск по номеру поезда.\n";
    cout << "5 — поиск по маршруту.\n";
    cout << "6 — сохранение данных в файл.\n";
    cout << "7 — создание текстового отчета.\n";
    cout << "0 — завершение работы программы.\n";
}

// Главная функция программы
int main() {
    setlocale(LC_ALL, "");

    RailwaySchedule schedule("trains.txt");

    cout << "Добро пожаловать в систему расписания поездов!\n";

    bool running = true;

    while (running) {
        menu();

        int choice = readInt("Выберите пункт меню: ");

        switch (choice) {
        case 1:
            schedule.show();
            break;

        case 2: {
            Train train{};

            train.number = readInt("Введите номер поезда: ");
            train.departureStation =
                readText("Введите станцию отправления: ");
            train.arrivalStation =
                readText("Введите станцию прибытия: ");
            train.departureTime =
                readText("Введите время отправления (ЧЧ:ММ): ");
            train.arrivalTime =
                readText("Введите время прибытия (ЧЧ:ММ): ");
            train.price = readDouble("Введите стоимость билета: ");

            if (schedule.add(train)) {
                cout << "Поезд успешно добавлен!\n";
            } else {
                cout << "Ошибка! Проверьте введенные данные.\n";
                cout << "Возможно, такой номер уже существует.\n";
            }

            break;
        }

        case 3: {
            int number = readInt("Введите номер поезда для удаления: ");

            string answer = readText(
                "Подтвердить удаление? (1 — да, 0 — нет): "
            );

            if (answer == "1") {
                if (schedule.remove(number)) {
                    cout << "Поезд успешно удален.\n";
                } else {
                    cout << "Поезд с таким номером не найден.\n";
                }
            } else {
                cout << "Удаление отменено.\n";
            }

            break;
        }

        case 4: {
            int number = readInt("Введите номер поезда: ");
            schedule.searchNumber(number);
            break;
        }

        case 5: {
            string from = readText("Введите станцию отправления: ");
            string to = readText("Введите станцию прибытия: ");

            schedule.searchRoute(from, to);
            break;
        }

        case 6:
            if (schedule.save()) {
                cout << "Расписание успешно сохранено!\n";
            } else {
                cout << "Ошибка сохранения файла.\n";
            }
            break;

        case 7:
            if (schedule.exportReport()) {
                cout << "Отчет успешно создан!\n";
            } else {
                cout << "Ошибка создания отчета.\n";
            }
            break;

        case 8:
            help();
            break;

        case 0:
            if (schedule.save()) {
                cout << "Данные сохранены.\n";
            } else {
                cout << "Не удалось сохранить данные.\n";
            }

            cout << "Работа программы завершена.\n";
            running = false;
            break;

        default:
            cout << "Неверный пункт меню. Выберите от 0 до 8.\n";
        }
    }

    return 0;
}
