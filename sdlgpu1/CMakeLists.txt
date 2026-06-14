# Add source to this project's executable.

add_executable_func (main 
    src/main.cpp src/gamestate.cpp
    src/shader.cpp src/renderpipeline.cpp
    src/vertexbuffer.cpp)

target_compile_definitions(main PRIVATE RUNTIME_SHADER)

target_include_directories(main PRIVATE 
    include
)

# 1. Find all files inside the assets folder
file(GLOB_RECURSE ASSET_FILES "${CMAKE_SOURCE_DIR}/assets/*")

# 2. Create a custom target that handles the copying
add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:main>/assets"
    DEPENDS ${ASSET_FILES} # Triggers the command if any asset is newer
    COMMENT "Syncing assets..."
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
