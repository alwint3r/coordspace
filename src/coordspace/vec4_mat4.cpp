#include <coordspace/vec4_mat4.h>

Vec4 mul(const Mat4 &A, const Vec4 &v) {
  Vec4 r{};
  r.x = A.m[0][0] * v.x + A.m[0][1] * v.y + A.m[0][2] * v.z + A.m[0][3] * v.w;
  r.y = A.m[1][0] * v.x + A.m[1][1] * v.y + A.m[1][2] * v.z + A.m[1][3] * v.w;
  r.z = A.m[2][0] * v.x + A.m[2][1] * v.y + A.m[2][2] * v.z + A.m[2][3] * v.w;
  r.w = A.m[3][0] * v.x + A.m[3][1] * v.y + A.m[3][2] * v.z + A.m[3][3] * v.w;

  return r;
}
