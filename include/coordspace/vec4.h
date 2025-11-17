#pragma once

#include <coordspace/format_compat.h>

struct Vec4 {
  float e0;
  float e1;
  float e2;
  float e3;
};

#if COORDSPACE_HAS_FORMAT
namespace std {
template <> struct formatter<Vec4> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vec4 &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "Vec4({}, {}, {}, {})", v.e0, v.e1, v.e2,
                          v.e3);
  }
};
} // namespace std
#endif
