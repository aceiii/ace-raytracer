#pragma once

#include "raylib_namespaced.hpp"

#define Rectangle raylib::Rectangle
#define RenderTexture raylib::RenderTexture
#define Texture raylib::Texture
#define Vector2 raylib::Vector2

#include <rlImGui.h>

#undef Rectangle
#undef RenderTexture
#undef Texture
#undef Vector2
