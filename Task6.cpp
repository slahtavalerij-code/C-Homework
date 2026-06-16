// Завдання 6

#include <iostream>
#include <string>
#include <cstdint>

struct Color
{
    std::string name;
    uint8_t     r;
    uint8_t     g;
    uint8_t     b;
};

void printColor(const Color& color)
{
    std::cout << color.name << " - RGB("
              << (int)color.r << ", "
              << (int)color.g << ", "
              << (int)color.b << ")\n";
}

// TODO: фабрична функція з валідацією
// Перевірки: ім'я непорожнє, r/g/b в діапазоні [0, 255] (але uint8_t завжди там)
// Повертає false + виводить повідомлення про помилку, якщо щось не так
bool createColor(const std::string& name,
                 uint8_t r, uint8_t g, uint8_t b,
                 Color& out)
{
    if (name.empty())
    {
        std::cout << "Помилка: ім'я кольору порожнє!\n";
        return false;
    }

    out.name = name;
    out.r = r;
    out.g = g;
    out.b = b;
    return true;
}

// TODO: трансформація – затемнення кольору
// Повертає НОВУ структуру зі зменшеними значеннями каналів
// Якщо канал < amount – ставимо 0
// Назва кольору: оригінал + " (затемнений)"
Color darken(const Color& color, uint8_t amount)
{
    Color result;
    result.name = color.name + " (затемнений)";

    result.r = (color.r < amount) ? 0 : (color.r - amount);
    result.g = (color.g < amount) ? 0 : (color.g - amount);
    result.b = (color.b < amount) ? 0 : (color.b - amount);

    return result;
}

// TODO: трансформація – освітлення кольору
// Повертає НОВУ структуру зі збільшеними значеннями каналів
// Якщо канал + amount > 255 – ставимо 255
Color lighten(const Color& color, uint8_t amount)
{
    Color result;
    result.name = color.name + " (освітлений)";

    result.r = (color.r + amount > 255) ? 255 : (color.r + amount);
    result.g = (color.g + amount > 255) ? 255 : (color.g + amount);
    result.b = (color.b + amount > 255) ? 255 : (color.b + amount);

    return result;
}

int main()
{
    Color redColor, greenColor;

    std::cout << "=== Створення кольорів ===\n";
    if (createColor("Червоний", 255, 0, 0, redColor))
        printColor(redColor);

    if (createColor("Зелений", 0, 200, 50, greenColor))
        printColor(greenColor);

    std::cout << "\n=== Спроба створити некоректний колір ===\n";
    Color invalidColor;
    if (!createColor("", 100, 100, 100, invalidColor))
        std::cout << "Колір не створено (очікувана помилка)\n";

    std::cout << "\n=== Трансформація ===\n";
    Color darkRedColor = darken(redColor, 100);
    printColor(darkRedColor);

    Color lightGreenColor = lighten(greenColor, 100);
    printColor(lightGreenColor);

    return 0;
}

// Відповід на питання

/*
1. Чому фабрична функція повертає `bool`, а не `Color`? Яка альтернатива?
   - Повернення `bool` сигналізує про успіх або помилку валідації (наприклад, порожнє ім'я).
   - Альтернатива: повертати `std::optional<Color>`, або викидати виключення (exceptions) у разі помилки.

2. Функція `darken` повертає нову `Color`, а не змінює оригінал. Чому це правильний підхід для трансформації?
   - Це забезпечує незмінність (immutability) даних, що запобігає випадковому псуванню оригінального кольору.
   - Дозволяє створювати нові кольори на основі наявних і легко комбінувати трансформації (наприклад, ланцюжком).
*/
