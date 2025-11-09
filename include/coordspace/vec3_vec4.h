#pragma once

#include <coordspace/vec3.h>
#include <coordspace/vec4.h>

Vec4 asVec4(const Vec3& v, float w);
Vec3 asVec3(const Vec4& v);
