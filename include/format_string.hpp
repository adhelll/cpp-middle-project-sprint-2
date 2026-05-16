#pragma once

#include <array>
#include <cstddef>
#include <expected>

#include "types.hpp"

namespace stdx::details {

using placeholder_position = std::pair<size_t, size_t>;

template <size_t N>
struct parse_result {
    std::array<std::optional<char>, N> spec;
    std::array<placeholder_position, N> pos;
};

template <fixed_string str>
struct parse_format_string {
    static std::optional<char> active_spec;

    static consteval std::expected<size_t, parse_error> get_number_placeholders() {
        constexpr size_t N = str.size();
        if (!N)
            return 0;
        size_t placeholder_count = 0;
        size_t pos = 0;
        const size_t size = N - 1;  // -1 для игнорирования нуль-терминатора

        while (pos < size) {
            // Пропускаем все символы до '{'
            if (str.data[pos] != '{') {
                ++pos;
                continue;
            }

            // Проверяем незакрытый плейсхолдер
            if (pos + 1 >= size) {
                return std::unexpected(parse_error{"Unclosed last placeholder"});
            }

            // Начало плейсхолдера
            ++placeholder_count;
            ++pos;

            // Проверка спецификатора формата
            if (str.data[pos] == '%') {
                ++pos;
                if (pos >= size) {
                    return std::unexpected(parse_error{"Unclosed last placeholder"});
                }

                // Проверяем допустимые спецификаторы
                const char spec = str.data[pos];
                constexpr char valid_specs[] = {'d', 'u', 'f', 's'};
                bool valid = false;

                for (const char s : valid_specs) {
                    if (spec == s) {
                        valid = true;
                        break;
                    }
                }

                if (!valid) {
                    return std::unexpected(parse_error{"Invalid specifier."});
                }
                ++pos;
            }

            // Проверяем закрывающую скобку
            if (pos >= size || str.data[pos] != '}') {
                return std::unexpected(parse_error{"\'}\' hasn't been found in appropriate place"});
            }
            ++pos;
        }

        return placeholder_count;
    }

    static consteval size_t verify_and_get() {
        constexpr auto result = get_number_placeholders();

        static_assert(result.has_value(), "Failed to initialize number_placeholders: parse error occurred.");

        return result.value();
    }

    static constexpr size_t placeholder_count = verify_and_get();

    static consteval parse_result<placeholder_count> get_placeholder_positions() {
        parse_result<placeholder_count> result;

        constexpr size_t N = str.size();
        if (!N)
            return result;
        size_t placeholder_count = 0;
        size_t pos = 0;
        const size_t size = N - 1;  // -1 для игнорирования нуль-терминатора

        while (pos < size) {
            if (str.data[pos] != '{') {
                ++pos;
                continue;
            }

            // Начало плейсхолдера
            result.pos[placeholder_count].first = pos;
            ++pos;
            if (str.data[pos] == '%') {
                ++pos;
                result.spec[placeholder_count] = str.data[pos];
                ++pos;
            }
            result.pos[placeholder_count].second = pos;
            ++placeholder_count;
            pos++;
        }

        return result;
    }

    static consteval auto parse() { return get_placeholder_positions(); }
};

template <fixed_string str>
class format_string {
public:
    static constexpr auto parse_result = parse_format_string<str>().parse();
    static constexpr auto placeholder_positions = parse_result.pos;
    static constexpr auto placeholder_spec = parse_result.spec;
    static constexpr auto number_placeholders = placeholder_positions.size();
    static constexpr fixed_string fmt = str;
};

template <fixed_string str>
constexpr auto operator""_fs() {
    return str;
}

}  // namespace stdx::details
