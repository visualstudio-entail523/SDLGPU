#pragma once
#include <cstddef>

namespace Setting {

    // SDL_GetPrefPath
    constexpr auto GAME_NAME = "Hello Triangle";
    constexpr auto ORG_NAME = "SDL_Test";
    constexpr size_t MAX_PATH = 255;

    // SDL_CreateWindow
    constexpr auto WINDOW_NAME = "Hello Triangle";

    // SDL_CreateGPUDevice
    constexpr auto DEBUG = true;
    constexpr SDL_GPUShaderFormat SHARDERFORMAT = 
        SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL;


}
