#include <iostream>
#include <string>



#include <vector>
#include <sstream>
#include <cmath>
#include <limits>
#include <algorithm>


class Name {
private:
    std::string surname;    
    std::string firstName;  
    std::string patronymic; // Отчество

public:
    
    Name() {
        surname = "";
        firstName = "";
        patronymic = "";
    }

   
    Name(std::string s) {
        surname = s;
        firstName = "";
        patronymic = "";
    }

   
    Name(std::string s, std::string n) {
        surname = s;
        firstName = n;
        patronymic = "";
    }

   
    Name(std::string s, std::string n, std::string p) {
        surname = s;
        firstName = n;
        patronymic = p;
    }

    
    void setSurname(const std::string s) {
        surname = s;
    }

    void setFirstName(const std::string n) {
        firstName = n;
    }

    void setPatronymic(const std::string p) {
        patronymic = p;
    }

    
    const std::string getSurname () {
        return surname;
    }

    const std::string getFirstName() {
        return firstName;
    }

    const std::string getPatronymic() {
        return patronymic;
    }

    
    std::string toString() const{
        std::string result;
        
        if (surname != "") {
            result = result + surname;
        }
        
        if (firstName != "") {
            if (result != "") {
                result = result + " ";
            }
            result = result + firstName;
        }
        
        if (patronymic != "") {
            if (result != "") {
                result = result + " ";
            }
            result = result + patronymic;
        }
        
        if (result == "") {
            return "<Не указано>";
        }
        return result;
    }

    
    void print() {
        std::cout << toString() << std::endl;
    }
};

// Функция для проверки, состоит ли строка только из букв
bool isOnlyLetters(std::string str) {
    if (str == "") {
        return true;
    }
    for (int i = 0; i < str.length(); i++) {
        char c = str[i];
        if (!((c >= 'А' && c <= 'Я') || (c >= 'а' && c <= 'я') || 
              (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            return false;
        }
    }
    return true;
}

// Функция для ввода имени с клавиатуры
void inputName(Name& name) {
    std::string surname, firstName, patronymic;
    
    std::cout << "\n=== Ввод имени с клавиатуры ===\n";
    std::cout << "Введите фамилию (или оставьте пустым): ";
    std::getline(std::cin, surname);
    
    std::cout << "Введите имя (или оставьте пустым): ";
    std::getline(std::cin, firstName);
    
    std::cout << "Введите отчество (или оставьте пустым): ";
    std::getline(std::cin, patronymic);
    
    // Проверка на допустимые символы
    bool valid = true;
    if (!isOnlyLetters(surname)) {
        std::cout << "Ошибка: Фамилия содержит недопустимые символы. Поле не будет установлено.\n";
        valid = false;
    }
    if (!isOnlyLetters(firstName)) {
        std::cout << "Ошибка: Имя содержит недопустимые символы. Поле не будет установлено.\n";
        valid = false;
    }
    if (!isOnlyLetters(patronymic)) {
        std::cout << "Ошибка: Отчество содержит недопустимые символы. Поле не будет установлено.\n";
        valid = false;
    }
    
    if (valid) {
        name.setSurname(surname);
        name.setFirstName(firstName);
        name.setPatronymic(patronymic);
        std::cout << "Имя успешно установлено!\n";
    } else {
        std::cout << "Имя не было изменено из-за ошибок ввода.\n";
    }
}



class Point {
private:
    int x, y;
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    int getX() const { return x; }
    int getY() const { return y; }
    void setX(const int newX) { x = newX; }
    void setY(const int newY) { y = newY; }
    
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


class Person {
protected:
    Name name;
    int height;
    Person* father;  

public:
    
    Person(const Name& name, int height) 
        : name(name), height(height), father(nullptr) {}
    
    
    Person(const Name& name, int height, Person* father)
        : name(name), height(height), father(father) {
        
        // Если у человека нет фамилии, но есть отец с фамилией - берём фамилию отца
        if (this->name.getSurname().empty() && father != nullptr && !father->getName().getSurname().empty()) {
            this->name.setSurname(father->getName().getSurname());
        }
        
        // Если у человека нет отчества, а у отца есть имя - формируем отчество
        if (this->name.getPatronymic().empty() && father != nullptr && !father->getName().getFirstName().empty()) {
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


class Polyline {
private:
    std::vector<Point> points;
    
public:
    
    Polyline() {}
    
   
    Polyline(const std::vector<Point>& points) : points(points) {}
    
    
    void addPoint(const Point& p) {
        points.push_back(p);
    }
    
    
    void addPoints(const std::vector<Point>& newPoints) {
        for (const auto& p : newPoints) {
            points.push_back(p);
        }
    }
    
    
    double getTotalLength() const {
        if (points.size() < 2) return 0.0;
        
        double total = 0.0;
        for (size_t i = 0; i < points.size() - 1; ++i) {
            total += points[i].distanceTo(points[i + 1]);
        }
        return total;
    }
    
    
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
    
    
    Point getFirstPoint() {
        if (points.empty()) {
            Point dummy(0, 0);
            return dummy;
        }
        return points[0];
    }
    void setFirstPoint(const Point exPoint) { 
        if (points.empty()) {
            Point dummy(0, 0);
            points.push_back(dummy) ; 
            return ;
        }
        points[0] = exPoint ;
        return ;
    }
    
    
    Point getLastPoint() {
        if (points.empty()) {
            Point dummy(0, 0);
            return dummy;
        }
        return points[points.size() - 1];
    }
    
    void setLastPoint(const Point exPoint) { 
        if (points.empty()) {
            Point dummy(0, 0);
            points.push_back(dummy) ; 
            return;
        }
        points[points.size() - 1] = exPoint ;
        return ;
    }

    const std::vector<Point>& getPoints() const { return points; }
};

// ==================== ФУНКЦИЯ ДЛЯ ПРОВЕРКИ ВВОДА ЧИСЛА ====================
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


std::string TestString(std::string test) {
    std::cin>>test;
        while(!isOnlyLetters(test)) {
        // std::cin.clear();
        // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout<<"ввод неверный , повторите йоу:\n" ;
        std::cin>>test ;
        
    }

    return test ;
}



void TaskOne() { 
    std::string name , surname , par ;
    std::cout<<"введите имя:\n" ; 
    
    name = TestString(name);

    std::cout<<"введите Фамилию:\n" ; 
    
    surname = TestString(surname);

    std::cout<<"введите Отчество:\n" ; 
    
    par = TestString(par);
    
    Name name1(name) ;
    Name name2(name , surname , par);
    Name name3(name , surname) ;



    // Name name1("Клеопатра");
    // Name name2("Александр", "Пушкин", "Сергеевич");
    // Name name3("Владимир", "Маяковский");
    
    std::cout << "1. ";
    name1.print();
    std::cout << "\n2. ";
    name2.print();
    std::cout << "\n3. ";
    name3.print();
    std::cout << "\n\n";
}

void TaskTwo() { 



    std::string name , surname , par ;
    std::cout<<"введите имя:\n" ; 
    
    name = TestString(name);

    std::cout<<"введите Фамилию:\n" ; 
    
    surname = TestString(surname);

    std::cout<<"введите Отчество:\n" ; 
    
    par = TestString(par);
    
    Name name1(name) ;
    Name name2(name , surname , par);
    Name name3(name , surname) ;

    // Name name1("Клеопатра");
    // Name name2("Александр", "Пушкин", "Сергеевич");
    // Name name3("Владимир", "Маяковский");


  Person person1(name1, 152);
    Person person2(name2, 167);
    Person person3(name3, 189);
    
    std::cout << "1. ";
    person1.print();
    std::cout << "\n2. ";
    person2.print();
    std::cout << "\n3. ";
    person3.print();
    std::cout << "\n\n";
}


void TaskThree() { 
  
    Name ivanName("Иван", "Чудов");
    Person ivan(ivanName, 180);
    
    Name peterName("Пётр", "");  
    Person peter(peterName, 175, &ivan);  
    
    Name borisName("Борис", "");  
    Person boris(borisName, 170, &peter);  
    
    std::cout << "Иван (отец): ";
    ivan.print();
    std::cout << "\nПётр (сын Ивана): ";
    peter.print();
    std::cout << "\nБорис (сын Петра): ";
    boris.print();
    std::cout << "\n\n";
}


void TaskFour(){ 
  
    std::cout << "1. Создаём первую ломаную: ";
    Polyline polyline1;
    // polyline1.addPoint(Point(1, 5));
    // polyline1.addPoint(Point(2, 8));
    // polyline1.addPoint(Point(5, 3));
    // polyline1.print();
    std::cout << "\n   Длина первой ломаной: " << polyline1.getTotalLength() << std::endl;
    
    // Задача 3.2: создаём вторую ломаную (первая и последняя точка как у первой, середина {2,-5}, {4,-8})
    std::cout << "\n2. Создаём вторую ломаную: ";
    Polyline polyline2;
    polyline2.addPoint(Point(1, 5));    // первая точка как у первой
    polyline2.addPoint(Point(2, -5));
    polyline2.addPoint(Point(4, -8));
    polyline2.addPoint(Point(5, 3));    // последняя точка как у первой
    polyline2.print();
    std::cout << "\n   Длина второй ломаной: " << polyline2.getTotalLength() << std::endl;
    
    // Задача 3.2: сдвигаем начало первой ломаной (и начало второй должно сдвинуться)
    std::cout << "\n3. Сдвигаем начало первой ломаной на {3;7}...\n";
    Point newStart(3, 7);

    

    // polyline1.getFirstPoint() = newStart;
    // polyline2.getFirstPoint() = newStart;
    
    polyline1.setFirstPoint(newStart) ;
    polyline2.setFirstPoint(newStart) ;


    std::cout << "   Первая ломаная после сдвига: ";
    polyline1.print();
    std::cout << "\n   Вторая ломаная после сдвига: ";
    polyline2.print();
    std::cout << std::endl;
    
    
    std::cout << "\n4. Задача 5.7: Добавляем точки {5;15}, {8;10} к первой ломаной\n";
    polyline1.addPoints({Point(5, 15), Point(8, 10)});
    std::cout << "   Ломаная после добавления: ";
    polyline1.print();
    std::cout << "\n   Новая длина ломаной: " << polyline1.getTotalLength() << std::endl;
    
    // Демонстрация конструктора из задачи (создание ломаной с указанием точек)
    std::cout << "\n5. Демонстрация конструктора с точками (задача 4.9):\n";
    std::vector<Point> initialPoints = {Point(0, 0), Point(3, 4), Point(6, 0)};
    Polyline polyline3(initialPoints);
    std::cout << "   Ломаная из конструктора: ";
    polyline3.print();
    std::cout << "\n   Её длина: " << polyline3.getTotalLength() << std::endl;
    
    // ========== ДРУЖЕСТВЕННЫЙ ИНТЕРФЕЙС (ввод с клавиатуры) ==========
    std::cout << "\n=== ДРУЖЕСТВЕННЫЙ ИНТЕРФЕЙС (ввод с клавиатуры) ===\n";
    
    
    std::cout << "Создадим свою ломаную!\n";
    Polyline customPolyline;
    
    int numPoints = safeInputInt("Сколько точек будет в ломаной? ");
    for (int i = 0; i < numPoints; ++i) {
        std::cout << "Точка " << i + 1 << ":\n";
        int x = safeInputInt("  x = ");
        int y = safeInputInt("  y = ");
        customPolyline.addPoint(Point(x, y));
    }
    
    std::cout << "\nВаша ломаная: ";
    customPolyline.print();
    std::cout << "\nДлина вашей ломаной: " << customPolyline.getTotalLength() << std::endl;
    
    
    std::cout << "\nСоздадим человека!\n";
    std::string firstName, surname, patronymic;
    // std::cin.ignore();
    std::cout << "Введите имя: ";
    std::getline(std::cin, firstName);
    std::cout << "Введите фамилию (или Enter): ";
    std::getline(std::cin, surname);
    std::cout << "Введите отчество (или Enter): ";
    std::getline(std::cin, patronymic);
    int height = safeInputInt("Введите рост: ");
    
    Name customName(firstName, surname, patronymic);
    Person customPerson(customName, height);
    std::cout << "Создан человек: ";
    customPerson.print();
    std::cout << std::endl;
}