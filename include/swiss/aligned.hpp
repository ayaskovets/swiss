#pragma once

#include <concepts>
#include <cstddef>
#include <type_traits>

namespace swiss {

/**
 * @brief Wrapped value with fixed alignment with optional-like access
 */
template <typename T, std::size_t Alignment>
  requires(Alignment >= alignof(T))
class alignas(Alignment) aligned {
 public:
  using value_type      = T;
  using reference       = T &;
  using const_reference = T const &;
  using pointer         = T *;
  using const_pointer   = T const *;

 public:
  template <typename... Args>
  explicit constexpr aligned(Args &&... args) noexcept(
      std::is_nothrow_constructible_v<value_type, Args...>)
    requires(std::constructible_from<value_type, Args...>)
      : value_(std::forward<Args>(args)...) {}

 public:
  constexpr auto operator<=>(aligned const & that) const -> auto = default;
  constexpr auto operator==(aligned const & that) const -> bool  = default;

 public:
  constexpr auto operator*() noexcept -> reference { return value_; }
  constexpr auto operator*() const noexcept -> const_reference {
    return value_;
  }

  constexpr auto operator->() noexcept -> pointer { return &value_; };
  constexpr auto operator->() const noexcept -> const_pointer {
    return &value_;
  }

 private:
  alignas(Alignment) value_type value_;
};

}  // namespace swiss
