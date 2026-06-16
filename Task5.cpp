// Завдання 5

#include <iostream>
#include <string>
#include <cstdint>


struct BankAccount
{
    std::string ownerName;
    uint32_t    accountNumber;
    double      balance;
};

void printAccount(const BankAccount& account)
{
    std::cout << "Рахунок #" << account.accountNumber
              << " | " << account.ownerName
              << " | Баланс: " << account.balance << " грн\n";
}

// TODO: фабрична функція – створює рахунок з балансом 0.0
// Повертає true якщо ім'я непорожнє, інакше – false
bool createAccount(const std::string& name, uint32_t number, BankAccount& out)
{
    if (name.empty())
    {
        return false;
    }
    out.ownerName = name;
    out.accountNumber = number;
    out.balance = 0.0;
    return true;
}

// TODO: поповнює рахунок на amount
// Повертає false якщо amount <= 0
bool deposit(BankAccount& account, double amount)
{
    if (amount <= 0)
    {
        return false;
    }
    account.balance += amount;
    return true;
}

// TODO: знімає кошти з рахунку
// Повертає false якщо amount <= 0 або amount > balance
bool withdraw(BankAccount& account, double amount)
{
    if (amount <= 0 || amount > account.balance)
    {
        return false;
    }
    account.balance -= amount;
    return true;
}

// TODO: шукає рахунок за номером
// Повертає вказівник на знайдений рахунок або nullptr
BankAccount* findAccount(BankAccount* accounts, int size, uint32_t number)
{
    for (int i = 0; i < size; ++i)
    {
        if (accounts[i].accountNumber == number)
        {
            return &accounts[i];
        }
    }
    return nullptr;
}

int main()
{
    const int SIZE = 3;
    BankAccount accounts[SIZE];

    // Створення через фабрику
    createAccount("Олена Коваль",   1001, accounts[0]);
    createAccount("Максим Дяченко", 1002, accounts[1]);
    createAccount("Тетяна Бондар",  1003, accounts[2]);

    // Демонстрація невдалого створення
    BankAccount invalidAccount;
    if (!createAccount("", 1004, invalidAccount))
        std::cout << "Не вдалося створити рахунок з порожнім ім'ям\n\n";

    std::cout << "=== Початкові баланси ===\n";
    for (int i = 0; i < SIZE; ++i)
        printAccount(accounts[i]);

    std::cout << "\n=== Операції ===\n";
    std::cout << "Поповнення #1001 на 5000:\n";
    deposit(accounts[0], 5000.0);
    printAccount(accounts[0]);

    std::cout << "\nЗняття з #1002 на 10000:\n";
    withdraw(accounts[1], 10000.0);

    std::cout << "\nЗняття з #1002 на 3000:\n";
    withdraw(accounts[1], 3000.0);
    printAccount(accounts[1]);

    std::cout << "\n=== Пошук через вказівник ===\n";
    BankAccount* foundAccount = findAccount(accounts, SIZE, 1003);
    if (foundAccount != nullptr)
        std::cout << "Знайдено: "; printAccount(*foundAccount);
    else
        std::cout << "Рахунок не знайдено\n";

    BankAccount* notFoundAccount = findAccount(accounts, SIZE, 9999);
    if (notFoundAccount != nullptr)
        std::cout << "Знайдено: "; printAccount(*notFoundAccount);
    else
        std::cout << "Рахунок #9999 не знайдено\n";

    return 0;
}

// Відповід на питання

/*
1. Чому `deposit` і `withdraw` повертають `bool`, а не просто змінюють баланс?
   - Щоб повідомити викликаючому коду, чи успішно пройшла операція (наприклад, `false` при від'ємній сумі або нестачі коштів).

2. У чому різниця між поверненням `BankAccount*` та `BankAccount&`? Коли `nullptr` кращий за виключення?
   - Вказівник `*` може повертати `nullptr`, якщо рахунок не знайдено, а посилання `&` зобов'язане завжди вказувати на реальний об'єкт.
   - `nullptr` кращий за виключення (exceptions), коли невдача є звичайною, очікуваною ситуацією, що економить ресурси процесора.

3. Що станеться, якщо викликати `deposit(accounts[0], -500)`?
   - Спрацює перевірка `if (amount <= 0)`, функція просто поверне `false`, а баланс рахунку взагалі не зміниться.
*/
