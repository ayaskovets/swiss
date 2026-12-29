#pragma once

#include <array>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace swiss {

/**
 * @brief Pimpl without dynamic allocations. Implementation is stored in a
 * buffer allocated on the stack
 * @note Uses pointer-like syntax for access to the implementation
 * @note Size and alignment must be manually set for the specific instance
 */
template <typename T, std::size_t Size, std::size_t Alignment>
class static_pimpl {
 public:
  using value_type      = T;
  using reference       = T &;
  using const_reference = T const &;
  using pointer         = T *;
  using const_pointer   = T const *;

 public:
  template <typename... Args>
  explicit constexpr static_pimpl(Args &&... args) noexcept(
      std::is_nothrow_constructible_v<value_type, Args...>)
    requires(std::constructible_from<value_type, Args...>)
  {
    std::construct_at(storage(), std::forward<Args>(args)...);
  }

  constexpr static_pimpl(static_pimpl const & that) noexcept(
      std::is_nothrow_copy_constructible_v<value_type>) {
    std::construct_at(storage(), that.operator*());
  }

  constexpr ~static_pimpl() noexcept {
    static_assert(sizeof(value_type) == Size);
    static_assert(alignof(value_type) == Alignment);
    std::destroy_at(operator->());
  }

 public:
  // NOLINTNEXTLINE(cert-oop54-cpp)
  constexpr auto operator=(static_pimpl const & that) noexcept(
      std::is_nothrow_copy_assignable_v<value_type>) -> static_pimpl & {
    operator*() = that.operator*();
    return *this;
  }

  constexpr auto operator=(const_reference that) noexcept(
      std::is_nothrow_copy_assignable_v<value_type>) -> static_pimpl & {
    operator*() = that;
    return *this;
  }

  constexpr static_pimpl(static_pimpl && that) noexcept(
      std::is_nothrow_move_constructible_v<value_type>) {
    std::construct_at(storage(), std::move(that.operator*()));
  }

  constexpr auto operator=(static_pimpl && that) noexcept(
      std::is_nothrow_move_assignable_v<value_type>) -> static_pimpl & {
    operator*() = std::move(that.operator*());
    return *this;
  }

  constexpr auto operator=(value_type && that) noexcept(
      std::is_nothrow_move_assignable_v<value_type>) -> static_pimpl & {
    operator*() = std::move(that);
    return *this;
  }

 public:
  constexpr auto operator<=>(static_pimpl const & that) const
      noexcept(noexcept(std::declval<const_reference>() <=>
                        std::declval<const_reference>())) -> auto {
    return operator*() <=> that.operator*();
  }

  constexpr auto operator==(static_pimpl const & that) const
      noexcept(noexcept(std::declval<const_reference>() ==
                        std::declval<const_reference>())) -> bool {
    return operator*() == that.operator*();
  }

 public:
  constexpr auto operator*() noexcept -> reference { return *operator->(); }
  constexpr auto operator*() const noexcept -> const_reference {
    return *operator->();
  }

  constexpr auto operator->() noexcept -> pointer {
    return std::launder(storage());
  }
  constexpr auto operator->() const noexcept -> const_pointer {
    return std::launder(storage());
  }

 private:
  constexpr auto storage() noexcept -> pointer {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    return reinterpret_cast<pointer>(impl_.data());
  }

  constexpr auto storage() const noexcept -> const_pointer {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    return reinterpret_cast<const_pointer>(impl_.data());
  }

  alignas(Alignment) std::array<std::byte, Size> impl_;
};

}  // namespace swiss
