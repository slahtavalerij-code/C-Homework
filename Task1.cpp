// Завдання 1

#include <iostream>
#include <string>

struct Student
{
    std::string name;
    int         age;
    double      gpa;
};

int main()
{
    // Спосіб 1: присвоєння після оголошення
    Student studentOlena;
    studentOlena.name = "Олена Коваль";
    studentOlena.age  = 20;
    studentOlena.gpa  = 3.9;

    // Спосіб 2: агрегатна ініціалізація
    Student studentMaksym = { "Максим Дяченко", 22, 3.4 };

    // Спосіб 3: C++11 — фігурні дужки без =
    Student studentTetyana { "Тетяна Бондар", 21, 3.7 };

    // Спосіб 4: значення за замовчуванням у полях
    // (потрібно змінити оголошення структури нижче)
    Student studentIvan { "Іван Петренко" }; // age та gpa — за замовчуванням

    // Спосіб 5: designated initializers (C++20)
    Student studentAnna {
        .name = "Анна Шевченко",
        .gpa  = 3.5,
        // .age не вказано → отримає 0
    };

    std::cout << "=== Усі студенти ===\n";
    std::cout << studentOlena.name << " | " << studentOlena.age << " р. | GPA: " << studentOlena.gpa << "\n";
    std::cout << studentMaksym.name << " | " << studentMaksym.age << " р. | GPA: " << studentMaksym.gpa << "\n";
    std::cout << studentTetyana.name << " | " << studentTetyana.age << " р. | GPA: " << studentTetyana.gpa << "\n";
    std::cout << studentIvan.name << " | " << studentIvan.age << " р. | GPA: " << studentIvan.gpa << "\n";
    std::cout << studentAnna.name << " | " << studentAnna.age << " р. | GPA: " << studentAnna.gpa << "\n";

    // Демонстрація незалежності екземплярів
    studentOlena.name = "Змінений";
    std::cout << "\nПісля зміни studentOlena.name:\n";
    std::cout << "studentOlena: " << studentOlena.name << "\n";
    std::cout << "studentMaksym: " << studentMaksym.name << " (не змінився!)\n";

    return 0;
}

// Результат програми буде такий

/*
=== Усі студенти ===
Олена Коваль | 20 р. | GPA: 3.9
Максим Дяченко | 22 р. | GPA: 3.4
Тетяна Бондар | 21 р. | GPA: 3.7
Іван Петренко | 0 р. | GPA: 0
Анна Шевченко | 0 р. | GPA: 3.5

Після зміни studentOlena.name:
studentOlena: Змінений
studentMaksym: Максим Дяченко (не змінився!)
*/


// Відповіді на питання

/*
1. Чому оголошення `Student studentOlena;` без ініціалізації залишає числові поля у невизначеному стані? Що може містити `studentOlena.gpa` до присвоєння?
   - C++ не очищує пам'ять на стеку автоматично задля швидкодії.
   - Поле 'gpa' містить "сміття" — випадкові дані, що залишилися в цій комірці від інших програм.

2. У designated initializer `studentAnna` поле `age` не вказано. Чому воно дорівнює `0`, а не якомусь випадковому числу?
   - За стандартом C++, якщо використовувати ініціалізацію списком чи designated initializers {},
     усі явно не вказані поля автоматично обнуляються (value-initialization).

3. Який із п'яти способів ініціалізації є найбезпечнішим і чому?
   - Ініціалізація списком у фігурних дужках {}.
   - Вона гарантовано захищає від "сміття" в пам'яті та забороняє випадкову втрату даних при перетворенні типів.
*/
