#include "scan.hpp"
#include <string_view>

using namespace stdx;
using namespace stdx::details;

void test_two_integers() {
    constexpr auto fmt = format_string<"{} and {}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, int, int>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_integers_with_specifier() {
    constexpr auto fmt = format_string<"{%d} and {%d}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, int, int>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_strings() {
    constexpr auto fmt = format_string<"Name: {}, Age: {}"_fs>();
    constexpr auto source = "Name: Alice, Age: 25"_fs;
    constexpr auto result = scan<fmt, source, std::string_view, int>();
    static_assert(std::get<0>(result.values()) == "Alice");
    static_assert(std::get<1>(result.values()) == 25);
}

void test_three_placeholders() {
    constexpr auto fmt = format_string<"{} + {} = {}"_fs>();
    constexpr auto source = "10 + 20 = 30"_fs;
    constexpr auto result = scan<fmt, source, int, int, int>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_mixed_int_and_string() {
    constexpr auto fmt = format_string<"Int: {%d}, String: {%s}"_fs>();
    constexpr auto source = "Int: 42, String: Hello"_fs;
    constexpr auto result = scan<fmt, source, int, std::string_view>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == "Hello");
}

void test_negative_numbers() {
    constexpr auto fmt = format_string<"{} and {}"_fs>();
    constexpr auto source = "-10 and -20"_fs;
    constexpr auto result = scan<fmt, source, int, int>();
    static_assert(std::get<0>(result.values()) == -10);
    static_assert(std::get<1>(result.values()) == -20);
}

void test_unsigned_integers() {
    constexpr auto fmt = format_string<"{%u} and {%u}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, unsigned int, unsigned int>();
    static_assert(std::get<0>(result.values()) == 42u);
    static_assert(std::get<1>(result.values()) == 73u);
}

void test_compile_time_evaluation() {
    constexpr auto fmt = format_string<"{}"_fs>();
    constexpr auto source = "100"_fs;
    constexpr auto result = scan<fmt, source, int>();
    constexpr int value = std::get<0>(result.values());
    static_assert(value == 100);
}

void test_multiple_specifiers() {
    constexpr auto fmt = format_string<"{%d} + {%u} = {%d}"_fs>();
    constexpr auto source = "10 + 20 = 30"_fs;
    constexpr auto result = scan<fmt, source, int, unsigned int, int>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20u);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_strings_with_spaces() {
    constexpr auto fmt = format_string<"Text: {%s}"_fs>();
    constexpr auto source = "Text: Hello World"_fs;
    constexpr auto result = scan<fmt, source, std::string_view>();
    static_assert(std::get<0>(result.values()) == "Hello World");
}

void test_empty_string_value() {
    constexpr auto fmt = format_string<"Value: {}"_fs>();
    constexpr auto source = "Value: "_fs;
    constexpr auto result = scan<fmt, source, std::string_view>();
    static_assert(std::get<0>(result.values()) == "");
}

void test_multiple_strings() {
    constexpr auto fmt = format_string<"{} and {} and {}"_fs>();
    constexpr auto source = "first and second and third"_fs;
    constexpr auto result = scan<fmt, source, std::string_view, std::string_view, std::string_view>();
    static_assert(std::get<0>(result.values()) == "first");
    static_assert(std::get<1>(result.values()) == "second");
    static_assert(std::get<2>(result.values()) == "third");
}

void test_mixed_placeholders() {
    constexpr auto fmt = format_string<"{} + {%d} = {}"_fs>();
    constexpr auto source = "10 + 20 = 30"_fs;
    constexpr auto result = scan<fmt, source, int, int, int>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_const_reference() {
    constexpr auto fmt = format_string<"{} and {}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, const int &, const int &>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_mixed_reference_and_value() {
    constexpr auto fmt = format_string<"{} and {}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, int, const int &>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_const_reference_string() {
    constexpr auto fmt = format_string<"Name: {}, Age: {}"_fs>();
    constexpr auto source = "Name: Alice, Age: 25"_fs;
    constexpr auto result = scan<fmt, source, const std::string_view &, const int &>();
    static_assert(std::get<0>(result.values()) == "Alice");
    static_assert(std::get<1>(result.values()) == 25);
}

void test_all_const_references() {
    constexpr auto fmt = format_string<"{} + {} = {}"_fs>();
    constexpr auto source = "10 + 20 = 30"_fs;
    constexpr auto result = scan<fmt, source, const int &, const int &, const int &>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_rvalue_reference() {
    constexpr auto fmt = format_string<"{}"_fs>();
    constexpr auto source = "100"_fs;
    constexpr auto result = scan<fmt, source, int &&>();
    static_assert(std::get<0>(result.values()) == 100);
}

void test_mixed_const_and_rvalue() {
    constexpr auto fmt = format_string<"{} and {}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, const int &, int &&>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_const_reference_unsigned() {
    constexpr auto fmt = format_string<"{%u} and {%u}"_fs>();
    constexpr auto source = "42 and 73"_fs;
    constexpr auto result = scan<fmt, source, const unsigned int &, const unsigned int &>();
    static_assert(std::get<0>(result.values()) == 42u);
    static_assert(std::get<1>(result.values()) == 73u);
}

void test_string_const_reference() {
    constexpr auto fmt = format_string<"Text: {%s}"_fs>();
    constexpr auto source = "Text: Hello World"_fs;
    constexpr auto result = scan<fmt, source, const std::string_view &>();
    static_assert(std::get<0>(result.values()) == "Hello World");
}

int main() {
    test_two_integers();
    test_integers_with_specifier();
    test_strings();
    test_three_placeholders();
    test_mixed_int_and_string();
    test_negative_numbers();
    test_unsigned_integers();
    test_compile_time_evaluation();
    test_multiple_specifiers();
    test_strings_with_spaces();
    test_empty_string_value();
    test_multiple_strings();
    test_mixed_placeholders();
    test_const_reference();
    test_mixed_reference_and_value();
    test_const_reference_string();
    test_all_const_references();
    test_rvalue_reference();
    test_mixed_const_and_rvalue();
    test_const_reference_unsigned();
    test_string_const_reference();

    return 0;
}