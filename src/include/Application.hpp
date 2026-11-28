#pragma once

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_video.h>
#include <cstdint>
class Application {

  std::uint16_t window_width = 1280;
  std::uint16_t window_height = 720;
  SDL_Window *window = nullptr;
  SDL_GPUDevice *gpu = nullptr;
  SDL_GPUGraphicsPipeline *pipeline = nullptr;
  SDL_GPUShader *vertex_shader = nullptr;
  SDL_GPUShader *frag_shader = nullptr;

  bool main_loop = true;

  Application(Application &&) = delete;
  Application(const Application &) = delete;
  Application &operator=(Application &&) = delete;
  Application &operator=(const Application &) = delete;

  void setup();
  void shutdown();

public:
  Application();
  Application(std::uint16_t width, std::uint16_t height);
  ~Application();
  auto active() const -> bool { return main_loop; }
  auto poll() -> void;
  auto update() -> void;
  auto render() -> void;
};