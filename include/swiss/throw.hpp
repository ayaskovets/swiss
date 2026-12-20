#pragma once

#include <cassert>
#include <cstdlib>

namespace swiss {

/**
 * @brief Throw an exception of the provided type or terminated the program if
 * compiled with -fno-exceptions
 * @warning Intended to be used only in public headers
 */
template <typename Exception>
constexpr void throw_or_abort([[maybe_unused]] char const * message) {
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
  throw Exception(message);
#elif !defined(NDEBUG)
  assert(false && message);
#else
  std::abort();
#endif
}

}  // namespace swiss
