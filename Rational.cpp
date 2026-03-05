#include "Rational.h"
#include <iostream>

// Алгоритм Евкліда для пошуку НСД (потрібен для скорочення дробу)
long long Rational::gcd(long long n, long long m) const {
    n = std::abs(n);
    m = std::abs(m);
    while (m != 0) {
        long long temp = m;
        m = n % m;
        n = temp;
    }
    return n;
}

// Скорочення дробу
void Rational::Reduce() {
    long long num = a.ToInt64();
    long long den = b.ToInt64();

    long long common_divisor = gcd(num, den);

    if (common_divisor > 1) {
        // Ділимо чисельник і знаменник на їхній спільний дільник
        a.FromInt64(num / common_divisor);
        b.FromInt64(den / common_divisor);
    }
}

// Запис знаменника з перевіркою (найважливіший момент контролю)
bool Rational::SetB(LongLong _b) {
    if (_b.ToInt64() == 0) {
        std::cout << "Помилка: Знаменник не може бути нулем!" << std::endl;
        return false; // Не дозволяємо встановити нуль
    }
    b = _b;
    return true;
}

bool Rational::Init(LongLong _a, LongLong _b) {
    SetA(_a);
    if (!SetB(_b)) {
        // Якщо передали нуль, ставимо знаменник за замовчуванням = 1
        b.FromInt64(1);
        return false;
    }
    Reduce(); // Одразу скорочуємо
    return true;
}

void Rational::Read() {
    std::cout << "Введення чисельника:\n";
    a.Read(); // Викликаємо метод Read() об'єкта LongLong

    LongLong tempB;
    do {
        std::cout << "Введення знаменника (не 0!):\n";
        tempB.Read();
    } while (!SetB(tempB)); // Крутимо цикл, поки не введуть не нуль

    Reduce();
}

void Rational::Display() const {
    std::cout << a.toString() << " / " << b.toString();
}

// ДОДАВАННЯ: (a, b) + (c, d) = (ad + bc, bd)
Rational Rational::add(const Rational& other) const {
    Rational result;
    // ad
    LongLong ad = this->a * other.b;
    // bc
    LongLong bc = this->b * other.a;

    result.a = ad + bc;            // (ad + bc)
    result.b = this->b * other.b;  // (bd)

    result.Reduce(); // Обов'язкове скорочення!
    return result;
}

// МНОЖЕННЯ: (a, b) * (c, d) = (ac, bd)
Rational Rational::mul(const Rational& other) const {
    Rational result;
    result.a = this->a * other.a; // ac
    result.b = this->b * other.b; // bd
    result.Reduce();
    return result;
}