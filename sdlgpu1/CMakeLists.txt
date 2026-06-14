# Add source to this project's executable.

add_executable_func (main 
    src/main.cpp src/gamestate.cpp
    src/shader.cpp src/renderpipeline.cpp
    src/vertexbuffer.cpp)

if(NOT WIN32)
    target_compile_definitions(main PRIVATE RUNTIME_SHADER)
    target_compile_definitions(main PRIVATE RENDERDOC_X11)
endif()

target_include_directories(main PRIVATE 
    include
)

# This runs at BUILD time, so $<TARGET_FILE_DIR:main> is correctly resolved
add_custom_command(TARGET main POST_BUILD
    # -s: symbolic, -f: force replace existing symlink, -n: prevent nesting if dest is already a symlink
    COMMAND ln -sfn "${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:main>/assets"
    COMMENT "Linking assets folder (replacing if exists)..."
)

# Copy resources folder as a post-build step
#add_custom_command(
#    TARGET main POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy_directory
#        ${CMAKE_SOURCE_DIR}/assets
#        $<TARGET_FILE_DIR:main>/assets
#)

#add_custom_command(
#    TARGET main POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy
#        $<TARGET_FILE_DIR:main>/../lib/SDL_mixer/SDL3_mixer.dll
#        $<TARGET_FILE_DIR:main>/
#)
#
#add_custom_command(
#    TARGET main POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy
#        $<TARGET_FILE_DIR:main>/../lib/SDL_mixer/external/ogg-build/ogg-0.dll
#        $<TARGET_FILE_DIR:main>/
#)
#
#add_custom_command(
#    TARGET main POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy
#        $<TARGET_FILE_DIR:main>/../lib/SDL_mixer/external/opus-build/opus-0.dll
#        $<TARGET_FILE_DIR:main>/
#)
#
#add_custom_command(
#    TARGET main POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy
#        $<TARGET_FILE_DIR:main>/../lib/SDL_mixer/external/opusfile-build/opusfile-0.dll
#        $<TARGET_FILE_DIR:main>/
#)
