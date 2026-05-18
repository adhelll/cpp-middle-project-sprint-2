#pragma once

#include <charconv>
#include <concepts>
#include <cstddef>
#include <system_error>
#include <type_traits>

#include "format_string.hpp"
#include "types.hpp"

namespace stdx::details {

// Шаблонная функция, возвращающая пару позиций в строке с исходными данными, соотвествующих I-ому плейсхолдеру
template <int I, format_string fmt, fixed_string source>
consteval auto get_current_source_for_parsing() {
    static_assert(I >= 0 && I < fmt.number_placeholders, "Invalid placeholder index");

    constexpr auto fmt_sv = fmt.fmt.to_sv();
    constexpr auto src_sv = source.to_sv();
    constexpr auto &positions = fmt.placeholder_positions;

    // Получаем границы текущего плейсхолдера в формате
    constexpr auto pos_i = positions[I];
    constexpr size_t fmt_start = pos_i.first, fmt_end = pos_i.second;

    // Находим начало в исходной строке
    constexpr auto src_start = [&] {
        if constexpr (I == 0) {
            return fmt_start;
        } else {
            // Находим конец предыдущего плейсхолдера в исходной строке
            constexpr auto prev_bounds = get_current_source_for_parsing<I - 1, fmt, source>();
            const auto prev_end = prev_bounds.second;

            // Получаем разделитель между текущим и предыдущим плейсхолдерами
            constexpr auto prev_fmt_end = positions[I - 1].second;
            constexpr auto sep = fmt_sv.substr(prev_fmt_end + 1, fmt_start - (prev_fmt_end + 1));

            // Ищем разделитель после предыдущего значения
            auto pos = src_sv.find(sep, prev_end);
            return pos != std::string_view::npos ? pos + sep.size() : src_sv.size();
        }
    }();

    // Находим конец в исходной строке
    constexpr auto src_end = [&] {
        // Получаем разделитель после текущего плейсхолдера
        if constexpr (fmt_end == (fmt_sv.size() - 1)) {
            return src_sv.size();
        }
        constexpr auto sep =
            fmt_sv.substr(fmt_end + 1, (I < fmt.number_placeholders - 1) ? positions[I + 1].first - (fmt_end + 1)
                                                                         : fmt_sv.size() - (fmt_end + 1));
        // Ищем разделитель после текущего значения
        constexpr auto pos = src_sv.find(sep, src_start);
        return pos != std::string_view::npos ? pos : src_sv.size();
    }();
    return std::pair{src_start, src_end};
}

template <typename T>
concept signed_type = std::signed_integral<std::remove_const_t<T>>;

template <typename T>
concept unsigned_type = std::unsigned_integral<std::remove_const_t<T>>;

template <typename T>
concept numeric_type = signed_type<T> || unsigned_type<T>;

template <fixed_string str, numeric_type T>
consteval std::expected<T, parse_error> parse_value() {
    constexpr auto value = [] -> std::expected<T, parse_error> {
        std::remove_cvref_t<T> res{};

        if (std::from_chars(str.data, str.data + str.size(), res).ec != std::errc{}) {
            return std::unexpected(parse_error{"Failed to parse numeric"});
        }

        return res;
    }();

    return value;
}

template <typename T>
concept string_type = std::is_same_v<std::remove_const_t<T>, std::string_view>;

template <fixed_string str, string_type T>
consteval std::expected<T, parse_error> parse_value() {
    return T{str.data, str.size()};
}

template <fixed_string str, typename T>
consteval std::expected<T, parse_error> parse_value() {
    return std::unexpected(parse_error{"Type not supported"});
}

template <char Spec, typename T>
struct spec_type_checker;

template <typename T>
struct spec_type_checker<'d', T> {
    static constexpr bool value = signed_type<T>;
};

template <typename T>
struct spec_type_checker<'u', T> {
    static constexpr bool value = unsigned_type<T>;
};

template <typename T>
struct spec_type_checker<'s', T> {
    static constexpr bool value = string_type<T>;
};

template <char Spec, typename T>
inline constexpr bool spec_type_checker_v = spec_type_checker<Spec, T>::value;

template <int I, format_string fmt, fixed_string source, typename T>
consteval T parse_input() {
    constexpr auto sub_str_pos = get_current_source_for_parsing<I, fmt, source>();
    constexpr auto sub_str_size = sub_str_pos.second - sub_str_pos.first;
    constexpr auto spec = fmt.placeholder_spec[I];

    if constexpr (spec.has_value()) {
        static_assert(spec_type_checker_v<spec.value(), T>, "Type doesn't match format specifier");
    }

    constexpr auto sub_str =
        fixed_string<sub_str_size>(source.data + sub_str_pos.first, source.data + sub_str_pos.second);

    constexpr auto res = parse_value<sub_str, T>();

    if constexpr (!res.has_value()) {
        constexpr auto err = res.error();
        static_assert(false, err.to_sv());
    }

    return res.value();
}

}  // namespace stdx::details
