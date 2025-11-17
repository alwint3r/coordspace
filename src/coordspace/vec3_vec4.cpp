#include <coordspace/vec3_vec4.h>

Vec4 asVec4(const Vec3 &v, float w) {
  return Vec4{
      .e0 = v.e0,
      .e1 = v.e1,
      .e2 = v.e2,
      .e3 = w,
  };
}

Vec3 asVec3(const Vec4 &v) {
  return Vec3{
      .e0 = v.e0,
      .e1 = v.e1,
      .e2 = v.e2,
  };
}
