#include "shader.hpp"
#include <filesystem>
#ifdef RUNTIME_SHADER
#include <SDL3_shadercross/SDL_shadercross.h>
#endif
bool get_shader_stage(SDL_GPUShaderStage& stage, std::string_view file_name)
{
    if (file_name.contains(".vert")) {
        stage = SDL_GPU_SHADERSTAGE_VERTEX;
        return true;
    }
    if (file_name.contains(".frag")) {
        stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
        return true;
    }
    return false;
}

bool get_shader_format(
    std::filesystem::path& shader_file,
    SDL_GPUShaderFormat backend_formats,
    SDL_GPUShaderFormat& format,
    const char*& entrypoint)
{
    if (backend_formats & SDL_GPU_SHADERFORMAT_SPIRV)
    {
        shader_file.replace_extension(".spv");
        format = SDL_GPU_SHADERFORMAT_SPIRV;
        entrypoint = "main";
        return true;
    }

    if (backend_formats & SDL_GPU_SHADERFORMAT_MSL)
    {
        shader_file.replace_extension(".msl");
        format = SDL_GPU_SHADERFORMAT_MSL;
        entrypoint = "main0";
        return true;
    }

    if (backend_formats & SDL_GPU_SHADERFORMAT_DXIL)
    {
        shader_file.replace_extension(".dxil");
        format = SDL_GPU_SHADERFORMAT_DXIL;
        entrypoint = "main";
        return true;
    }

    return false;
}

bool load_shader_file(
    const std::filesystem::path& shader_file,
    SDL_GPUShaderCreateInfo& shader_info)
{
    size_t file_size{};
    shader_info.code = 
        static_cast<Uint8*>(
            SDL_LoadFile(shader_file.string().c_str(),
            &file_size));

    if (nullptr == shader_info.code) {
        return false;
    }
    shader_info.code_size = file_size;
    return true;
}
#ifdef RUNTIME_SHADER
SDL_ShaderCross_ShaderStage get_shadercross_stage(std::string_view file_name)
{
    if (file_name.contains(".vert")) {
        return SDL_SHADERCROSS_SHADERSTAGE_VERTEX;
    } else if (file_name.contains(".frag")) {
        return SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT;
    } 
    return SDL_SHADERCROSS_SHADERSTAGE_COMPUTE;
}

SDL_GPUShader* compile_shader(GameState* const game_state, std::string_view file_name)
{
    auto const device = game_state->device;
    const auto &path = game_state->path;
    const auto shader_dir = std::filesystem::path(path.base) / "assets/shaders";
    const auto backend = SDL_GetGPUShaderFormats(game_state->device);
    const auto src_shader_file = shader_dir / file_name;

    size_t src_size = 0;
    const auto src_code = SDL_LoadFile(src_shader_file.string().c_str(), &src_size);
    if (!src_code) {
        SDL_Log("Couldn't load HLSL source %s: %s", src_shader_file.c_str(), SDL_GetError());
        return nullptr;
    }

    const auto hlsl_info = SDL_ShaderCross_HLSL_Info{
        .source = static_cast<const char*>(src_code),
        .entrypoint = "main",
        .include_dir = shader_dir.string().c_str(),
        .defines = nullptr,
        .shader_stage = get_shadercross_stage(file_name),
        .props = 0,
    };

    size_t spirv_size = 0;
    void* spirv_bytes = SDL_ShaderCross_CompileSPIRVFromHLSL(&hlsl_info, &spirv_size);
    SDL_free(src_code);
 
    if (nullptr == spirv_bytes) {
        SDL_Log("Failed to compile SPIR-V from %.*s: %s",
            (int)file_name.size(), file_name.data(), SDL_GetError());
        return nullptr;
    }

    const auto spirv_info = SDL_ShaderCross_SPIRV_Info{
        .bytecode = static_cast<const Uint8*>(spirv_bytes),
        .bytecode_size = spirv_size,
        .entrypoint = "main",
        .shader_stage = get_shadercross_stage(file_name),
        .props = 0,
    };
    const auto resource_info = SDL_ShaderCross_GraphicsShaderResourceInfo{};
    auto shader = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(device, &spirv_info, &resource_info, 0);
    if (!shader) {
        SDL_Log("Failed to compile shader %s: %s", file_name.data(), SDL_GetError());
        return nullptr;
    }

    return shader;
}
#endif

SDL_GPUShader* load_shader(GameState* const game_state, std::string_view file_name)
{
    auto const device = game_state->device;
    const auto &path = game_state->path;
    const auto src_shader_file = std::filesystem::path(path.base) / "assets/shaders" / file_name;
#ifdef RUNTIME_SHADER
    return compile_shader(game_state, file_name);
#else
    auto target_shader_file = src_shader_file;
    SDL_GPUShaderFormat format{};
    const char* entrypoint{};

    if (false == get_shader_format(
            target_shader_file,
            SDL_GetGPUShaderFormats(device),
            format,
            entrypoint)) {
        SDL_Log(
            "Couldn't find a supported shader format for backend %s!",
            SDL_GetGPUDeviceDriver(device));
        return nullptr;
    }

    SDL_GPUShaderStage stage{};
    if (false ==  get_shader_stage(stage, file_name)) {
        SDL_Log("Couldn't get shader stage from : %s", file_name.data());
        return nullptr;
    }

    SDL_GPUShaderCreateInfo shader_createinfo{
        .code_size = 0,
        .code = nullptr,
        .entrypoint = entrypoint,
        .format = format,
        .stage = stage,
    };

    if (false == load_shader_file(target_shader_file, shader_createinfo)) {
        SDL_Log("Couldn't load shader file from disk!\n\t%s", SDL_GetError());
        return nullptr;
    }
    const auto shader = SDL_CreateGPUShader(device, &shader_createinfo);
    SDL_free(const_cast<Uint8*>(shader_createinfo.code)); // no more using this
    if (nullptr == shader) {
        SDL_Log("Couldn't create shader from file %s: %s", target_shader_file.c_str(), SDL_GetError());
    }
    return shader;
#endif
}
