#include <array>
#include <cmath>
#include <coordspace/deg_util.h>
#include <coordspace/mat4.h>
#include <coordspace/vec3.h>
#include <coordspace/vec3_vec4.h>
#include <coordspace/vec4.h>
#include <coordspace/vec4_mat4.h>
#include <format>
#include <iostream>

Mat4 makeViewMatrix(const Vec3 &cameraPosition, const Mat4 &cameraRotation) {
  Mat4 invRot = transpose(cameraRotation);
  Mat4 invTrans =
      translateInv(cameraPosition.e0, cameraPosition.e1, cameraPosition.e2);
  return mul(invRot, invTrans);
}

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

Mat4 buildRotationFromAxes(const Vec3 &right, const Vec3 &up,
                           const Vec3 &forward) {
  Mat4 M = identity();
  M.m[0][0] = right.e0;
  M.m[0][1] = up.e0;
  M.m[0][2] = forward.e0;

  M.m[1][0] = right.e1;
  M.m[1][1] = up.e1;
  M.m[1][2] = forward.e1;

  M.m[2][0] = right.e2;
  M.m[2][1] = up.e2;
  M.m[2][2] = forward.e2;

  return M;
}

Mat4 computeStylusTransform(const std::array<Vec3, 3> &markers) {
  auto center = centerOfMass(markers);
  auto forward = markers[1] - markers[0];
  auto up = markers[2] - markers[0];
  up = up - dot(up, forward) * forward;
  auto right = cross(forward, up);

  forward = normalize(forward);
  up = normalize(up);
  right = normalize(right);

  auto rotation = buildRotationFromAxes(right, up, forward);
  auto translation = translate(center.e0, center.e1, center.e2);
  return mul(translation, rotation);
}

int main() {
  // World to Screen
  Vec4 object = {0.5f, 0.5f, -2.0f, 1.0f};
  object.e0 -= 0.3;
  Mat4 model = identity();
  Vec4 objectWorld = mul(model, object);

  Vec3 camPos = {0.0, 0.0, 0};
  Mat4 camRot = identity();
  Mat4 view = makeViewMatrix(camPos, camRot);
  // Mat4 view = identity(); // camera at origin

  Mat4 projection = perspective(degToRad(60.0f), 16.0f / 9.0f, 0.1f, 100.0f);
  Vec4 viewProjection = mul(view, objectWorld);
  Vec4 clipProjection = mul(projection, viewProjection);

  float ndcX = clipProjection.e0 / clipProjection.e3;
  float ndcY = clipProjection.e1 / clipProjection.e3;
  float ndcZ = clipProjection.e2 / clipProjection.e3;

  std::cout << std::format("NDC({}, {}, {})", ndcX, ndcY, ndcZ) << '\n';

  int width = 1920;
  int height = 1080;

  float screenX = (ndcX * 0.5f + 0.5f) * width;
  float screenY = (ndcY * 0.5f + 0.5f) * height;

  std::cout << std::format("Screen coordinate: ({}, {})", screenX, screenY)
            << '\n';

  // Stylus
  std::array<Vec3, 3> markers = {
      Vec3{0.0f, 0.0f, 0.0f},
      Vec3{1.0f, 0.0f, 0.0f},
      Vec3{0.0f, 1.0f, 0.0f},
  };

  Mat4 stylusTransform = computeStylusTransform(markers);
  std::cout << std::format("Stylus transform: {}", stylusTransform) << '\n';

  Vec4 markerLocal = {0.0f, 0.0f, 0.0f, 1.0f};
  Mat4 marker1World = identity();
  marker1World = mul(marker1World, rotateY(45));
  marker1World = mul(marker1World, translate(-2.0, 0.0, 0.0));

  Mat4 marker2World = identity();
  marker2World = mul(marker2World, translate(0.0, 1.0, 0.0));

  Mat4 marker3World = identity();
  marker3World = mul(marker3World, rotateY(270));
  marker3World = mul(marker3World, translate(2.0, 0.0, 0.0));

  std::array<Vec3, 3> markersw = {
      asVec3(mul(marker1World, markerLocal)),
      asVec3(mul(marker2World, markerLocal)),
      asVec3(mul(marker3World, markerLocal)),
  };

  std::cout << std::format("markersw:\n{}\n{}\n{}", markersw[0], markersw[1],
                           markersw[2])
            << '\n';

  Mat4 stylusTransformw = computeStylusTransform(markersw);
  std::cout << std::format("Stylus transformw: {}", stylusTransformw) << '\n';
}
