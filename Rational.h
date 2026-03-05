#pragma once
#include "LongLong.h"

class Rational {
private:
    LongLong a; // Чисельник (це об'єкт іншого класу!)
    LongLong b; // Знаменник (теж об'єкт іншого класу!)

    // Приватна функція скорочення дробу (викликається автоматично)
    void Reduce();

    // Допоміжна функція пошуку найбільшого спільного дільника (НСД)
    long long gcd(long long n, long long m) const;

public:
    bool Init(LongLong _a, LongLong _b);

    // Методи доступу з контролем знаменника (щоб не було ділення на нуль)
    void SetA(LongLong _a) { a = _a; }
    bool SetB(LongLong _b);

    LongLong GetA() const { return a; }
    LongLong GetB() const { return b; }

    void Read();
    void Display() const;
    std::string toString() const;

    // --- Арифметичні операції (за формулами з варіанту 14) ---
    Rational add(const Rational& other) const;
    Rational sub(const Rational& other) const;
    Rational mul(const Rational& other) const;
    Rational div(const Rational& other) const;

    // --- Порівняння ---
    bool equal(const Rational& other) const;
    bool great(const Rational& other) const;
    bool less(const Rational& other) const;
};