#pragma once

#include "algorithm"
#include "tuple"
#include <algorithm>
#include <cstddef>
#include <iterator>

namespace stdx::details {

inline constexpr size_t MAX_ERROR_SIZE = 100;

template <size_t N>
struct fixed_string {

    constexpr fixed_string(const char (&str)[N]) { std::copy_n(str, N, data); }

    template <size_t M>
        requires(M <= N)
    constexpr fixed_string(const char (&str)[M]) {
        std::copy_n(str, M, data);
    }

    template <std::contiguous_iterator It>
    constexpr fixed_string(It begin, It end) {
        auto dist = std::distance(begin, end);

        if (dist > N) {
            throw std::out_of_range("String it too long");
        }

        std::copy_n(begin, dist, data);
    }

    constexpr auto to_sv() const { return std::string_view(data, size() - 1); };
    constexpr auto size() const noexcept { return N; }

    char data[N] = {};
};

struct parse_error : public fixed_string<MAX_ERROR_SIZE> {};

template <typename... Ts>
struct scan_result {
public:
    template <typename... Us>
    constexpr explicit scan_result(Us &&...args) : result_(std::forward<Us>(args)...) {}

    constexpr auto &values() noexcept { return result_; }

    constexpr const auto &values() const noexcept { return result_; }

private:
    std::tuple<Ts...> result_;
};

}  // namespace stdx::details
