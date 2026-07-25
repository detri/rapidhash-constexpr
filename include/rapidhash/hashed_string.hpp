#pragma once

#include "rapidhash.hpp"

namespace rapidhash
{
    namespace internal
    {
        template<typename Char>
        struct basic_hashed_string_storage
        {
            using value_type = Char;
            using size_type = std::size_t;
            using hash_type = std::uint64_t;

            const value_type* repr{};
            hash_type hash{};
            size_type length{};
        };
    }

    /**
     * Hashed string inspired by/stolen from EnTT
     */
    template<typename Char>
        requires rapidhash::detail::byte_like<Char>
    class basic_hashed_string : internal::basic_hashed_string_storage<Char>
    {
        using base_type = internal::basic_hashed_string_storage<Char>;

        struct const_wrapper
        {
            // Non-explicit on purpose.
            constexpr const_wrapper(
                const typename base_type::value_type* str) noexcept
                : repr{str} {}

            const typename base_type::value_type* repr;
        };

    public:
        using value_type = typename base_type::value_type;
        using size_type = typename base_type::size_type;
        using hash_type = typename base_type::hash_type;

        [[nodiscard]] static constexpr hash_type value(
            const value_type* str,
            size_type len) noexcept
        {
            return basic_hashed_string{str, len}.value();
        }

        template<size_type N>
        [[nodiscard]] static consteval hash_type value(
            const value_type (&str)[N]) noexcept
        {
            return basic_hashed_string{str}.value();
        }

        [[nodiscard]] static constexpr hash_type value(
            const_wrapper wrapper) noexcept
        {
            return basic_hashed_string{wrapper}.value();
        }

        constexpr basic_hashed_string() noexcept
            : basic_hashed_string{nullptr, 0} {}

        constexpr basic_hashed_string(
            const value_type* str,
            size_type len) noexcept
            : base_type{
                str,
                rapidhash_micro(str, len),
                len
            } {}

        template<size_type N>
        consteval basic_hashed_string(
            const value_type (&str)[N]) noexcept
            : basic_hashed_string{str, N - 1}
        {
            static_assert(N > 0);
        }

        explicit constexpr basic_hashed_string(
            const_wrapper wrapper) noexcept
            : basic_hashed_string{
                wrapper.repr,
                string_length(wrapper.repr)
            } {}

        [[nodiscard]] constexpr size_type size() const noexcept
        {
            return base_type::length;
        }

        [[nodiscard]] constexpr bool empty() const noexcept
        {
            return base_type::length == 0;
        }

        [[nodiscard]] constexpr const value_type* data() const noexcept
        {
            return base_type::repr;
        }

        [[nodiscard]] constexpr hash_type value() const noexcept
        {
            return base_type::hash;
        }

        [[nodiscard]] explicit constexpr operator
        const value_type*() const noexcept
        {
            return data();
        }

        [[nodiscard]] constexpr operator hash_type() const noexcept
        {
            return value();
        }

        [[nodiscard]] constexpr bool operator==(
            const basic_hashed_string& other) const noexcept
        {
            return value() == other.value();
        }

        [[nodiscard]] constexpr auto operator<=>(
            const basic_hashed_string& other) const noexcept
        {
            return value() <=> other.value();
        }

    private:
        [[nodiscard]] static constexpr size_type string_length(
            const value_type* str) noexcept
        {
            if (str == nullptr)
                return 0;

            size_type length{};

            while (str[length] != value_type{})
                ++length;

            return length;
        }
    };

    template<typename Char>
    basic_hashed_string(
        const Char*,
        std::size_t) -> basic_hashed_string<Char>;

    template<typename Char, std::size_t N>
    basic_hashed_string(
        const Char (&)[N]) -> basic_hashed_string<Char>;

    using hashed_string = basic_hashed_string<char>;

    inline namespace literals
    {
        [[nodiscard]] consteval hashed_string operator""_rhs(
            const char* str,
            const std::size_t len) noexcept
        {
            // Use the length supplied by the compiler. Do not scan again.
            return hashed_string{str, len};
        }

        [[nodiscard]] consteval std::uint64_t operator""_rh(
            const char* str,
            const std::size_t len) noexcept
        {
            return rapidhash_micro(str, len);
        }
    }
}
