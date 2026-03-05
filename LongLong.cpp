#include "LongLong.h"
#include <iostream>

// Ініціалізація з перевіркою (у цьому випадку будь-які числа є валідними)
bool LongLong::Init(long h, unsigned long l) {
    high = h;
    low = l;
    return true;
}

// Введення з клавіатури
void LongLong::Read() {
    std::cout << " Введіть старшу частину (long): ";
    std::cin >> high;
    std::cout << " Введіть молодшу частину (unsigned long): ";
    std::cin >> low;
}

// Виведення на екран
void LongLong::Display() const {
    std::cout << "LongLong(" << high << ", " << low << ")";
}

// Перетворення у рядок
std::string LongLong::toString() const {
    return std::to_string(ToInt64());
}

// Конвертація у стандартний 64-бітний тип для полегшення арифметики
long long LongLong::ToInt64() const {
    // Зсуваємо старшу частину на 32 біти вліво і додаємо молодшу
    return (static_cast<long long>(high) << 32) | low;
}

// Зворотна конвертація
void LongLong::FromInt64(long long value) {
    high = static_cast<long>(value >> 32);           // Забираємо верхні 32 біти
    low = static_cast<unsigned long>(value & 0xFFFFFFFF); // Забираємо нижні 32 біти
}

// --- Приклад реалізації однієї арифметичної операції (додавання) ---
LongLong LongLong::operator+(const LongLong& other) const {
    LongLong result;
    // Додаємо як звичайні 64-бітні числа і пакуємо назад
    result.FromInt64(this->ToInt64() + other.ToInt64());
    return result;
}

// Перемноження (використовується в Rational)
LongLong LongLong::operator*(const LongLong& other) const {
    LongLong result;
    result.FromInt64(this->ToInt64() * other.ToInt64());
    return result;
}

// Порівняння
bool LongLong::operator==(const LongLong& other) const {
    return this->ToInt64() == other.ToInt64();
}

// (Решту операторів -, /, >, < реалізовують аналогічно через ToInt64)