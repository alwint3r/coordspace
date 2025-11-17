#include <coordspace/vec4_mat4.h>

Vec4 mul(const Mat4 &A, const Vec4 &v) {
  Vec4 r{};
  r.e0 =
      A.m[0][0] * v.e0 + A.m[0][1] * v.e1 + A.m[0][2] * v.e2 + A.m[0][3] * v.e3;
  r.e1 =
      A.m[1][0] * v.e0 + A.m[1][1] * v.e1 + A.m[1][2] * v.e2 + A.m[1][3] * v.e3;
  r.e2 =
      A.m[2][0] * v.e0 + A.m[2][1] * v.e1 + A.m[2][2] * v.e2 + A.m[2][3] * v.e3;
  r.e3 =
      A.m[3][0] * v.e0 + A.m[3][1] * v.e1 + A.m[3][2] * v.e2 + A.m[3][3] * v.e3;

  return r;
}
