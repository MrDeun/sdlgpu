#pragma once
#include <SDL3/SDL_log.h>
#include <spdlog/spdlog.h>

namespace sdl_log {
// Routes all SDL log output to the given spdlog logger.
// If logger is null, the default spdlog logger is used.
void install(std::shared_ptr<spdlog::logger> logger = nullptr);

// Restores SDL's default log output.
void uninstall();
} // namespace sdl_log