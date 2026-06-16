// Завдання 4

#include <iostream>
#include <string>

struct Student
{
    std::string name;
    int         age;
    double      gpa;
};

void celebrateBirthday(Student student)
{
    student.age += 1;
    std::cout << "Вітаємо " << student.name
              << " з " << student.age << "-річчям!\n";
}

void printStudent(const Student& student)
{
    std::cout << "Ім'я: " << student.name
              << ", Вік: " << student.age
              << ", GPA: " << student.gpa << "\n";
}

double scholarshipAmount(const Student& student)
{
    if (student.gpa >= 3.5)
    {
        return student.gpa * 1000.0;
    }
    return student.gpa * 500.0;
}

bool hasHigherGpa(const Student& a, const Student& b)
{
    return a.gpa > b.gpa;
}

int main()
{
    Student student1 = { "Олена Коваль", 20, 3.9 };
    Student student2 = { "Максим Дяченко", 21, 3.4 };

    celebrateBirthday(student1);
    std::cout << "Вік у main(): " << student1.age << "\n\n";

    printStudent(student1);
    printStudent(student2);

    std::cout << "\nСтипендія " << student1.name << ": " << scholarshipAmount(student1) << "\n";
    std::cout << "Стипендія " << student2.name << ": " << scholarshipAmount(student2) << "\n";

    if (hasHigherGpa(student1, student2))
    {
        std::cout << "\n" << student1.name << " має вищий GPA ніж " << student2.name << "\n";
    }

    return 0;
}
int main()
{
    Student studentOlena { "Олена Коваль", 20, 3.9 };
    Student studentMaksym { "Максим Дяченко", 22, 3.4 };

    std::cout << "=== Демонстрація передачі за значенням ===\n";
    std::cout << "До: "; printStudent(studentOlena);
    celebrateBirthday(studentOlena);
    std::cout << "Після у main(): "; printStudent(studentOlena);
    std::cout << "(вік не змінився — змінювалась копія)\n\n";

    std::cout << "=== Стипендія ===\n";
    std::cout << studentOlena.name << " отримає " << scholarshipAmount(studentOlena) << " грн\n";
    std::cout << studentMaksym.name << " отримає " << scholarshipAmount(studentMaksym) << " грн\n";

    std::cout << "\n=== Порівняння ===\n";
    if (hasHigherGpa(studentOlena, studentMaksym))
        std::cout << studentOlena.name << " має більший GPA\n";
    else
        std::cout << studentMaksym.name << " має більший GPA\n";

    return 0;
}


// Відповіді на питанння

/*
1. Скільки копій `Student` створюється при виклику `celebrateBirthday`? Чи можна це перевірити?
   - Створюється 1 копія (тому параметр передається вже за значенням).
   - Перевірити можна, порівнявши адреси пам'яті `&student` всередині функції та в `main()` — вони будуть різними.

2. Чому `printStudent` приймає `const Student&`, а не просто `Student`? Яка економія для `std::string`?
   - Щоб уникнути зайвого копіювання об'єкта та захистити його від змін.
   - Велика економія пам'яті: замість виділення пам'яті в купі (heap) для копіювання тексту з `std::string`, передається лише готова адреса рядка.

3. У якому випадку передача за значенням буде ефективнішою за `const&`?
   - Для маленьких примітивних типів (наприклад, `int`, `char`, `bool`), які поміщаються в регістри процесора.
   - Коли всередині функції копія об'єкта все одно обов'язково потрібна для модифікації чи переміщення (`std::move`).
*/
