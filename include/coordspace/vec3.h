#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <version>

struct Vec3 {
  float x;
  float y;
  float z;
};

Vec3 operator-(const Vec3 &a, const Vec3 &b);
Vec3 operator-(const Vec3 &a, float s);
Vec3 operator*(float s, const Vec3 &a);
inline Vec3 operator*(const Vec3 &a, float s) { return s * a; }
Vec3 operator/(const Vec3 &v, std::integral auto s) {
	float denominator = static_cast<float>(s);
  Vec3 r{
      .x = v.x / denominator,
      .y = v.y / denominator,
      .z = v.z / denominator,
  };

  return r;
}
float dot(const Vec3 &a, const Vec3 &b);
Vec3 normalize(const Vec3 &v);
Vec3 cross(const Vec3 &a, const Vec3 &b);

template <size_t N> Vec3 centerOfMass(const std::array<Vec3, N> &markers) {
  Vec3 r{};
  for (auto &marker : markers) {
    r.x += marker.x;
    r.y += marker.y;
    r.z += marker.z;
  }

  r = r / N;
  return r;
}

#ifdef __cpp_lib_print
#include <format>

template <> struct std::formatter<Vec3> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vec3 &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "Vec3({}, {}, {})", v.x, v.y, v.z);
  }
};
#endif
