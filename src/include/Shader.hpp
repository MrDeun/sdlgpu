#pragma once
#include <SDL3/SDL_gpu.h>
#include <cstdint>
#include <filesystem>
SDL_GPUShader *LoadShader(SDL_GPUDevice *, const std::filesystem::path &,
                          SDL_GPUShaderStage, std::uint32_t, std::uint32_t);