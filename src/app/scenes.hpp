#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "scene_info.hpp"


namespace scenes {
  struct AvailableScene {
    std::string name;
    std::function<SceneInfo()> build;
  };

  const std::vector<AvailableScene>& GetAvailableScenes();
  std::optional<AvailableScene> GetSceneByIndex(int idx);
};
