#include <cmath>
#include <format>
#include <print>

struct Vec3 {
  float x;
  float y;
  float z;
};

struct Vec4 {
  float x;
  float y;
  float z;
  float w;
};

struct Mat4 {
  float m[4][4];
};

template <> struct std::formatter<Vec3> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vec3 &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "Vec3({}, {}, {})", v.x, v.y, v.z);
  }
};

template <> struct std::formatter<Vec4> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vec4 &v, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "Vec4({}, {}, {}, {})", v.x, v.y, v.z,
                          v.w);
  }
};

template <> struct std::formatter<Mat4> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Mat4 &m, std::format_context &ctx) const {
    auto out = ctx.out();
    out = std::format_to(out, "Mat4(\n");
    for (int i = 0; i < 4; i++) {
      out = std::format_to(out, "\t{}", m.m[i]);
      if (i < 3)
        out = std::format_to(out, "\n");
    }
    out = std::format_to(out, "\n)");
    return out;
  }
};

Vec4 mul(const Mat4 &A, const Vec4 &v) {
  Vec4 r{};
  r.x = A.m[0][0] * v.x + A.m[0][1] * v.y + A.m[0][2] * v.z + A.m[0][3] * v.w;
  r.y = A.m[1][0] * v.x + A.m[1][1] * v.y + A.m[1][2] * v.z + A.m[1][3] * v.w;
  r.z = A.m[2][0] * v.x + A.m[2][1] * v.y + A.m[2][2] * v.z + A.m[2][3] * v.w;
  r.w = A.m[3][0] * v.x + A.m[3][1] * v.y + A.m[3][2] * v.z + A.m[3][3] * v.w;

  return r;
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

Mat4 identity() {
  Mat4 I{};
  I.m[0][0] = I.m[1][1] = I.m[2][2] = I.m[3][3] = 1;
  return I;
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

Mat4 makeViewMatrix(const Vec3 &cameraPosition, const Mat4 &cameraRotation) {
  Mat4 invRot = transpose(cameraRotation);
  Mat4 invTrans =
      translateInv(cameraPosition.x, cameraPosition.y, cameraPosition.z);
  return mul(invRot, invTrans);
}

float degToRad(float d) { return d * 3.1415926f / 180.f; }

Mat4 perspective(float fovY, float aspect, float zNear, float zFar) {
  float f = 1.0f / std::tan(fovY * 0.5f);
  Mat4 M{};
  M.m[0][0] = f / aspect;
  M.m[1][1] = f;
  M.m[2][2] = (zFar + zNear) / (zNear - zFar);
  M.m[2][3] = (2.0 * zFar * zNear) / (zNear - zFar);
  M.m[3][2] = -1.0f;
  M.m[3][3] = 0.0f;

  return M;
}

static Mat4 WorldToRAS = {{
	{1, 0, 0, 0},
	{0, 0, -1, 0},
	{0, 1, 0, 0},
	{0, 0, 0, 1},
}};

int main() {
  // World to Screen
  Vec4 object = {0.5f, 0.5f, -2.0f, 1.0f};
  object.x -= 0.3;
  Mat4 model = identity();
  Vec4 objectWorld = mul(model, object);

	std::println("Object {} and {}", object, objectWorld);
	Vec4 objectRAS = mul(WorldToRAS, objectWorld);
	std::println("Object RAS: {}", objectRAS);

  Vec3 camPos = {0.0, 0.0, 0};
  Mat4 camRot = identity();
  Mat4 view = makeViewMatrix(camPos, camRot);
  // Mat4 view = identity(); // camera at origin

  Mat4 projection = perspective(degToRad(60.0f), 16.0f / 9.0f, 0.1f, 100.0f);
  Vec4 viewProjection = mul(view, objectWorld);
  Vec4 clipProjection = mul(projection, viewProjection);

  float ndcX = clipProjection.x / clipProjection.w;
  float ndcY = clipProjection.y / clipProjection.w;
  float ndcZ = clipProjection.z / clipProjection.w;

  std::println("NDC({}, {}, {})", ndcX, ndcY, ndcZ);

  int width = 1920;
  int height = 1080;

  float screenX = (ndcX * 0.5f + 0.5f) * width;
  float screenY = (ndcY * 0.5f + 0.5f) * height;

  std::println("Screen coordinate: ({}, {})", screenX, screenY);
}
