#include "Application.hpp"
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>
int main(int argc, char **argv) {
  auto logger = spdlog::stderr_color_mt("sdl");
  spdlog::set_level(spdlog::level::info);
  Application app{};
  while (app.active()) {
    app.poll();
    app.update();
    app.render();
  }
  return 0;
}
