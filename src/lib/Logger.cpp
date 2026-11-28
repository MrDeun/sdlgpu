#include "Logger.hpp"

#include <SDL3/SDL.h>

namespace {
// Keeps the logger alive for as long as SDL may call the callback
std::shared_ptr<spdlog::logger> g_logger;

spdlog::level::level_enum to_spdlog_level(SDL_LogPriority p) {
  switch (p) {
  case SDL_LOG_PRIORITY_TRACE:
    return spdlog::level::trace;
  case SDL_LOG_PRIORITY_VERBOSE:
    return spdlog::level::debug;
  case SDL_LOG_PRIORITY_DEBUG:
    return spdlog::level::debug;
  case SDL_LOG_PRIORITY_INFO:
    return spdlog::level::info;
  case SDL_LOG_PRIORITY_WARN:
    return spdlog::level::warn;
  case SDL_LOG_PRIORITY_ERROR:
    return spdlog::level::err;
  case SDL_LOG_PRIORITY_CRITICAL:
    return spdlog::level::critical;
  default:
    return spdlog::level::info;
  }
}

const char *category_name(int category) {
  switch (category) {
  case SDL_LOG_CATEGORY_APPLICATION:
    return "app";
  case SDL_LOG_CATEGORY_ERROR:
    return "error";
  case SDL_LOG_CATEGORY_ASSERT:
    return "assert";
  case SDL_LOG_CATEGORY_SYSTEM:
    return "system";
  case SDL_LOG_CATEGORY_AUDIO:
    return "audio";
  case SDL_LOG_CATEGORY_VIDEO:
    return "video";
  case SDL_LOG_CATEGORY_RENDER:
    return "render";
  case SDL_LOG_CATEGORY_INPUT:
    return "input";
  case SDL_LOG_CATEGORY_TEST:
    return "test";
  case SDL_LOG_CATEGORY_GPU:
    return "gpu";
  default:
    return "custom";
  }
}

void SDLCALL log_callback(void * /*userdata*/, int category,
                          SDL_LogPriority priority, const char *message) {
  if (g_logger) {
    g_logger->log(to_spdlog_level(priority), "[{}] {}", category_name(category),
                  message);
  }
}
} // namespace

namespace sdl_log {
void install(std::shared_ptr<spdlog::logger> logger) {
  g_logger = logger ? std::move(logger) : spdlog::default_logger();

  // Let SDL emit everything; spdlog does the filtering
  SDL_SetLogPriorities(SDL_LOG_PRIORITY_TRACE);
  SDL_SetLogOutputFunction(log_callback, nullptr);
}

void uninstall() {
  SDL_SetLogOutputFunction(SDL_GetDefaultLogOutputFunction(), nullptr);
  g_logger.reset();
}
} // namespace sdl_log