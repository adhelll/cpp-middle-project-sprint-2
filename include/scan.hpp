#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

#include "format_string.hpp"
#include "parse.hpp"
#include "types.hpp"

namespace stdx {

template <details::format_string fmt, details::fixed_string source, typename... Ts, size_t... Is>
consteval auto scan_impl(std::index_sequence<Is...>) {
    return stdx::details::scan_result<std::remove_cvref_t<Ts>...>(stdx::details::parse_input<Is, fmt, source, Ts>()...);
}

template <details::format_string fmt, details::fixed_string source, typename... Ts>
consteval auto scan() {
    constexpr auto count = fmt.number_placeholders;
    static_assert(sizeof...(Ts) == count, "Number of types doesn't match number of placeholders");

    return scan_impl<fmt, source, Ts...>(std::index_sequence_for<Ts...>{});
}

}  // namespace stdx