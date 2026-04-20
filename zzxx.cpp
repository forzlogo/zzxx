```cpp
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include <limits>
#include <algorithm>

// ==================== ЗАДАЧА 1.3 ====================
// Сущность Имя, которая описывается тремя параметрами: 
// Фамилия, Личное имя, Отчество

class Name {
private:
    std::string surname;     // Фамилия
    std::string firstName;   // Личное имя
    std::string patronymic;  // Отчество

public:
    // Конструкторы для задачи 1.3
    Name() : surname(""), firstName(""), patronymic("") {}
    
    // Только личное имя
    Name(const std::string& firstName) 
        : surname(""), firstName(firstName), patronymic("") {}
    
    // Личное имя и фамилия
    Name(const std::string& firstName, const std::string& surname)
        : surname(surname), firstName(firstName), patronymic("") {}
    
    // Личное имя, фамилия, отчество
    Name(const std::string& firstName, const std::string& surname, const std::string& patronymic)
        : surname(surname), firstName(firstName), patronymic(patronymic) {}
    
    // Геттеры
    std::string getSurname() const { return surname; }
    std::string getFirstName() const { return firstName; }
    std::string getPatronymic() const { return patronymic; }
    
    // Сеттеры
    void setSurname(const std::string& s) { surname = s; }
    void setFirstName(const std::string& n) { firstName = n; }
    void setPatronymic(const std::string& p) { patronymic = p; }
    
    // Приведение к строковому виду
    std::string toString() const {
        std::string result;
        
        if (!surname.empty()) {
            result = surname;
        }
        if (!firstName.empty()) {
            if (!result.empty()) result += " ";
            result += firstName;
        }
        if (!patronymic.empty()) {
            if (!result.empty()) result += " ";
            result += patronymic;
        }
        
        if (result.empty()) {
            return "<Не указано>";
        }
        return result;
    }
    
    void print() const {
        std::cout << toString();
    }
};

// ==================== ЗАДАЧА 2.2 ====================
// Человек с именем (использует сущность Имя)

class Person {
protected:
    Name name;
    int height;
    Person* father;  // Отец (для задачи 2.3)

public:
    // Конструктор для задачи 2.2
    Person(const Name& name, int height) 
        : name(name), height(height), father(nullptr) {}
    
    // Конструктор для задачи 2.3 (с отцом)
    Person(const Name& name, int height, Person* father)
        : name(name), height(height), father(father) {
        
        // Если у человека нет фамилии, но есть отец с фамилией - берём фамилию отца
        if (this->name.getSurname().empty() && father != nullptr && 
            !father->getName().getSurname().empty()) {
            this->name.setSurname(father->getName().getSurname());
        }
        
        // Если у человека нет отчества, а у отца есть имя - формируем отчество
        if (this->name.getPatronymic().empty() && father != nullptr && 
            !father->getName().getFirstName().empty()) {
            std::string patronymicFromFather = father->getName().getFirstName() + "ович";
            this->name.setPatronymic(patronymicFromFather);
        }
    }
    
    std::string toString() const {
        std::ostringstream oss;
        oss << name.toString() << ", рост: " << height;
        return oss.str();
    }
    
    void print() const {
        std::cout << toString();
    }
    
    Name getName() const { return name; }
    int getHeight() const { return height; }
    Person* getFather() const { return father; }
};

// ==================== ЗАДАЧА 3.2 ====================
// Сущность Точка

class Point {
private:
    int x, y;
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    int getX() const { return x; }
    int getY() const { return y; }
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    
    std::string toString() const {
        std::ostringstream oss;
        oss << "{" << x << ";" << y << "}";
        return oss.str();
    }
    
    void print() const {
        std::cout << toString();
    }
    
    double distanceTo(const Point& other) const {
        int dx = x - other.x;
        int dy = y - other.y;
        return std::sqrt(dx*dx + dy*dy);
    }
};

// Ломаная для задачи 3.2 и 5.7
class Polyline {
private:
    std::vector<Point> points;
    
public:
    // Конструктор без параметров (задача 4.9)
    Polyline() {}
    
    // Конструктор с указанием набора точек (задача 4.9)
    Polyline(const std::vector<Point>& points) : points(points) {}
    
    // Добавление точки
    void addPoint(const Point& p) {
        points.push_back(p);
    }
    
    // Добавление массива точек (задача 5.7)
    void addPoints(const std::vector<Point>& newPoints) {
        for (const auto& p : newPoints) {
            points.push_back(p);
        }
    }
    
    // Получение общей длины ломаной (задача 5.7)
    double getTotalLength() const {
        if (points.size() < 2) return 0.0;
        
        double total = 0.0;
        for (size_t i = 0; i < points.size() - 1; ++i) {
            total += points[i].distanceTo(points[i + 1]);
        }
        return total;
    }
    
    // Приведение к строковому виду
    std::string toString() const {
        std::ostringstream oss;
        oss << "Линия [";
        for (size_t i = 0; i < points.size(); ++i) {
            if (i > 0) oss << ", ";
            oss << points[i].toString();
        }
        oss << "]";
        return oss.str();
    }
    
    void print() const {
        std::cout << toString();
    }
    
    // Получение первой точки
    Point getFirstPoint() const {
        if (points.empty()) {
            return Point(0, 0);
        }
        return points[0];
    }
    
    // Установка первой точки
    void setFirstPoint(const Point& p) {
        if (points.empty()) {
            points.push_back(p);
        } else {
            points[0] = p;
        }
    }
    
    // Получение последней точки
    Point getLastPoint() const {
        if (points.empty()) {
            return Point(0, 0);
        }
        return points[points.size() - 1];
    }
    
    // Установка последней точки
    void setLastPoint(const Point& p) {
        if (points.empty()) {
            points.push_back(p);
        } else {
            points[points.size() - 1] = p;
        }
    }
    
    const std::vector<Point>& getPoints() const { return points; }
};

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

// Проверка, состоит ли строка только из букв
bool isOnlyLetters(const std::string& str) {
    if (str.empty()) return true;
    for (char c : str) {
        if (!((c >= 'А' && c <= 'Я') || (c >= 'а' && c <= 'я') || 
              (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            return false;
        }
    }
    return true;
}

// Безопасный ввод целого числа
int safeInputInt(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка! Введите целое число: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

// Ввод строки с проверкой на буквы
std::string inputStringWithCheck(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    while (!isOnlyLetters(value) && !value.empty()) {
        std::cout << "Ошибка! Используйте только буквы: ";
        std::getline(std::cin, value);
    }
    return value;
}

// Ввод имени с клавиатуры
Name inputName() {
    std::string firstName, surname, patronymic;
    
    std::cout << "\n=== Ввод имени ===\n";
    firstName = inputStringWithCheck("Введите личное имя: ");
    surname = inputStringWithCheck("Введите фамилию (или Enter для пропуска): ");
    patronymic = inputStringWithCheck("Введите отчество (или Enter для пропуска): ");
    
    if (surname.empty() && patronymic.empty()) {
        return Name(firstName);
    } else if (patronymic.empty()) {
        return Name(firstName, surname);
    } else {
        return Name(firstName, surname, patronymic);
    }
}

// Ввод точки с клавиатуры
Point inputPoint(const std::string& pointName) {
    std::cout << "\nВвод точки " << pointName << ":\n";
    int x = safeInputInt("  x = ");
    int y = safeInputInt("  y = ");
    return Point(x, y);
}

// Ввод ломаной с клавиатуры
Polyline inputPolyline() {
    Polyline polyline;
    int numPoints = safeInputInt("Сколько точек будет в ломаной? ");
    
    for (int i = 0; i < numPoints; ++i) {
        std::stringstream ss;
        ss << i + 1;
        Point p = inputPoint(ss.str());
        polyline.addPoint(p);
    }
    
    return polyline;
}

// ==================== ЗАДАЧА 1.3 ====================
void task13() {
    std::cout << "\n========== ЗАДАЧА 1.3 ==========\n";
    std::cout << "Сущность Имя (Фамилия, Личное имя, Отчество)\n\n";
    
    std::cin.ignore();
    
    // Ввод трёх имён с клавиатуры
    std::cout << "Ввод ПЕРВОГО имени:\n";
    Name name1 = inputName();
    
    std::cout << "\nВвод ВТОРОГО имени:\n";
    Name name2 = inputName();
    
    std::cout << "\nВвод ТРЕТЬЕГО имени:\n";
    Name name3 = inputName();
    
    // Вывод результатов
    std::cout << "\n=== Результаты ===\n";
    std::cout << "1. Имя: ";
    name1.print();
    std::cout << "\n2. Имя: ";
    name2.print();
    std::cout << "\n3. Имя: ";
    name3.print();
    std::cout << "\n";
}

// ==================== ЗАДАЧА 2.2 ====================
void task22() {
    std::cout << "\n========== ЗАДАЧА 2.2 ==========\n";
    std::cout << "Человек с именем (использует сущность Имя)\n\n";
    
    std::cin.ignore();
    
    // Ввод трёх людей с клавиатуры
    std::cout << "Ввод ПЕРВОГО человека:\n";
    Name name1 = inputName();
    int height1 = safeInputInt("Введите рост (см): ");
    Person person1(name1, height1);
    
    std::cout << "\nВвод ВТОРОГО человека:\n";
    Name name2 = inputName();
    int height2 = safeInputInt("Введите рост (см): ");
    Person person2(name2, height2);
    
    std::cout << "\nВвод ТРЕТЬЕГО человека:\n";
    Name name3 = inputName();
    int height3 = safeInputInt("Введите рост (см): ");
    Person person3(name3, height3);
    
    // Вывод результатов
    std::cout << "\n=== Результаты ===\n";
    std::cout << "1. Человек: ";
    person1.print();
    std::cout << "\n2. Человек: ";
    person2.print();
    std::cout << "\n3. Человек: ";
    person3.print();
    std::cout << "\n";
}

// ==================== ЗАДАЧА 2.3 ====================
void task23() {
    std::cout << "\n========== ЗАДАЧА 2.3 ==========\n";
    std::cout << "Человек с родителем (автоматическое наследование фамилии и отчества)\n\n";
    
    std::cin.ignore();
    
    // Ввод отца
    std::cout << "=== Ввод ОТЦА ===\n";
    std::cout << "Введите имя отца:\n";
    Name fatherName = inputName();
    int fatherHeight = safeInputInt("Введите рост отца (см): ");
    Person father(fatherName, fatherHeight);
    
    // Ввод сына
    std::cout << "\n=== Ввод СЫНА ===\n";
    std::cout << "Введите имя сына (фамилия и отчество могут быть пустыми):\n";
    Name sonName = inputName();
    int sonHeight = safeInputInt("Введите рост сына (см): ");
    Person son(sonName, sonHeight, &father);
    
    // Ввод внука
    std::cout << "\n=== Ввод ВНУКА ===\n";
    std::cout << "Введите имя внука (фамилия и отчество могут быть пустыми):\n";
    Name grandsonName = inputName();
    int grandsonHeight = safeInputInt("Введите рост внука (см): ");
    Person grandson(grandsonName, grandsonHeight, &son);
    
    // Вывод результатов
    std::cout << "\n=== Результаты ===\n";
    std::cout << "Отец: ";
    father.print();
    std::cout << "\nСын: ";
    son.print();
    std::cout << "\nВнук: ";
    grandson.print();
    std::cout << "\n\n";
    
    std::cout << "Пояснение: У сына и внука автоматически проставились ";
    std::cout << "фамилия и отчество от отца!\n";
}

// ==================== ЗАДАЧА 3.2 ====================
void task32() {
    std::cout << "\n========== ЗАДАЧА 3.2 ==========\n";
    std::cout << "Ломаная линия\n\n";
    
    std::cin.ignore();
    
    // Ввод первой ломаной
    std::cout << "=== Ввод ПЕРВОЙ ломаной ===\n";
    Polyline polyline1 = inputPolyline();
    
    // Ввод второй ломаной
    std::cout << "\n=== Ввод ВТОРОЙ ломаной ===\n";
    std::cout << "Первая и последняя точки должны совпадать с первой ломаной!\n";
    
    Polyline polyline2;
    
    // Первая точка как у первой ломаной
    if (polyline1.getPoints().size() > 0) {
        polyline2.addPoint(polyline1.getFirstPoint());
        std::cout << "Первая точка установлена как у первой ломаной: ";
        polyline1.getFirstPoint().print();
        std::cout << "\n";
    }
    
    // Ввод средних точек
    int midPoints = safeInputInt("Сколько средних точек добавить? ");
    for (int i = 0; i < midPoints; ++i) {
        std::stringstream ss;
        ss << "средняя " << (i + 1);
        Point p = inputPoint(ss.str());
        polyline2.addPoint(p);
    }
    
    // Последняя точка как у первой ломаной
    if (polyline1.getPoints().size() > 0) {
        polyline2.addPoint(polyline1.getLastPoint());
        std::cout << "Последняя точка установлена как у первой ломаной: ";
        polyline1.getLastPoint().print();
        std::cout << "\n";
    }
    
    // Вывод результатов
    std::cout << "\n=== Результаты ===\n";
    std::cout << "Первая ломаная: ";
    polyline1.print();
    std::cout << "\nДлина первой ломаной: " << polyline1.getTotalLength() << "\n";
    
    std::cout << "\nВторая ломаная: ";
    polyline2.print();
    std::cout << "\nДлина второй ломаной: " << polyline2.getTotalLength() << "\n";
    
    // Сдвиг начала первой ломаной
    std::cout << "\n=== Сдвиг начала первой ломаной ===\n";
    Point newStart = inputPoint("НОВОЕ начало");
    
    polyline1.setFirstPoint(newStart);
    polyline2.setFirstPoint(newStart);
    
    std::cout << "\nПосле сдвига:\n";
    std::cout << "Первая ломаная: ";
    polyline1.print();
    std::cout << "\nВторая ломаная: ";
    polyline2.print();
    std::cout << "\n";
}

// ==================== ЗАДАЧА 4.9 ====================
void task49() {
    std::cout << "\n========== ЗАДАЧА 4.9 ==========\n";
    std::cout << "Ломаная (создание без указания параметров или с набором точек)\n\n";
    
    std::cin.ignore();
    
    // Демонстрация создания ломаной без параметров
    std::cout << "1. Создание ломаной БЕЗ указания точек:\n";
    Polyline emptyPolyline;
    std::cout << "   Создана пустая ломаная: ";
    emptyPolyline.print();
    std::cout << "\n   Длина: " << emptyPolyline.getTotalLength() << "\n";
    
    // Демонстрация создания ломаной с указанием точек
    std::cout << "\n2. Создание ломаной С указанием точек:\n";
    Polyline customPolyline = inputPolyline();
    
    std::cout << "\n=== Результат ===\n";
    std::cout << "Ломаная: ";
    customPolyline.print();
    std::cout << "\nДлина ломаной: " << customPolyline.getTotalLength() << "\n";
}

// ==================== ЗАДАЧА 5.7 ====================
void task57() {
    std::cout << "\n========== ЗАДАЧА 5.7 ==========\n";
    std::cout << "Ломаная (добавление точек и вычисление общей длины)\n\n";
    
    std::cin.ignore();
    
    // Ввод начальной ломаной
    std::cout << "=== Ввод начальной ломаной ===\n";
    Polyline polyline = inputPolyline();
    
    // Вывод текущей длины
    std::cout << "\n=== Текущее состояние ===\n";
    std::cout << "Ломаная: ";
    polyline.print();
    std::cout << "\nТекущая длина ломаной: " << polyline.getTotalLength() << "\n";
    
    // Добавление новых точек
    std::cout << "\n=== Добавление новых точек ===\n";
    int numNewPoints = safeInputInt("Сколько новых точек добавить? ");
    std::vector<Point> newPoints;
    
    for (int i = 0; i < numNewPoints; ++i) {
        std::stringstream ss;
        ss << "новая " << (i + 1);
        Point p = inputPoint(ss.str());
        newPoints.push_back(p);
    }
    
    // Добавляем точки
    polyline.addPoints(newPoints);
    
    // Вывод результата
    std::cout << "\n=== Результат после добавления ===\n";
    std::cout << "Ломаная: ";
    polyline.print();
    std::cout << "\nНовая длина ломаной: " << polyline.getTotalLength() << "\n";
}

// ==================== ГЛАВНОЕ МЕНЮ ====================

void displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "Лабораторная работа №15\n";
    std::cout << "========================================\n";
    std::cout << "1. Задача 1.3 - Сущность Имя\n";
    std::cout << "2. Задача 2.2 - Человек с именем\n";
    std::cout << "3. Задача 2.3 - Человек с родителем\n";
    std::cout << "4. Задача 3.2 - Ломаная линия\n";
    std::cout << "5. Задача 4.9 - Ломаная (создание без/с параметрами)\n";
    std::cout << "6. Задача 5.7 - Ломаная (добавление точек и длина)\n";
    std::cout << "0. Выход\n";
    std::cout << "========================================\n";
    std::cout << "Ваш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    int choice;
    
    do {
        displayMenu();
        choice = safeInputInt("");
        
        switch (choice) {
            case 1:
                task13();
                break;
            case 2:
                task22();
                break;
            case 3:
                task23();
                break;
            case 4:
                task32();
                break;
            case 5:
                task49();
                break;
            case 6:
                task57();
                break;
            case 0:
                std::cout << "Выход из программы. До свидания!\n";
                break;
            default:
                std::cout << "Неверный выбор! Попробуйте снова.\n";
        }
        
        if (choice != 0) {
            std::cout << "\nНажмите Enter для продолжения...";
            std::cin.ignore();
            std::cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}
```
