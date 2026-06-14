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

if(WIN32)
# I can't cross compile this for windows from linux,
# so shader must precompile on win32
	set(SDLSHADERCROSS_DXC OFF)
    # Define the absolute path (Adjust if placing inside a subdirectory's CMakeLists.txt)
    #set(DIRECTX_HEADERS_DIR "${CMAKE_SOURCE_DIR}/vendored/SDL_shadercross/external/DirectXShaderCompiler/external/DirectX-Headers/include/directx")
    
    # Force into CACHE so FindD3D12.cmake's find_path() respects them and skips searching
    #set(D3D12_INCLUDE_DIR "${DIRECTX_HEADERS_DIR}" CACHE PATH "" FORCE)
    #set(DXGI_INCLUDE_DIR "${DIRECTX_HEADERS_DIR}" CACHE PATH "" FORCE)
endif()

# SDL Shader Cross begin
# --- SDL_shadercross Cross-Platform Integration ---

# 1. Force STATIC build for SDL_shadercross itself (Prevents missing .dll/.so issues)
set(SDLSHADERCROSS_SHARED OFF CACHE BOOL "" FORCE)
set(SDLSHADERCROSS_STATIC ON CACHE BOOL "" FORCE)

# 2. Force static builds for dependencies and disable unnecessary tools
set(SDLSHADERCROSS_VENDORED ON CACHE BOOL "" FORCE)
set(SDLSHADERCROSS_SPIRVCROSS_SHARED OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_STATIC ON CACHE BOOL "" FORCE)
set(SPIRV_CROSS_SHARED OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_CLI OFF CACHE BOOL "" FORCE) 
set(SPIRV_CROSS_ENABLE_TESTS OFF CACHE BOOL "" FORCE)

# 3. Group in IDE and exclude from default "Build All"
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_FOLDER "vendored/SDL_shadercross")
add_subdirectory(vendored/SDL_shadercross EXCLUDE_FROM_ALL)
set(CMAKE_FOLDER "")

# 4. Create a clean Wrapper Interface
add_library(ShaderCross_Interface INTERFACE)

# Manually expose the include directory
target_include_directories(ShaderCross_Interface INTERFACE 
    "${CMAKE_SOURCE_DIR}/vendored/SDL_shadercross/include"
)

# Link the actual ALIAS target created by the vendor
if(TARGET SDL3_shadercross::SDL3_shadercross)
    target_link_libraries(ShaderCross_Interface INTERFACE SDL3_shadercross::SDL3_shadercross)
elseif(TARGET SDL3_shadercross-static)
    target_link_libraries(ShaderCross_Interface INTERFACE SDL3_shadercross-static)
endif()
# SDL Shader Cross End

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
		#SDL3_shadercross::SDL3_shadercross
		ShaderCross_Interface
		${LUA_LIBRARIES}
	)

	if (UNIX AND NOT APPLE)
		target_link_libraries(${name} PRIVATE udev)
	endif(UNIX AND NOT APPLE)

endfunction()

add_subdirectory(sdlgpu1)
