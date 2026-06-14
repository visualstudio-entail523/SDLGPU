#include "renderpipeline.hpp"
#include "shader.hpp"
#include "vertexbuffer.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <span>

void init_vertex_buffer_description(std::span<SDL_GPUVertexBufferDescription> vertex)
{
    for (auto& vert : vertex) {
        vert = SDL_GPUVertexBufferDescription{
            .slot = 0,
            .pitch = sizeof(Vertex),
            .input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX,
            .instance_step_rate = 0,
        };
    }
}

void init_vertex_attribute(std::span<SDL_GPUVertexAttribute> vert)
{
    for (size_t i = 0; i < vert.size(); ++i) {
        vert[i] = SDL_GPUVertexAttribute{
            .location = static_cast<Uint32>(i),
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
            .offset = static_cast<Uint32>(i * sizeof(glm::vec3)),
        };
    }
}

void init_color_target_description(std::span<SDL_GPUColorTargetDescription> color, GameState* const game_state)
{
    for (size_t i = 0; i < color.size(); ++i) {
        color[i] = SDL_GPUColorTargetDescription{
            .format = SDL_GetGPUSwapchainTextureFormat(game_state->device, game_state->window),
        };
    }
}

bool create_pipeline(GameState* const game_state)
{
    const auto device = game_state->device;
    const auto vertex_shader = load_shader(game_state, "OnlyPosition.vert.hlsl");
    if (vertex_shader == nullptr) {
        SDL_Log("Couldn't create vertex shader!");
        return false;
    }
    //auto fragment_shader = load_shader(game_state,"SolidColor.frag.hlsl");
    const auto fragment_shader = load_shader(game_state,"RainbowColor.frag.hlsl");
    if (fragment_shader == nullptr) {
        SDL_Log("Couldn't create fragment shader!");
        return false;
    }

    std::array<SDL_GPUVertexBufferDescription, 1> vertex_buffer_descs;
    init_vertex_buffer_description(vertex_buffer_descs);
    std::array<SDL_GPUVertexAttribute, 1> vertex_attrs;
    init_vertex_attribute(vertex_attrs);
    std::array<SDL_GPUColorTargetDescription, 1>  color_target_desc;
    init_color_target_description(color_target_desc, game_state);

    const auto vertex_input_state = SDL_GPUVertexInputState {
        .vertex_buffer_descriptions = vertex_buffer_descs.data(),
        .num_vertex_buffers = vertex_buffer_descs.size(),
        .vertex_attributes = vertex_attrs.data(),
        .num_vertex_attributes = vertex_attrs.size(),
    };
    const auto target_info = SDL_GPUGraphicsPipelineTargetInfo{
        .color_target_descriptions = color_target_desc.data(),
        .num_color_targets = color_target_desc.size(),
    };

    const auto pipeline_create_info = SDL_GPUGraphicsPipelineCreateInfo{
        .vertex_shader = vertex_shader,
        .fragment_shader = fragment_shader,
        .vertex_input_state = vertex_input_state,
        .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .rasterizer_state = SDL_GPURasterizerState{
            .fill_mode = SDL_GPU_FILLMODE_FILL,
            .cull_mode = SDL_GPU_CULLMODE_BACK,
            .front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE,
        },
        .target_info = target_info,
    };

    game_state->pipeline = SDL_CreateGPUGraphicsPipeline(device, &pipeline_create_info);
    if (nullptr == game_state->pipeline) {
        SDL_Log("Couldn't create graphics pipeline! %s", SDL_GetError());
        return false;
    }
    SDL_ReleaseGPUShader(device, vertex_shader);
    SDL_ReleaseGPUShader(device, fragment_shader);
    return true;
}