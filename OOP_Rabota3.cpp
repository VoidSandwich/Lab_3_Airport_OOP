#include <iostream>
#include <string>
#include <vector>
#include <memory>       // Для unique_ptr, make_unique
#include <stdexcept>    // Для исключений
#include <algorithm>    // Для max_element
#include <iomanip>      // Для setw, setprecision
#include <limits>       // Для numeric_limits
#include <sstream>      // Для istringstream
#include <clocale>      // Для setlocale
#include <cctype>       // Для isdigit, isalpha
#define NOMINMAX
#include <windows.h>


using namespace std;

// 1. Интерфейс (Стратегия) 
class IDiscountStrategy {
public:
    virtual double calculateFinalPrice(double basePrice) const = 0;
    virtual string getDescription() const = 0;
    virtual ~IDiscountStrategy() = default;
};

//2. Конкретные Стратегии (Наследование, Полиморфизм)

class NoDiscount : public IDiscountStrategy {
public:
    double calculateFinalPrice(double basePrice) const override {
        return basePrice;
    }
    string getDescription() const override {
        return "Без скидки";
    }
};

class FixedDiscount : public IDiscountStrategy {
private:
    double discountAmount;

public:
    explicit FixedDiscount(double amount) : discountAmount(amount) {
        if (amount <= 0) {
            throw invalid_argument("Сумма скидки должна быть положительной.");
        }
    }

    double calculateFinalPrice(double basePrice) const override {
        return max(0.0, basePrice - discountAmount);
    }

    string getDescription() const override {
        ostringstream oss;
        oss << "Фикс. скидка: " << fixed << setprecision(2) << discountAmount << " руб.";
        return oss.str();
    }
};

//3. Класс Тариф (Контекст)
class Tariff {
private:
    string destination;
    double basePrice;
    unique_ptr<IDiscountStrategy> strategy;

public:
    Tariff(const string& dest, double price, unique_ptr<IDiscountStrategy> strat)
        : destination(dest), basePrice(price), strategy(move(strat)) {

        if (destination.empty()) {
            throw invalid_argument("Направление не может быть пустым.");
        }
        if (price <= 0) {
            throw invalid_argument("Базовая цена должна быть положительной.");
        }
        if (!strategy) {
            throw invalid_argument("Стратегия скидки не установлена.");
        }
    }

    double getFinalPrice() const {
        return strategy->calculateFinalPrice(basePrice);
    }
    const string& getDestination() const {
        return destination;
    }
    double getBasePrice() const {
        return basePrice;
    }
    string getDiscountInfo() const {
        return strategy->getDescription();
    }
};


//4. Класс Аэропорт 
class Airport {
private:
    vector<Tariff> tariffs;

public:
    void addTariff(const string& dest, double price) {
        tariffs.emplace_back(dest, price, make_unique<NoDiscount>());
        cout << "Добавлен тариф без скидки: " << dest << endl;
    }

    void addDiscountedTariff(const string& dest, double price, unique_ptr<IDiscountStrategy> strategy) {
        tariffs.emplace_back(dest, price, move(strategy));
        cout << "Добавлен тариф со скидкой: " << dest << endl;
    }

    const Tariff& findMostExpensiveTariff() const {
        if (tariffs.empty()) {
            throw runtime_error("Список тарифов пуст.");
        }

        auto mostExpensiveIt = max_element(
            tariffs.begin(),
            tariffs.end(),
            [](const Tariff& a, const Tariff& b) {
                return a.getFinalPrice() < b.getFinalPrice();
            }
        );
        return *mostExpensiveIt;
    }

    double getAveragePrice() const {
        if (tariffs.empty()) {
            throw runtime_error("Список тарифов пуст.");
        }

        double total = 0.0;
        for (const auto& tariff : tariffs) {
            total += tariff.getFinalPrice();
        }
        return total / tariffs.size();
    }

    bool deleteTariff(size_t index) {
        if (index >= tariffs.size()) {
            return false;
        }

        string deletedDest = tariffs[index].getDestination();

        tariffs.erase(tariffs.begin() + index);

        cout << "Тариф на направление '" << deletedDest << "' успешно удален." << endl;
        return true;
    }

    size_t getTariffCount() const {
        return tariffs.size();
    }

    void printAllTariffs() const {
        cout << "\n--- Все тарифы ---" << endl;
        if (tariffs.empty()) {
            cout << "(Список пуст)" << endl;
            return;
        }

        cout << left << setw(4) << "#"
            << setw(20) << "Направление"
            << setw(15) << "Баз. цена"
            << setw(30) << "Скидка"
            << setw(15) << "Фин. цена" << endl;
        cout << string(84, '-') << endl;

        cout << fixed << setprecision(2);
        for (size_t i = 0; i < tariffs.size(); ++i) {
            cout << left << setw(4) << (i + 1) // Выводим 1-based номер
                << setw(20) << tariffs[i].getDestination()
                << setw(15) << tariffs[i].getBasePrice()
                << setw(30) << tariffs[i].getDiscountInfo()
                << setw(15) << tariffs[i].getFinalPrice() << endl;
        }
        cout << string(84, '-') << endl;
    }
};

//5. Вспомогательные функции для валидации ввода 

static void clearInputBuffer() {

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static bool isValidInteger(const string& str, int& result) {
    if (str.empty() || str.find_first_not_of(" \t\r\n") == string::npos) {
        return false;
    }
    istringstream iss(str);
    iss >> result;
    string remainder;
    iss >> ws >> remainder;
    return iss.eof() && remainder.empty();
}

static bool isValidDouble(const string& str, double& result) {
    if (str.empty() || str.find_first_not_of(" \t\r\n") == string::npos) {
        return false;
    }
    string cleaned = str;
    replace(cleaned.begin(), cleaned.end(), ',', '.');
    istringstream iss(cleaned);
    iss >> result;
    string remainder;
    iss >> ws >> remainder;
    return iss.eof() && remainder.empty();
}

static string readNonEmptyString(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        getline(cin, s);

        if (cin.fail()) {
            cout << "Ошибка чтения. Повторите ввод." << endl;
            clearInputBuffer();
            continue;
        }
        s.erase(0, s.find_first_not_of(" \t\r\n"));
        s.erase(s.find_last_not_of(" \t\r\n") + 1);

        if (!s.empty()) {
            return s;
        }
        else {
            cout << "Пустая строка недопустима. Повторите ввод." << endl;
        }
    }
}

// Проверка имени направления (только буквы, пробелы, -)
static bool isValidDestinationName(const string& name) {
    if (name.empty()) {
        return false;
    }
    for (char const& ch : name) {
        unsigned char uch = static_cast<unsigned char>(ch);

        // Явно запрещаем цифры
        if (isdigit(uch)) {
            return false;
        }

        // Разрешаем только буквы (с учетом локали), пробелы и дефис
        if (!isalpha(uch) && !isspace(uch) && ch != '-') {
            return false;
        }
    }
    return true; // Проверку прошли
}

// Чтение имени направления с валидацией
static string readDestinationName(const string& prompt) {
    while (true) {
        string name = readNonEmptyString(prompt);
        if (isValidDestinationName(name)) {
            return name;
        }
        else {
            cout << "Ошибка: Направление должно содержать только буквы, пробелы или '-'." << endl;
        }
    }
}

static int readIntInRange(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string input = readNonEmptyString(prompt);
        int value;
        if (isValidInteger(input, value)) {
            if (value >= minValue && value <= maxValue) {
                return value;
            }
            else {
                cout << "Значение должно быть в диапазоне ("
                    << minValue << ", " << maxValue << ")" << endl;
            }
        }
        else {
            cout << "Некорректный ввод. Введите целое число от "
                << minValue << " до " << maxValue << endl;
        }
    }
}

static double readPositiveDouble(const string& prompt, double minValue, double maxValue = 1000000.0) {
    while (true) {
        string input = readNonEmptyString(prompt);
        double value;
        if (isValidDouble(input, value)) {
            if (value >= minValue && value <= maxValue) {
                return value;
            }
            else {
                cout << "Значение должно быть в диапазоне ("
                    << minValue << ", " << maxValue << ")" << endl;
            }
        }
        else {
            cout << "Некорректный ввод. Введите число (допускается ',' или '.') от "
                << minValue << " до " << fixed << setprecision(2) << maxValue << endl;
        }
    }
}

//6. Функции-действия для меню

static void actionViewTariffs(const Airport& airport) {
    airport.printAllTariffs();
}

static void actionAddRegularTariff(Airport& airport) {
    try {
        string dest = readDestinationName("Введите направление: ");
        double price = readPositiveDouble("Введите базовую цену (руб., мин. 1.0): ", 1.0);
        airport.addTariff(dest, price);
    }
    catch (const exception& e) {
        cout << "Ошибка при добавлении тарифа: " << e.what() << endl;
    }
}

static void actionAddDiscountedTariff(Airport& airport) {
    try {
        string dest = readDestinationName("Введите направление: ");
        double price = readPositiveDouble("Введите базовую цену (руб., мин. 1.0): ", 1.0);

        double discount;
        while (true) {
            discount = readPositiveDouble("Введите сумму фикс. скидки (руб.): ", 0.01);

            if (discount > price) {
                cout << "Ошибка: Скидка (" << fixed << setprecision(2) << discount
                    << ") не может быть больше базовой цены (" << price << ")." << endl;
                cout << "Повторите ввод." << endl;
            }
            else {
                break;
            }
        }

        auto strategy = make_unique<FixedDiscount>(discount);
        airport.addDiscountedTariff(dest, price, move(strategy));
    }
    catch (const exception& e) {
        cout << "Ошибка при добавлении тарифа: " << e.what() << endl;
    }
}


static void actionFindMostExpensive(const Airport& airport) {
    try {
        const Tariff& mostExpensive = airport.findMostExpensiveTariff();
        cout << "\n--- Самый дорогой тариф ---" << endl;
        cout << "Направление: " << mostExpensive.getDestination() << endl;
        cout << "Базовая цена: " << fixed << setprecision(2) << mostExpensive.getBasePrice() << endl;
        cout << "Скидка: " << mostExpensive.getDiscountInfo() << endl;
        cout << "Финальная цена: " << mostExpensive.getFinalPrice() << " руб." << endl;
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

static void actionGetAveragePrice(const Airport& airport) {
    try {
        double avg = airport.getAveragePrice();
        cout << "\nСредняя финальная стоимость всех тарифов: "
            << fixed << setprecision(2) << avg << " руб." << endl;
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

static void actionDeleteTariff(Airport& airport) {
    if (airport.getTariffCount() == 0) {
        cout << "Список тарифов пуст. Нечего удалять." << endl;
        return;
    }

    cout << "Какой тариф вы хотите удалить?" << endl;
    airport.printAllTariffs();

    int numToDelete = readIntInRange(
        "Введите номер тарифа для удаления (0 для отмены): ",
        0,
        static_cast<int>(airport.getTariffCount()) // Макс. номер
    );

    if (numToDelete == 0) {
        cout << "Удаление отменено." << endl;
        return;
    }

    size_t index = static_cast<size_t>(numToDelete - 1);

    airport.deleteTariff(index);
}


static void printMenu() {
    cout << "\n--- Меню Кассы Аэропорта ---" << endl;
    cout << "1. Показать все тарифы" << endl;
    cout << "2. Добавить обычный тариф (без скидки)" << endl;
    cout << "3. Добавить тариф (с фиксированной скидкой)" << endl;
    cout << "4. Найти самый дорогой тариф" << endl;
    cout << "5. Показать среднюю стоимость тарифов" << endl;
    cout << "6. Удалить тариф" << endl;
    cout << "0. Выход" << endl;
}

// --- 7. Главная функция (main) ---
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");


    Airport myAirport;

    // Тестовые данные
    cout << "Проверка тестовых данных..." << endl;
    try {
        myAirport.addTariff("Санкт-Петербург", 12000.0);
        myAirport.addDiscountedTariff("Берлин", 45000.0, make_unique<FixedDiscount>(10000.0));
        myAirport.addTariff("Москва", 15000.0);
        myAirport.addDiscountedTariff("Сургут", 25000.0, make_unique<FixedDiscount>(5000.0));

    }
    catch (const exception& e) {
        cout << "Ошибка при добавлении тестовых данных: " << e.what() << endl;
    }

    while (true) {
        printMenu();
        int choice = readIntInRange("Выберите пункт меню: ", 0, 6);

        switch (choice) {
        case 1:
            actionViewTariffs(myAirport);
            break;
        case 2:
            actionAddRegularTariff(myAirport);
            break;
        case 3:
            actionAddDiscountedTariff(myAirport);
            break;
        case 4:
            actionFindMostExpensive(myAirport);
            break;
        case 5:
            actionGetAveragePrice(myAirport);
            break;
        case 6:
            actionDeleteTariff(myAirport);
            break;
        case 0:
            cout << "Завершение работы. До свидания!" << endl;
            return 0;
        }
    }

    return 0;
}