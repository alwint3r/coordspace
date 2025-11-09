#include <coordspace/vec3.h>
#include <cmath>

Vec3 operator-(const Vec3 &a, const Vec3 &b) {
  return Vec3{
      .x = a.x - b.x,
      .y = a.y - b.y,
      .z = a.z - b.z,
  };
}

Vec3 operator-(const Vec3 &a, float s) {
  return Vec3{
      .x = a.x - s,
      .y = a.y - s,
      .z = a.z - s,
  };
}

Vec3 operator*(float s, const Vec3 &a) {
  return Vec3{
      .x = a.x * s,
      .y = a.y * s,
      .z = a.z * s,
  };
}


float dot(const Vec3 &a, const Vec3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 normalize(const Vec3 &v) {
  float magnitude = std::sqrt(dot(v, v));
  Vec3 r{
      .x = v.x / magnitude,
      .y = v.y / magnitude,
      .z = v.z / magnitude,
  };

  return r;
}

Vec3 cross(const Vec3 &a, const Vec3 &b) {
  return Vec3{
      .x = a.y * b.z - a.z * b.y,
      .y = a.z * b.x - a.x * b.z,
      .z = a.x * b.y - a.y * b.x,
  };
}
