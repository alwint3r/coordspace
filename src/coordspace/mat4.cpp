#include <coordspace/mat4.h>
#include <cmath>

Mat4 identity() {
  Mat4 I{};
  I.m[0][0] = I.m[1][1] = I.m[2][2] = I.m[3][3] = 1;
  return I;
}

Mat4 mul(const Mat4 &A, const Mat4 &B) {
  Mat4 R{};
  for (int col = 0; col < 4; col++) {
    for (int row = 0; row < 4; row++) {
      R.m[row][col] = A.m[row][0] * B.m[0][col] + A.m[row][1] * B.m[1][col] +
                      A.m[row][2] * B.m[2][col] + A.m[row][3] * B.m[3][col];
    }
  }

  return R;
}

Mat4 translate(float px, float py, float pz) {
  Mat4 M = identity();
  M.m[0][3] = px;
  M.m[1][3] = py;
  M.m[2][3] = pz;
  return M;
}

Mat4 scale(float s) {
  Mat4 M = identity();
  M.m[0][0] = M.m[1][1] = M.m[2][2] = s;
  return M;
}

Mat4 rotateY(float rad) {
  Mat4 M = identity();
  float c = cos(rad);
  float s = sin(rad);

  M.m[0][0] = c;
  M.m[0][2] = s;
  M.m[2][0] = -s;
  M.m[2][2] = c;
  return M;
}

Mat4 rotateX(float rad) {
  Mat4 M = identity();
  float c = cos(rad);
  float s = sin(rad);

  M.m[1][1] = c;
  M.m[1][2] = s;
  M.m[2][1] = -s;
  M.m[2][2] = c;

  return M;
}

Mat4 rotateZ(float rad) {
  Mat4 M = identity();
  float c = cos(rad);
  float s = sin(rad);

  M.m[0][0] = c;
  M.m[0][1] = s;
  M.m[1][0] = -s;
  M.m[1][1] = c;

  return M;
}

Mat4 translateInv(float px, float py, float pz) {
  return translate(-px, -py, -pz);
}

Mat4 transpose(const Mat4 &M) {
  Mat4 R{};
  for (int col = 0; col < 4; col++) {
    for (int row = 0; row < 4; row++) {
      R.m[row][col] = M.m[col][row];
    }
  }

  return R;
}
