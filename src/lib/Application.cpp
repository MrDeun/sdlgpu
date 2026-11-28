#include "Application.hpp"
#include "Logger.hpp"
#include "Shader.hpp"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <exception>
#include <spdlog/spdlog.h>

Application::Application() { setup(); }
Application::Application(std::uint16_t w, std::uint16_t h)
    : window_height(h), window_width(w) {
  setup();
}

Application::~Application() { shutdown(); }

void Application::setup() {
  sdl_log::install(spdlog::get("sdl"));
  SDL_Init(SDL_INIT_VIDEO);
  window = SDL_CreateWindow("Hello SDL3_Gpu!", this->window_width,
                            this->window_height, {});
  gpu = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, nullptr);
  SDL_ClaimWindowForGPUDevice(gpu, window);
  vertex_shader = LoadShader(gpu, "./shaders/default.vert.spv",
                             SDL_GPU_SHADERSTAGE_VERTEX, 0, 0);
  frag_shader = LoadShader(gpu, "./shaders/default.frag.spv",
                           SDL_GPU_SHADERSTAGE_FRAGMENT, 0, 0);
  const auto color_target = SDL_GPUColorTargetDescription{
      .format = SDL_GetGPUSwapchainTextureFormat(gpu, window),
  };

  const auto pipeline_info = SDL_GPUGraphicsPipelineCreateInfo{
      .vertex_shader = vertex_shader,
      .fragment_shader = frag_shader,
      .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
      .target_info = {.color_target_descriptions = &color_target,
                      .num_color_targets = 1},
  };

  pipeline = SDL_CreateGPUGraphicsPipeline(gpu, &pipeline_info);
};

void Application::poll() {
  SDL_Event event{};
  while (SDL_PollEvent(&event)) {
    switch (event.type) {
    case SDL_EVENT_QUIT:
      main_loop = false;
      break;
    case SDL_EVENT_KEY_DOWN:
      if (event.key.scancode == SDL_SCANCODE_ESCAPE)
        main_loop = false;
      break;
    }
  }
}
void Application::update() {}
void Application::render() {
  bool ok;
  SDL_GPUTexture *swapchain_texture = nullptr;
  uint32_t swapchain_texture_height{};
  uint32_t swapchain_texture_width{};
  auto cmd_buffer = SDL_AcquireGPUCommandBuffer(gpu);
  ok = SDL_WaitAndAcquireGPUSwapchainTexture(
      cmd_buffer, window, &swapchain_texture, &swapchain_texture_width,
      &swapchain_texture_height);
  if (!ok) {
    spdlog::error("Failed to acquire GPU Command buffer: {}", SDL_GetError());
    std::terminate();
  };
  auto color_target_count = 1;
  SDL_GPUColorTargetInfo color_target{
      .texture = swapchain_texture,
      .clear_color = {0.67f, 0.33f, 0.33f, 1.0f},
      .load_op = SDL_GPU_LOADOP_CLEAR,
      .store_op = SDL_GPU_STOREOP_STORE,
  };
  auto render_pass = SDL_BeginGPURenderPass(cmd_buffer, &color_target,
                                            color_target_count, nullptr);
  SDL_BindGPUGraphicsPipeline(render_pass, pipeline);
  SDL_DrawGPUPrimitives(render_pass, 3, 1, 0, 0);
  SDL_EndGPURenderPass(render_pass);
  ok = SDL_SubmitGPUCommandBuffer(cmd_buffer);
  if (!ok) {
    spdlog::error("Failed to submit GPU Command buffer: {}", SDL_GetError());
    std::terminate();
  };
}
void Application::shutdown() {
  SDL_ReleaseGPUGraphicsPipeline(gpu, pipeline);
  SDL_ReleaseGPUShader(gpu, vertex_shader);
  SDL_ReleaseGPUShader(gpu, frag_shader);
  SDL_DestroyGPUDevice(gpu);
  SDL_DestroyWindow(window);
  SDL_Quit();
  sdl_log::uninstall();
}