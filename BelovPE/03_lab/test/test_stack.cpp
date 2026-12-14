#include "stack.h"
#include <gtest/gtest.h>

TEST(Stack, can_create_stack_with_positive_length) {
    ASSERT_NO_THROW(Stack<int>(5));
}

TEST(Stack, cant_create_stack_with_zero_length) {
    ASSERT_ANY_THROW(Stack<int>(0));
}

TEST(Stack, cant_create_stack_with_negative_length) {
    ASSERT_ANY_THROW(Stack<int>(-3));
}

TEST(Stack, can_push_element) {
    Stack<int> s(5);
    ASSERT_NO_THROW(s.push(42));
}

TEST(Stack, stack_is_not_empty_after_push) {
    Stack<int> s(5);
    s.push(10);
    EXPECT_FALSE(s.is_empty());
}

TEST(Stack, top_returns_last_pushed_element) {
    Stack<int> s(5);
    s.push(7);
    s.push(14);
    EXPECT_EQ(14, s.top());
}

TEST(Stack, can_pop_element) {
    Stack<int> s(5);
    s.push(100);
    ASSERT_NO_THROW(s.pop());
}

TEST(Stack, elements_are_popped_in_reverse_order) {
    Stack<int> s(5);
    s.push(10); s.push(20); s.push(30);
    EXPECT_EQ(30, s.top());
    s.pop();
    EXPECT_EQ(20, s.top());
    s.pop();
    EXPECT_EQ(10, s.top());
}

TEST(Stack, stack_is_empty_after_popping_all) {
    Stack<int> s(5);
    s.push(1); s.push(2);
    s.pop(); s.pop();
    EXPECT_TRUE(s.is_empty());
}

TEST(Stack, cant_pop_from_empty_stack) {
    Stack<int> s(5);
    ASSERT_ANY_THROW(s.pop());
}

TEST(Stack, cant_get_top_of_empty_stack) {
    Stack<int> s(5);
    ASSERT_ANY_THROW(s.top());
}

TEST(Stack, stack_is_full_when_filled) {
    Stack<int> s(3);
    s.push(1); s.push(2); s.push(3);
    EXPECT_TRUE(s.is_full());
}

TEST(Stack, cant_push_to_full_stack) {
    Stack<int> s(2);
    s.push(1); s.push(2);
    ASSERT_ANY_THROW(s.push(3));
}

TEST(Stack, can_push_after_pop_from_full) {
    Stack<int> s(2);
    s.push(1); s.push(2);
    s.pop();
    ASSERT_NO_THROW(s.push(99));
}

TEST(Stack, can_create_copied_stack) {
    Stack<int> s(5);
    ASSERT_NO_THROW(Stack<int> c(s));
}

TEST(Stack, copied_stack_is_equal_to_original) {
    Stack<int> s(5);
    s.push(11); s.push(22);
    Stack<int> c(s);
    ASSERT_EQ(s, c);
}

TEST(Stack, copied_stack_has_its_own_memory) {
    Stack<int> s(5);
    s.push(1); s.push(2);
    Stack<int> c(s);
    s.pop();
    s.push(50);
    ASSERT_NE(s, c);
}

TEST(Stack, can_assign_stack_of_different_size) {
    Stack<int> a(2), b(5);
    b.push(100);
    a = b;
    ASSERT_EQ(a, b);
}

TEST(Stack, can_assign_stack_to_itself) {
    Stack<int> s(5);
    s.push(77);
    ASSERT_NO_THROW(s = s);
}

TEST(Stack, equal_stacks_are_equal) {
    Stack<int> a(4), b(4);
    a.push(5); a.push(10);
    b.push(5); b.push(10);
    EXPECT_EQ(a, b);
}

TEST(Stack, stacks_with_different_content_are_unequal) {
    Stack<int> a(4), b(4);
    a.push(1); a.push(2);
    b.push(1); b.push(99);
    EXPECT_NE(a, b);
}