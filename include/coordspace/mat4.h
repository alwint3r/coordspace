#pragma once

#include <coordspace/format_compat.h>

struct Mat4 {
  float m[4][4];
};

Mat4 identity();
Mat4 mul(const Mat4 &A, const Mat4 &B);
Mat4 translate(float px, float py, float pz);
Mat4 scale(float s);
Mat4 rotateY(float rad);
Mat4 rotateX(float rad);
Mat4 rotateZ(float rad);
Mat4 translateInv(float px, float py, float pz);
Mat4 transpose(const Mat4 &M);

#if COORDSPACE_HAS_FORMAT
namespace std {
template <> struct formatter<Mat4> {
  constexpr auto parse(format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Mat4 &m, format_context &ctx) const {
    auto out = ctx.out();
    out = format_to(out, "Mat4(\n");
    for (int row = 0; row < 4; ++row) {
      out = format_to(out, "\t[{}, {}, {}, {}]", m.m[row][0], m.m[row][1],
                      m.m[row][2], m.m[row][3]);
      if (row < 3) {
        out = format_to(out, "\n");
      }
    }
    out = format_to(out, "\n)");
    return out;
  }
};
} // namespace std
#endif
