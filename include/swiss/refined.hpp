#pragma once

#include <concepts>
#include <optional>

namespace swiss {

/**
 * @brief A wrapper around a value that satisfies a predicate
 */
template <typename T, auto Refinement>
  requires(std::predicate<decltype((Refinement)), T const &>)
class refined final {
 public:
  using value_type = T;

 private:
  constexpr explicit refined(value_type value) noexcept(
      std::is_nothrow_move_constructible_v<value_type>)
      : value_(std::move(value)) {}

 public:
  [[nodiscard]] static constexpr auto construct(value_type value)
      -> std::optional<refined> {
    if (!std::invoke(Refinement, value)) {
      return std::nullopt;
    }
    return refined(std::move(value));
  }

 public:
  constexpr auto operator<=>(refined const &) const -> auto = default;
  constexpr auto operator==(refined const &) const -> bool  = default;

 public:
  [[nodiscard]] constexpr auto operator*() const noexcept
      -> value_type const & {
    return value_;
  }

 private:
  value_type value_;
};

}  // namespace swiss
