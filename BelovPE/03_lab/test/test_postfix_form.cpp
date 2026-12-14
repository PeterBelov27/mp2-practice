#include "postfix_form.h"
#include <gtest/gtest.h>
#include <vector>
#include <map>

TEST(ArithmeticExpression, can_create_single_operand) {
    ASSERT_NO_THROW(ArithmeticExpression("x"));
}

TEST(ArithmeticExpression, cant_create_empty_expression) {
    ASSERT_ANY_THROW(ArithmeticExpression(""));
}

TEST(ArithmeticExpression, can_create_valid_expressions) {
    const std::string good[] = {
        "x", "Y", "(x)", "((Y))", "x+y", "x - y", " x + y ",
        "x+y*z", "(x+y)*z", "x*(y+z)/w", "x-(y-z)"
    };
    for (const std::string& s : good) {
        EXPECT_NO_THROW(ArithmeticExpression e(s));
    }
}

TEST(ArithmeticExpression, throws_with_wrong_brackets) {
    const std::string bad[] = { "(x", "x)", "(x+y", "x+y)", ")x(" };
    for (const std::string& s : bad) {
        ASSERT_ANY_THROW(ArithmeticExpression e(s));
    }
}

TEST(ArithmeticExpression, throws_with_wrong_operations) {
    const std::string bad[] = { "+x", "x+", "x++y", "x*/y", "(+x)", "x+)y(" };
    for (const std::string& s : bad) {
        ASSERT_ANY_THROW(ArithmeticExpression e(s));
    }
}

TEST(ArithmeticExpression, throws_with_unknown_symbols) {
    const std::string bad[] = { "1+x", "x$", "x.y" };
    for (const std::string& s : bad) {
        ASSERT_ANY_THROW(ArithmeticExpression e(s));
    }
}

TEST(ArithmeticExpression, postfix_of_single_operand) {
    EXPECT_EQ("x", ArithmeticExpression("x").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_simple_sum) {
    EXPECT_EQ("xy+", ArithmeticExpression("x+y").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_priority) {
    EXPECT_EQ("xyz*+", ArithmeticExpression("x+y*z").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_brackets) {
    EXPECT_EQ("xy+z*", ArithmeticExpression("(x+y)*z").GetPostfix());
}

TEST(ArithmeticExpression, postfix_of_mixed) {
    EXPECT_EQ("xyz+*w/", ArithmeticExpression("x*(y+z)/w").GetPostfix());
}

TEST(ArithmeticExpression, compute_single_operand) {
    EXPECT_DOUBLE_EQ(12.0, ArithmeticExpression("x").Compute({ {'x', 12.0} }));
}

TEST(ArithmeticExpression, compute_sum) {
    EXPECT_DOUBLE_EQ(15.0, ArithmeticExpression("x+y").Compute({ {'x', 7.0}, {'y', 8.0} }));
}

TEST(ArithmeticExpression, compute_priority) {
    EXPECT_DOUBLE_EQ(17.0, ArithmeticExpression("x+y*z").Compute({ {'x', 5.0}, {'y', 4.0}, {'z', 3.0} }));
}

TEST(ArithmeticExpression, compute_brackets) {
    EXPECT_DOUBLE_EQ(21.0, ArithmeticExpression("(x+y)*z").Compute({ {'x', 4.0}, {'y', 3.0}, {'z', 3.0} }));
}

TEST(ArithmeticExpression, compute_complex) {
    ArithmeticExpression exp("(x*y+z)-(x/(f-g))-((x+y)*z)");
    std::vector<std::pair<char, double>> vars = {
        {'x', 1.0}, {'y', 2.0}, {'z', 3.0}, {'g', 4.0}, {'f', 5.0}
    };
    EXPECT_DOUBLE_EQ(-5.0, exp.Compute(vars));
}

TEST(ArithmeticExpression, cant_divide_by_zero) {
    ASSERT_ANY_THROW(ArithmeticExpression("x/y").Compute({ {'x', 10.0}, {'y', 0.0} }));
}

TEST(ArithmeticExpression, negative_values) {
    EXPECT_DOUBLE_EQ(-4.0, ArithmeticExpression("x-y").Compute({ {'x', -7.0}, {'y', -3.0} }));
}