#include "vertexbuffer.hpp"

SDL_GPUTransferBuffer* create_transferbuffer(GameState* const game_state, size_t vertices_size)
{
    auto transfer_buffer_info = SDL_GPUTransferBufferCreateInfo{
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
        .size = static_cast<Uint32>(vertices_size),
    };
    return SDL_CreateGPUTransferBuffer(game_state->device, &transfer_buffer_info);
}


bool create_vertexbuffer(GameState* const game_state, std::span<Vertex> vertices)
{
    const auto vertices_size = vertices.size() * sizeof(Vertex);
    game_state->num_vertices = vertices.size();
    //auto buffer_size = game_state->num_vertices * sizeof(Vertex);
    const auto vertex_buffer_createinfo = SDL_GPUBufferCreateInfo{
        .usage = SDL_GPU_BUFFERUSAGE_VERTEX,
        .size = static_cast<Uint32>(vertices_size),
        .props = SDL_CreateProperties(),
    };
    game_state->vertex_buffer = SDL_CreateGPUBuffer(game_state->device, &vertex_buffer_createinfo);
    if (nullptr == game_state->vertex_buffer) {
        SDL_Log("Couldn't create vertex buffer: %s", SDL_GetError());
        return false;
    }

    const auto transfer_buffer_info = SDL_GPUTransferBufferCreateInfo{
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
        .size = static_cast<Uint32>(vertices_size),
    };

    const auto transfer_buffer = SDL_CreateGPUTransferBuffer(game_state->device, &transfer_buffer_info);
    if (nullptr == transfer_buffer) {
        SDL_Log("Couldn't create transfer buffer: %s", SDL_GetError());
        return false;
    }
    const auto transfer_data = SDL_MapGPUTransferBuffer(game_state->device, transfer_buffer, false);
    if (nullptr == transfer_data) {
        SDL_Log("Couldn't map transfer buffer: %s", SDL_GetError());
        SDL_ReleaseGPUTransferBuffer(game_state->device, transfer_buffer);
        return false;
    }

    SDL_memcpy(transfer_data, vertices.data(), vertices_size);
    SDL_UnmapGPUTransferBuffer(game_state->device, transfer_buffer);

    const auto command_buffer = SDL_AcquireGPUCommandBuffer(game_state->device);
    if (nullptr == command_buffer) {
        SDL_Log("Couldn't acquire GPU command buffer: %s", SDL_GetError());
        return false;
    }
    const auto copy_pass = SDL_BeginGPUCopyPass(command_buffer);
    const auto buffer_location = SDL_GPUTransferBufferLocation{
        .transfer_buffer = transfer_buffer,
        .offset = 0,
    };
    const auto buffer_region = SDL_GPUBufferRegion{
        .buffer = game_state->vertex_buffer,
        .offset = 0,
        .size = static_cast<Uint32>(vertices_size),
    };
    SDL_UploadToGPUBuffer(copy_pass, &buffer_location, &buffer_region, false);
    SDL_EndGPUCopyPass(copy_pass);

    if (false == SDL_SubmitGPUCommandBuffer(command_buffer))
    {
        SDL_Log("Couldn't submit GPU command buffer: %s", SDL_GetError());
        return false;
    }
    SDL_ReleaseGPUTransferBuffer(game_state->device, transfer_buffer);
    return true;
}