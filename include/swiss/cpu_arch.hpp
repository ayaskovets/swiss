#pragma once

#include <cstdint>
#include <format>

#define SWISS_CPU_X86_64 0
#define SWISS_CPU_X86_32 1
#define SWISS_CPU_ARM64 2
#define SWISS_CPU_ARM32 3
#define SWISS_CPU_POWERPC 4

#if defined(__x86_64__) || defined(_M_X64)
#define SWISS_CPU_ARCH SWISS_CPU_X86_64
#elif defined(__i386__) || defined(_M_IX86)
#define SWISS_CPU_ARCH SWISS_CPU_X86_32
#elif defined(__aarch64__) || defined(_M_ARM64)
#define SWISS_CPU_ARCH SWISS_CPU_ARM64
#elif defined(__arm__) || defined(_M_ARM)
#define SWISS_CPU_ARCH SWISS_CPU_ARM32
#elif defined(__powerpc__)
#define SWISS_CPU_ARCH SWISS_CPU_POWERPC
#endif

namespace swiss {

/**
 * @brief CPU architecture
 */
enum class cpu_arch : std::uint8_t {
  kx86_64  = SWISS_CPU_X86_64,
  kx86_32  = SWISS_CPU_X86_32,
  kARM64   = SWISS_CPU_ARM64,
  kARM32   = SWISS_CPU_ARM32,
  kPowerPC = SWISS_CPU_POWERPC,
};

constexpr auto get_cpu_arch() noexcept -> cpu_arch {
#if defined(SWISS_CPU_ARCH)
  return cpu_arch{SWISS_CPU_ARCH};
#else
  static_assert(false, "get_cpu_arch(): unknown cpu arch");
#endif
}

}  // namespace swiss

template <>
class std::formatter<swiss::cpu_arch> {
 public:
  template <typename FormatContext>
  constexpr auto parse(FormatContext & ctx) const noexcept -> decltype(auto) {
    return ctx.begin();
  }

  template <typename FormatContext>
  constexpr auto format(swiss::cpu_arch const & arch, FormatContext & ctx) const
      -> decltype(auto) {
    switch (arch) {
      case swiss::cpu_arch::kx86_64:
        return std::format_to(ctx.out(), "x86_64");
      case swiss::cpu_arch::kx86_32:
        return std::format_to(ctx.out(), "x86_32");
      case swiss::cpu_arch::kARM64:
        return std::format_to(ctx.out(), "ARM64");
      case swiss::cpu_arch::kARM32:
        return std::format_to(ctx.out(), "ARM32");
      case swiss::cpu_arch::kPowerPC:
        return std::format_to(ctx.out(), "PowerPC");
    }
  }
};
