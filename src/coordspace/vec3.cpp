#include <cmath>
#include <coordspace/vec3.h>

Vec3 operator-(const Vec3 &a, const Vec3 &b) {
  return Vec3{
      .e0 = a.e0 - b.e0,
      .e1 = a.e1 - b.e1,
      .e2 = a.e2 - b.e2,
  };
}

Vec3 operator-(const Vec3 &a, float s) {
  return Vec3{
      .e0 = a.e0 - s,
      .e1 = a.e1 - s,
      .e2 = a.e2 - s,
  };
}

Vec3 operator*(float s, const Vec3 &a) {
  return Vec3{
      .e0 = a.e0 * s,
      .e1 = a.e1 * s,
      .e2 = a.e2 * s,
  };
}

float dot(const Vec3 &a, const Vec3 &b) {
  return a.e0 * b.e0 + a.e1 * b.e1 + a.e2 * b.e2;
}

Vec3 normalize(const Vec3 &v) {
  float magnitude = std::sqrt(dot(v, v));
  Vec3 r{
      .e0 = v.e0 / magnitude,
      .e1 = v.e1 / magnitude,
      .e2 = v.e2 / magnitude,
  };

  return r;
}

Vec3 cross(const Vec3 &a, const Vec3 &b) {
  return Vec3{
      .e0 = a.e1 * b.e2 - a.e2 * b.e1,
      .e1 = a.e2 * b.e0 - a.e0 * b.e2,
      .e2 = a.e0 * b.e1 - a.e1 * b.e0,
  };
}
