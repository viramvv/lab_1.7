#pragma once
#include <string>

class LongLong {
private:
    long high;          // Старша частина (за умовою)
    unsigned long low;  // Молодша частина (за умовою)

public:
    // Метод ініціалізації (замість конструктора за умовою завдання)
    bool Init(long h, unsigned long l);

    // Зчитування значень полів з обов'язковою перевіркою
    long GetHigh() const { return high; }
    unsigned long GetLow() const { return low; }

    // Запис значень полів (тут ми просто присвоюємо, але можна додати логіку перевірки, якщо треба)
    void SetHigh(long h) { high = h; }
    void SetLow(unsigned long l) { low = l; }

    // Базові методи за вимогою
    void Read();
    void Display() const;
    std::string toString() const;

    // Допоміжний метод для зручної математики (конвертує 2 частини в одне 64-бітне число)
    long long ToInt64() const;
    // Відновлює об'єкт з одного 64-бітного числа
    void FromInt64(long long value);

    // --- Перевантаження арифметичних операцій для LongLong ---
    LongLong operator+(const LongLong& other) const;
    LongLong operator-(const LongLong& other) const;
    LongLong operator*(const LongLong& other) const;
    LongLong operator/(const LongLong& other) const;

    // --- Перевантаження операцій порівняння ---
    bool operator==(const LongLong& other) const;
    bool operator>(const LongLong& other) const;
    bool operator<(const LongLong& other) const;
};