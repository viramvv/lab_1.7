#include "Rational.h"
#include <iostream>

int main() {
    std::cout << "--- Демонстрація класу Rational ---\n";

    Rational r1;
    r1.Read(); // Просимо користувача ввести дріб

    // Створення другого дробу програмно (через Init)
    LongLong n2, d2;
    n2.FromInt64(2); // Чисельник: 2
    d2.FromInt64(4); // Знаменник: 4

    Rational r2;
    r2.Init(n2, d2); // r2 автоматично скоротиться до 1/2 !

    std::cout << "\nПерший дріб: "; r1.Display();
    std::cout << "\nДругий дріб: "; r2.Display();

    // Перевірка арифметики
    Rational sum = r1.add(r2);
    std::cout << "\nСума: "; sum.Display();
    std::cout << std::endl;

    return 0;
}