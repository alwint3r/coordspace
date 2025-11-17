#pragma once

#include <array>
#include <concepts>
#include <cstddef>

#include <coordspace/format_compat.h>

struct Vec3 {
  float e0;
  float e1;
  float e2;
};

Vec3 operator-(const Vec3 &a, const Vec3 &b);
Vec3 operator-(const Vec3 &a, float s);
Vec3 operator*(float s, const Vec3 &a);
inline Vec3 operator*(const Vec3 &a, float s) { return s * a; }

Vec3 operator/(const Vec3 &v, std::integral auto s) {
  float denominator = static_cast<float>(s);
  Vec3 r{
      .e0 = v.e0 / denominator,
      .e1 = v.e1 / denominator,
      .e2 = v.e2 / denominator,
  };

  return r;
}

float dot(const Vec3 &a, const Vec3 &b);
Vec3 normalize(const Vec3 &v);
Vec3 cross(const Vec3 &a, const Vec3 &b);

template <size_t N> Vec3 centerOfMass(const std::array<Vec3, N> &markers) {
  Vec3 r{};
  for (auto &marker : markers) {
    r.e0 += marker.e0;
    r.e1 += marker.e1;
    r.e2 += marker.e2;
  }

  r = r / N;
  return r;
}

#if COORDSPACE_HAS_FORMAT
namespace std {
template <> struct formatter<Vec3> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vec3 &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "Vec3({}, {}, {})", v.e0, v.e1, v.e2);
  }
};
} // namespace std
#endif
