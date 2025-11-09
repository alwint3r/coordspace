#include <coordspace/vec3_vec4.h>

Vec4 asVec4(const Vec3 &v, float w) {
  return Vec4{
      .x = v.x,
      .y = v.y,
      .z = v.z,
      .w = w,
  };
}

Vec3 asVec3(const Vec4 &v) {
  return Vec3{
      .x = v.x,
      .y = v.y,
      .z = v.z,
  };
}
