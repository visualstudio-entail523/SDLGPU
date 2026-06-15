# CMakeList.txt : CMake project for PikumaECS, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("SDLGPU")

# C++ Standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/Modules/")


if (UNIX AND NOT APPLE)
	find_package(PkgConfig REQUIRED)
	pkg_check_modules(UDEV REQUIRED libudev)
endif()

find_package(glm CONFIG REQUIRED)
find_package(Lua REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(SDL3_mixer CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
#find_package(SDL3_shadercross REQUIRED)
find_path(SOL2_INCLUDE_DIRS "sol/abort.hpp")

# SDL Shader Cross begin
set(SDLSHADERCROSS_VENDORED OFF CACHE BOOL "" FORCE)
set(SDLSHADERCROSS_SPIRVCROSS_SHARED OFF CACHE BOOL "" FORCE)
set(SDLSHADERCROSS_STATIC ON CACHE BOOL "" FORCE)
set(SDLSHADERCROSS_CLI_STATIC ON CACHE BOOL "" FORCE)

# Auto-fetch prebuilt DXC binaries (Linux + Windows) if not already present.
# A single run of the helper script (no CMAKE_SYSTEM_NAME) downloads both.
if(NOT EXISTS "${DXC_BIN_DIR}/linux" OR NOT EXISTS "${DXC_BIN_DIR}/windows")
    message(STATUS "Fetching prebuilt DirectXShaderCompiler binaries (Linux + Windows)...")
    execute_process(
        COMMAND "${CMAKE_COMMAND}"
                -DCMAKE_POLICY_DEFAULT_CMP0169=OLD
                -P "${CMAKE_SOURCE_DIR}/vendored/SDL_shadercross/build-scripts/download-prebuilt-DirectXShaderCompiler.cmake"
        RESULT_VARIABLE DXC_FETCH_RESULT
    )
    if(NOT DXC_FETCH_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to fetch prebuilt DirectXShaderCompiler binaries (exit ${DXC_FETCH_RESULT})")
    endif()
endif()

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_FOLDER "vendored/SDL_shadercross")
add_subdirectory(vendored/SDL_shadercross EXCLUDE_FROM_ALL)
set(CMAKE_FOLDER "")

if (MSVC)
	SET(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} /source-charset:utf-8 /execution-charset:utf-8")
endif (MSVC)

# A wrapper around add_executable which links all created executables with libraries
function(add_executable_func name)
	# Forward all parameters to add_executable
	add_executable(${ARGV})
	add_require(${name})

endfunction()

function(add_require name)

	if (WIN32)
		target_sources(${name} PRIVATE "${CMAKE_SOURCE_DIR}/app.rc")
		#target_sources(${name} PRIVATE "${CMAKE_SOURCE_DIR}/utf8.manifest")
	endif (WIN32)

	target_link_libraries(${name} PRIVATE 
		glm::glm
		SDL3_mixer::SDL3_mixer
		SDL3::SDL3
		imgui::imgui
		SDL3_ttf::SDL3_ttf
		SDL3_image::SDL3_image
		SDL3_shadercross::SDL3_shadercross
		${LUA_LIBRARIES}
	)

	if (UNIX AND NOT APPLE)
		target_link_libraries(${name} PRIVATE udev)
	endif(UNIX AND NOT APPLE)

endfunction()

add_subdirectory(sdlgpu1)
