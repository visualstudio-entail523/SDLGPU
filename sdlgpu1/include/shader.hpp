#pragma once
#include <SDL3/SDL.h>
#include <string_view>
#include "gamestate.hpp"

SDL_GPUShader* load_shader(GameState* const game_state, std::string_view file_name);