// Завдання 3

#include <iostream>
#include <string>
#include <iomanip>

struct Employee
{
    std::string name;
    std::string department;
    double      salary;
};

void printTable(const Employee* arr, int size)
{
    std::cout << std::left << std::setw(20) << "Ім'я"
              << std::setw(15) << "Відділ"
              << std::setw(10) << "Зарплата" << "\n";
    std::cout << std::string(45, '-') << "\n";
    for (int i = 0; i < size; ++i)
    {
        std::cout << std::left << std::setw(20) << arr[i].name
                  << std::setw(15) << arr[i].department
                  << std::setw(10) << arr[i].salary << "\n";
    }
}

double averageSalary(const Employee* arr, int size)
{
    if (size <= 0) return 0.0;
    double total = 0.0;
    for (int i = 0; i < size; ++i)
    {
        total += arr[i].salary;
    }
    return total / size;
}

const Employee& findHighestPaid(const Employee* arr, int size)
{
    int highestIndex = 0;
    for (int i = 1; i < size; ++i)
    {
        if (arr[i].salary > arr[highestIndex].salary)
        {
            highestIndex = i;
        }
    }
    return arr[highestIndex];
}

int countByDepartment(const Employee* arr, int size, const std::string& department)
{
    int count = 0;
    for (int i = 0; i < size; ++i)
    {
        if (arr[i].department == department)
        {
            count++;
        }
    }
    return count;
}

int main()
{
    const int SIZE = 5;
    Employee team[SIZE] =
    {
        { "Олена Коваль",    "Розробка",  35000.0 },
        { "Максим Дяченко",  "Маркетинг", 28000.0 },
        { "Тетяна Бондар",   "Розробка",  42000.0 },
        { "Іван Петренко",   "HR",        25000.0 },
        { "Анна Шевченко",   "Маркетинг", 31000.0 },
    };

    printTable(team, SIZE);

    std::cout << "\nСередня зарплата: " << averageSalary(team, SIZE) << " грн\n";

    const Employee& topEarner = findHighestPaid(team, SIZE);
    std::cout << "Найвища зарплата: " << topEarner.name << " — " << topEarner.salary << " грн\n";

    std::cout << "Розробка: " << countByDepartment(team, SIZE, "Розробка") << " осіб\n";
    std::cout << "Маркетинг: " << countByDepartment(team, SIZE, "Маркетинг") << " осіб\n";

    return 0;
}


// Відповіді на питання


/*
1. Чому функція `findHighestPaid` повертає `const Employee&`, а не `Employee` за значенням?
   - Це економить пам'ять і час, бо замість створення повної копії великого об'єкта ми повертаємо лише пряме посилання на нього.
   - `const` гарантує, що через це посилання не можна буде випадково змінити дані робітника.

2. Що станеться, якщо у функції `printTable` параметр буде `Employee* arr` замість `const Employee* arr`?
   - Програма працюватиме, але зникне захист від випадкової зміни даних усередині функції виводу.
   - Зникне можливість передавати в цю функцію масиви, які спочатку були оголошені як `const`.

3. Як зміниться код, якщо кількість співробітників змінюватиметься під час виконання програми?
   - Замість звичайного статичного масиву `Employee team[SIZE]` доведеться використовувати динамічний контейнер `std::vector<Employee>`.
   - У функціях більше не потрібно буде окремо передавати розмір `int size`, бо вектор сам знає свій розмір через метод `.size()`.
*/