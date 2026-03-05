#include <gtest/gtest.h>
#include "LongLong.h"
#include "Rational.h"


TEST(LongLongTest, InitializationAndGetters) {
    LongLong num;
    num.Init(10, 20);
    EXPECT_EQ(num.GetHigh(), 10);
    EXPECT_EQ(num.GetLow(), 20);
}

TEST(LongLongTest, ConvertToInt64) {
    LongLong num;
    num.FromInt64(4294967297LL); // Це число: 1 у старшій частині, 1 у молодшій (2^32 + 1)
    EXPECT_EQ(num.GetHigh(), 1);
    EXPECT_EQ(num.GetLow(), 1);
}

TEST(LongLongTest, Addition) {
    LongLong n1, n2;
    n1.FromInt64(15);
    n2.FromInt64(25);
    LongLong result = n1 + n2;
    EXPECT_EQ(result.ToInt64(), 40);
}

// ==========================================
// Тести для класу Rational
// ==========================================

TEST(RationalTest, InitializationAndAutomaticReduction) {
    LongLong num, den;
    num.FromInt64(2);
    den.FromInt64(4);
    
    Rational r;
    r.Init(num, den);
    
    // Дріб 2/4 має автоматично скоротитися до 1/2
    EXPECT_EQ(r.GetA().ToInt64(), 1);
    EXPECT_EQ(r.GetB().ToInt64(), 2);
}

TEST(RationalTest, ZeroDenominatorHandling) {
    LongLong num, den;
    num.FromInt64(5);
    den.FromInt64(0);
    
    Rational r;
    bool success = r.Init(num, den);
    
    // Ініціалізація з 0 у знаменнику має повернути false
    EXPECT_FALSE(success);
    
    // Знаменник має бути встановлений в 1 за замовчуванням
    EXPECT_EQ(r.GetB().ToInt64(), 1);
}

TEST(RationalTest, RationalAddition) {
    LongLong n1, d1, n2, d2;
    n1.FromInt64(1); d1.FromInt64(2); // Дріб 1/2
    n2.FromInt64(1); d2.FromInt64(3); // Дріб 1/3
    
    Rational r1, r2;
    r1.Init(n1, d1);
    r2.Init(n2, d2);
    
    Rational result = r1.add(r2);
    
    // 1/2 + 1/3 = 5/6
    EXPECT_EQ(result.GetA().ToInt64(), 5);
    EXPECT_EQ(result.GetB().ToInt64(), 6);
}

TEST(RationalTest, RationalMultiplication) {
    LongLong n1, d1, n2, d2;
    n1.FromInt64(2); d1.FromInt64(3); // Дріб 2/3
    n2.FromInt64(3); d2.FromInt64(4); // Дріб 3/4
    
    Rational r1, r2;
    r1.Init(n1, d1);
    r2.Init(n2, d2);
    
    Rational result = r1.mul(r2);
    
    // 2/3 * 3/4 = 6/12 -> скорочується до 1/2
    EXPECT_EQ(result.GetA().ToInt64(), 1);
    EXPECT_EQ(result.GetB().ToInt64(), 2);
}