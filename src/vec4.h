#pragma once

#include <version>

struct Vec4 {
  float x;
  float y;
  float z;
  float w;
};

#ifdef __cpp_lib_print
#include <format>

template <> struct std::formatter<Vec4> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vec4 &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "Vec4({}, {}, {}, {})", v.x, v.y, v.z,
                          v.w);
  }
};
#endif
