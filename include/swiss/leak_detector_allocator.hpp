#pragma once

#include <format>
#include <unordered_map>

namespace swiss {

/**
 * @brief Simple leak detecting allocator. If IsShared=true allocations are
 * stored on per-allocator-class basis rather than per-allocator-variable
 * @note Not thread safe
 */
template <typename T, bool IsShared = false>
class leak_detector_allocator : public std::allocator<T> {
 public:
  using value_type      = T;
  using reference       = T &;
  using const_reference = T const &;
  using pointer         = T *;
  using const_pointer   = T const *;

 public:
  template <typename To>
  class rebind {
   public:
    using other = leak_detector_allocator<To, IsShared>;
  };

 public:
  using std::allocator<value_type>::allocator;

 public:
  constexpr auto allocate(std::size_t n) -> pointer {
    pointer ptr = std::allocator<value_type>::allocate(n);

    auto const store_allocation_to = [ptr, n](auto & allocations) -> void {
      if (allocations.count(ptr)) [[unlikely]] {
        throw std::runtime_error(std::format(
            "leak_detector_allocator::allocate(): double alloc {:p}",
            static_cast<void const * const>(ptr)));
      }

      allocations.emplace(ptr, n);
    };

    try {
      if constexpr (IsShared) {
        store_allocation_to(shared_allocations_);
      } else {
        store_allocation_to(allocations_);
      }
    } catch (...) {
      std::allocator<value_type>::deallocate(ptr, n);
      throw;
    }

    return ptr;
  }

  constexpr auto allocate_at_least(std::size_t n)
      -> std::allocation_result<pointer> {
    return {.ptr = allocate(n), .count = n};
  }

  constexpr void deallocate(pointer ptr, std::size_t n) {
    auto const erase_allocation_from = [ptr, n](auto & allocations) -> void {
      auto const allocation = allocations.find(ptr);
      if (allocation == allocations.end()) [[unlikely]] {
        throw std::runtime_error(std::format(
            "leak_detector_allocator::deallocate(): invalid address {:p}",
            static_cast<void const * const>(ptr)));
      }

      std::size_t const leaked_bytes =
          std::max(allocation->second, n) - std::min(allocation->second, n);
      if (leaked_bytes != 0) [[unlikely]] {
        throw std::runtime_error(std::format(
            "leak_detector_allocator::deallocate(): leaked {} bytes {:p}",
            leaked_bytes * sizeof(value_type),
            static_cast<void const * const>(ptr)));
      }

      allocations.erase(allocation);
    };

    if constexpr (IsShared) {
      erase_allocation_from(shared_allocations_);
    } else {
      erase_allocation_from(allocations_);
    }

    std::allocator<value_type>::deallocate(ptr, n);
  }

 public:
  constexpr void clear() noexcept {
    if constexpr (IsShared) {
      shared_allocations_.clear();
    } else {
      allocations_.clear();
    }
  }

 public:
  [[nodiscard]] constexpr auto empty() const noexcept -> bool {
    if constexpr (IsShared) {
      return shared_allocations_.empty();
    } else {
      return allocations_.empty();
    }
  }

 private:
  using allocations = std::unordered_map<void const *, std::size_t>;
  [[no_unique_address]] std::conditional_t<IsShared, std::monostate,
                                           allocations> allocations_;
  static inline allocations shared_allocations_;
};

}  // namespace swiss
