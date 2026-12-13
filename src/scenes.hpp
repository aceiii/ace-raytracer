#pragma once

#include <functional>
#include <string>
#include <tuple>
#include <vector>

#include "scene_info.hpp"


namespace scene {
  struct AvailableScene {
    std::string name;
    std::function<SceneInfo()> build;
  };

  std::vector<AvailableScene> GetAvailableScenes();
};
