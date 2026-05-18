#include "scan.hpp"
#include <string_view>
#include <tuple>
#include <type_traits>

using namespace stdx;
using namespace stdx::details;

void test_two_integers() {
    constexpr auto result = scan<"{} and {}"_fs, "42 and 73", int, int>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_integers_with_specifier() {
    constexpr auto result = scan<"{%d} and {%d}"_fs, "42 and 73", int, int>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == 73);
}

void test_strings() {
    constexpr auto result = scan<"Name: {}, Age: {}"_fs, "Name: Alice, Age: 25", std::string_view, int>();
    static_assert(std::get<0>(result.values()) == "Alice");
    static_assert(std::get<1>(result.values()) == 25);
}

void test_three_placeholders() {
    constexpr auto result = scan<"{} + {} = {}"_fs, "10 + 20 = 30", int, int, int>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_mixed_int_and_string() {
    constexpr auto result = scan<"Int: {%d}, String: {%s}"_fs, "Int: 42, String: Hello", int, std::string_view>();
    static_assert(std::get<0>(result.values()) == 42);
    static_assert(std::get<1>(result.values()) == "Hello");
}

void test_negative_numbers() {
    constexpr auto result = scan<"{} and {}"_fs, "-10 and -20", int, int>();
    static_assert(std::get<0>(result.values()) == -10);
    static_assert(std::get<1>(result.values()) == -20);
}

void test_unsigned_integers() {
    constexpr auto result = scan<"{%u} and {%u}"_fs, "42 and 73", unsigned int, unsigned int>();
    static_assert(std::get<0>(result.values()) == 42u);
    static_assert(std::get<1>(result.values()) == 73u);
}

void test_compile_time_evaluation() {
    constexpr auto result = scan<"{}"_fs, "100", int>();
    constexpr int value = std::get<0>(result.values());
    static_assert(value == 100);
}

void test_large_numbers() {
    constexpr auto result = scan<"{}"_fs, "2147483647", int>();
    static_assert(std::get<0>(result.values()) == 2147483647);
}

void test_multiple_specifiers() {
    constexpr auto result = scan<"{%d} + {%u} = {%d}"_fs, "10 + 20 = 30", int, unsigned int, int>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20u);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_strings_with_spaces() {
    constexpr auto result = scan<"Text: {%s}"_fs, "Text: Hello World", std::string_view>();
    static_assert(std::get<0>(result.values()) == "Hello World");
}

void test_empty_string_value() {
    constexpr auto result = scan<"Value: {}"_fs, "Value: ", std::string_view>();
    static_assert(std::get<0>(result.values()) == "");
}

void test_multiple_strings() {
    constexpr auto result = scan<"{} and {} and {}"_fs, "first and second and third", std::string_view,
                                 std::string_view, std::string_view>();
    static_assert(std::get<0>(result.values()) == "first");
    static_assert(std::get<1>(result.values()) == "second");
    static_assert(std::get<2>(result.values()) == "third");
}

void test_mixed_placeholders() {
    constexpr auto result = scan<"{} + {%d} = {}"_fs, "10 + 20 = 30", int, int, int>();
    static_assert(std::get<0>(result.values()) == 10);
    static_assert(std::get<1>(result.values()) == 20);
    static_assert(std::get<2>(result.values()) == 30);
}

void test_const_int() {
    constexpr auto result = scan<"{}"_fs, "42", const int>();

    static_assert(std::is_same_v<std::tuple_element_t<0, std::remove_cvref_t<decltype(result.values())>>, const int>);

    static_assert(std::get<0>(result.values()) == 42);
}

void test_const_str() {
    constexpr auto result = scan<"Value: {}"_fs, "Value: ", const std::string_view>();

    static_assert(std::is_same_v<std::tuple_element_t<0, std::remove_cvref_t<decltype(result.values())>>,
                                 const std::string_view>);

    static_assert(std::get<0>(result.values()) == "");
}

// void test_const_reference() {
//     constexpr auto result = scan<"{} and {}"_fs, "42 and 73", const int &, const int &>();
//     static_assert(std::get<0>(result.values()) == 42);
//     static_assert(std::get<1>(result.values()) == 73);
// }

// void test_mixed_reference_and_value() {
//     constexpr auto result = scan<"{} and {}"_fs, "42 and 73", int, const int &>();
//     static_assert(std::get<0>(result.values()) == 42);
//     static_assert(std::get<1>(result.values()) == 73);
// }

// void test_const_reference_string() {
//     constexpr auto result =
//         scan<"Name: {}, Age: {}"_fs, "Name: Alice, Age: 25", const std::string_view &, const int &>();
//     static_assert(std::get<0>(result.values()) == "Alice");
//     static_assert(std::get<1>(result.values()) == 25);
// }

// void test_all_const_references() {
//     constexpr auto result = scan<"{} + {} = {}"_fs, "10 + 20 = 30", const int &, const int &, const int &>();
//     static_assert(std::get<0>(result.values()) == 10);
//     static_assert(std::get<1>(result.values()) == 20);
//     static_assert(std::get<2>(result.values()) == 30);
// }

// void test_rvalue_reference() {
//     constexpr auto result = scan<"{}"_fs, "100", int &&>();
//     static_assert(std::get<0>(result.values()) == 100);
// }

// void test_mixed_const_and_rvalue() {
//     constexpr auto result = scan<"{} and {}"_fs, "42 and 73", const int &, int &&>();
//     static_assert(std::get<0>(result.values()) == 42);
//     static_assert(std::get<1>(result.values()) == 73);
// }

// void test_const_reference_unsigned() {
//     constexpr auto result = scan<"{%u} and {%u}"_fs, "42 and 73", const unsigned int &, const unsigned int &>();
//     static_assert(std::get<0>(result.values()) == 42u);
//     static_assert(std::get<1>(result.values()) == 73u);
// }

// void test_string_const_reference() {
//     constexpr auto result = scan<"Text: {%s}"_fs, "Text: Hello World", const std::string_view &>();
//     static_assert(std::get<0>(result.values()) == "Hello World");
// }

int main() {
    test_two_integers();
    test_integers_with_specifier();
    test_strings();
    test_three_placeholders();
    test_mixed_int_and_string();
    test_negative_numbers();
    test_unsigned_integers();
    test_compile_time_evaluation();
    test_large_numbers();
    test_multiple_specifiers();
    test_strings_with_spaces();
    test_empty_string_value();
    test_multiple_strings();
    test_mixed_placeholders();
    test_const_int();
    test_const_str();

    // test_rvalue_reference();
    // test_mixed_const_and_rvalue();
    // test_const_reference_unsigned();
    // test_string_const_reference();
    // test_all_const_references();
    // test_const_reference();
    // test_mixed_reference_and_value();
    // test_const_reference_string();

    return 0;
}