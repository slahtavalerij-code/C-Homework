// Завдання 2

#include <iostream>
#include <cmath>

struct Point2D
{
    double x;
    double y;
};

void printPoint(const char* label, const Point2D& p)
{
    std::cout << label << ": (" << p.x << ", " << p.y << ")\n";
}

void movePoint(Point2D& p, double dx, double dy)
{
    p.x += dx;
    p.y += dy;
}

double distanceTo(const Point2D& a, const Point2D& b)
{
    return std::sqrt(std::pow(b.x - a.x, 2) + std::pow(b.y - a.y, 2));
}

Point2D normalize(const Point2D& p)
{
    if (p.y == 0) {
        return p;
    }
    return Point2D{ p.x / p.y, p.y / p.y };
}

int main()
{
    Point2D origin { 0.0, 0.0 };
    Point2D point  { 3.0, 4.0 };

    printPoint("Оригінал", point);

    Point2D& pointRef = point;
    pointRef.x = 5.0;
    printPoint("Після зміни через посилання", point);

    Point2D* originPtr = &origin;
    originPtr->x = 1.0;
    originPtr->y = 2.0;
    printPoint("Origin через вказівник", origin);

    movePoint(point, -2.0, 1.0);
    printPoint("Після movePoint", point);

    std::cout << "Відстань від origin до point: "
              << distanceTo(origin, point) << "\n";

    Point2D normalizedPoint = normalize(point);
    printPoint("Нормалізована", normalizedPoint);
    std::cout << "Довжина після нормалізації: " << distanceTo(normalizedPoint, { 0.0, 0.0 }) << "\n";

    return 0;
}



// Відповді на питання

/*
1. Чому `originPtr->x` та `(*originPtr).x` — одне й те саме? Що краще?
   - Оператор `->` — це просто скорочений синтаксис для розіменування вказівника `(*)` та доступу до поля `.`.
   - Запис `->` кращий, бо він коротший і не потребує дужок.

2. Що станеться, якщо `originPtr` буде `nullptr`, а ми викличемо `originPtr->x`?
   - Програма аварійно завершиться (виникне помилка Segmentation fault через розіменування нульового вказівника).

3. Чому `printPoint` приймає `const Point2D&`, а `movePoint` — просто `Point2D&`?
   - `printPoint` лише виводить дані, тому `const` захищає об'єкт від випадкових змін.
   - `movePoint` має змінити (мутувати) оригінальні координати точки, тому `const` використовувати не можна.
*/
