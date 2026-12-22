#pragma once

#include <cstdint>
#include <format>

#define SWISS_OS_WINDOWS 0
#define SWISS_OS_MACOS 1
#define SWISS_OS_LINUX 2
#define SWISS_OS_FREEBSD 3
#define SWISS_OS_UNIX 4

#if defined(_WIN32)
#define SWISS_OS_KIND SWISS_OS_WINDOWS
#elif defined(__APPLE__) || defined(__MACH__)
#define SWISS_OS_KIND SWISS_OS_MACOS
#elif defined(__linux__)
#define SWISS_OS_KIND SWISS_OS_LINUX
#elif defined(__FreeBSD__)
#define SWISS_OS_KIND SWISS_OS_FREEBSD
#elif defined(__unix) || defined(__unix__)
#define SWISS_OS_KIND SWISS_OS_UNIX
#endif

namespace swiss {

/**
 * @brief OS family
 */
enum class os_kind : std::uint8_t {
  kWindows = SWISS_OS_WINDOWS,
  kMacOS   = SWISS_OS_MACOS,
  kLinux   = SWISS_OS_LINUX,
  kFreeBSD = SWISS_OS_FREEBSD,
  kUnix    = SWISS_OS_UNIX,
};

constexpr auto get_os_kind() noexcept -> os_kind {
#if defined(SWISS_OS_KIND)
  return os_kind{SWISS_OS_KIND};
#else
  static_assert(false, "get_os_kind(): unknown os");
#endif
}

}  // namespace swiss

template <>
class std::formatter<swiss::os_kind> {
 public:
  template <typename FormatContext>
  constexpr auto parse(FormatContext & ctx) const noexcept -> decltype(auto) {
    return ctx.begin();
  }

  template <typename FormatContext>
  constexpr auto format(swiss::os_kind const & kind, FormatContext & ctx) const
      -> decltype(auto) {
    switch (kind) {
      case swiss::os_kind::kWindows:
        return std::format_to(ctx.out(), "Windows");
      case swiss::os_kind::kMacOS:
        return std::format_to(ctx.out(), "macOS");
      case swiss::os_kind::kLinux:
        return std::format_to(ctx.out(), "Linux");
      case swiss::os_kind::kFreeBSD:
        return std::format_to(ctx.out(), "FreeBSD");
      case swiss::os_kind::kUnix:
        return std::format_to(ctx.out(), "Unix");
    }
  }
};
