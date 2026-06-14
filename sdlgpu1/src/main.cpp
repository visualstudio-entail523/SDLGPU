#include <SDL3/SDL.h>
#include <glm/vec3.hpp>
#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

#include <string_view>
#include <filesystem>

#include "vertexbuffer.hpp"
#include "gamestate.hpp"
#include "setting.hpp"
#include "renderpipeline.hpp"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    const auto game_state = new GameState();
    if (nullptr == game_state) {
        SDL_Log("Couldn't create GameState");
        return SDL_APP_FAILURE;
    }

    init_gamestate(game_state);

    #ifdef RENDERDOC_X11
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
    #endif
    
    game_state->window = SDL_CreateWindow(Setting::WINDOW_NAME, 1280, 720, SDL_WINDOW_RESIZABLE);
    if (nullptr == game_state->window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    game_state->device = SDL_CreateGPUDevice(Setting::SHARDERFORMAT, Setting::DEBUG, nullptr);
    if (nullptr == game_state->device) {
        SDL_Log("Couldn't create GPU device: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (false == SDL_ClaimWindowForGPUDevice(game_state->device, game_state->window)) {
        SDL_Log("Couldn't claim window for GPU device: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    *appstate = game_state;
    if (false == create_pipeline(game_state)) {
        return SDL_APP_FAILURE;
    }
    std::array vertices{
        Vertex{-1.0f, -1.0f, 0.0f}, // Bottom-Left
        Vertex{1.0f, -1.0f, 0.0f},  // Bottom-Right
        Vertex{0.0f, 1.0f, 0.0f},   // Top-Middle
    };
    if (false == create_vertexbuffer(game_state, vertices)) {
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    auto game_state = static_cast<GameState*>(appstate);
    if (nullptr == game_state) {
        return SDL_APP_FAILURE;
    }
    // acquire the command buffer
    SDL_GPUCommandBuffer* command_buffer = SDL_AcquireGPUCommandBuffer(game_state->device);
    if (nullptr == command_buffer) {
        SDL_Log("Couldn't acquire GPU command buffer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    // get the swapchain texture
    SDL_GPUTexture* swapchain_texture = nullptr;
    if (false == SDL_WaitAndAcquireGPUSwapchainTexture(
        command_buffer, game_state->window,
        &swapchain_texture, nullptr, nullptr)) {
            SDL_Log("Couldn't acquire swapchain texture: %s", SDL_GetError());
	        return SDL_APP_FAILURE;
        }
    if (nullptr == swapchain_texture) {
        SDL_SubmitGPUCommandBuffer(command_buffer);
        return SDL_APP_CONTINUE;
    }
    constexpr SDL_FColor clear_color {
        //.r = 240/255.0f,
        //.g = 240/255.0f,
        //.b = 240/255.0f,
        .a = 255/255.0f,
    };
    constexpr SDL_FColor blue_color{0.4f, 0.6f, 0.9f, 1.0f};
    // create the color target
    SDL_GPUColorTargetInfo color_target_info{
        .texture = swapchain_texture,
        .clear_color = blue_color,
        .load_op = SDL_GPU_LOADOP_CLEAR,
        .store_op = SDL_GPU_STOREOP_STORE,
    };
    
    // begin a render pass
    SDL_GPURenderPass* renderpass = SDL_BeginGPURenderPass(command_buffer, &color_target_info, 1, nullptr);
    if (nullptr == renderpass) {
        SDL_Log("SDL_BeginGPURenderPass null: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    
    // draw something
    SDL_BindGPUGraphicsPipeline(renderpass, game_state->pipeline);

    std::array vertex_buffer{
        SDL_GPUBufferBinding{
            .buffer = game_state->vertex_buffer,
            .offset = 0,
        },
    };
    SDL_BindGPUVertexBuffers(renderpass, 0, vertex_buffer.data(), vertex_buffer.size());
    SDL_DrawGPUPrimitives(renderpass, game_state->num_vertices, 1, 0, 0);
    
    // end the render pass
    SDL_EndGPURenderPass(renderpass);

    // submit the command buffer
    SDL_SubmitGPUCommandBuffer(command_buffer);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    auto game_state = static_cast<GameState*>(appstate);
    switch (event->type)
    {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            return SDL_APP_SUCCESS;
        break;
        default:
        break;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    auto game_state = static_cast<GameState*>(appstate);
    if (nullptr == game_state) {
        return;
    }
    if (nullptr != game_state->window && nullptr != game_state->device) {
        SDL_ReleaseWindowFromGPUDevice(game_state->device, game_state->window);
    }
    if (nullptr != game_state->window) {
        SDL_DestroyWindow(game_state->window);
    }
    if (nullptr != game_state->device) {
        SDL_DestroyGPUDevice(game_state->device);
    }
    delete game_state;
}