#pragma once
#include <SDL3/SDL.h>
#include <array>
#include "setting.hpp"

struct Path {
    const char* base;
    std::array<char, Setting::MAX_PATH> preference;
    const char* screenshot;
    const char* video;
    const char* save;
};

struct GameState {
    SDL_Window* window = nullptr;
    SDL_GPUDevice* device = nullptr;
    const char* window_name;
    Path path;
    SDL_GPUGraphicsPipeline* pipeline = nullptr;
    Uint32 num_vertices = 0;
    SDL_GPUBuffer* vertex_buffer = nullptr;
};

void init_gamestate(GameState* const gamestate);
void init_path(Path& path);