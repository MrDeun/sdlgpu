#include <SDL3/SDL_error.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>
#include <Shader.hpp>
#include <cstddef>
#include <filesystem>
#include <spdlog/spdlog.h>
SDL_GPUShader *LoadShader(SDL_GPUDevice *gpu, const std::filesystem::path &path,
                          SDL_GPUShaderStage stage, std::uint32_t samplers,
                          std::uint32_t uniform_buffers) {
  auto logger = spdlog::get("sdl");
  size_t size = 0;
  void *code = SDL_LoadFile(path.c_str(), &size);
  if (!code) {
    logger->error("Could not load shader {} - {}", path.c_str(),
                  SDL_GetError());
    return nullptr;
  }
  logger->info("Shader loaded: {}", path.c_str());
  SDL_GPUShaderCreateInfo info{
      .code_size = size,
      .code = (const uint8_t *)code,
      .entrypoint = "main",
      .format = SDL_GPU_SHADERFORMAT_SPIRV,
      .stage = stage,
      .num_samplers = samplers,
      .num_uniform_buffers = uniform_buffers,
  };

  SDL_GPUShader *shader = SDL_CreateGPUShader(gpu, &info);
  SDL_free(code);
  if (!shader) {
    logger->error("Could not convert shader binary to SDL_GPUShader - {}",
                  SDL_GetError());
  }
  return shader;
}