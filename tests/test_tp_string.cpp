#include <gtest/gtest.h>
#include "tp_string.h"

TEST(TpStringTest, DefaultConstructor) {
    tp::string s;
    EXPECT_EQ(s.size(), 0);
    EXPECT_STREQ(s.c_str(), "");
}

TEST(TpStringTest, CStringConstructor) {
    tp::string s("hello");
    EXPECT_EQ(s.size(), 5);
    EXPECT_STREQ(s.c_str(), "hello");
}

TEST(TpStringTest, CopyConstructor) {
    tp::string s1("world");
    tp::string s2(s1);
    EXPECT_EQ(s2.size(), 5);
    EXPECT_STREQ(s2.c_str(), "world");
}
