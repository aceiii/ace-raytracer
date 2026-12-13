#pragma once

#include "args.hpp"


class Application {
public:
  int Run(args::Config config);

private:
  bool Initialize();
  void Update(float dt);
  void Render();


private:
  args::Config config_;
};

