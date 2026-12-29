#pragma once

#include <cassert>
#include <cstdlib>

namespace swiss {

/**
 * @brief Throw an exception of the provided type. Abort the program exceptions
 * are disabled
 * @warning Intended to be used only in public headers
 */
template <typename Exception>
[[noreturn]] constexpr void throw_or_abort(
    [[maybe_unused]] char const * message) {
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
  throw Exception(message);
#elif !defined(NDEBUG)
  assert(false && message);
#else
  std::abort();
#endif
}

}  // namespace swiss
